#include "ScriptedCreature.h"
#include "ScriptedFollowerAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "CreatureTextMgr.h"
#include "Transport.h"
#include "GameObjectAI.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Vehicle.h"

enum
{
    QUEST_WHERES_GOLDMINE               = 26409,
    QUEST_WITHOUT_A_CAPTAIN_OR_CREW     = 26427,
    QUEST_QUESTION_THE_SLAVES           = 26261,
    QUEST_QUICKSILVER_SUBMERSION        = 27010,
    QUEST_BLOCK_THE_GATES               = 26861,
    QUEST_THE_WORLD_PILLAR_FRAGMENT     = 26876,
    QUEST_SOMETHING_THAT_BURNS          = 27135,
    QUEST_TAKE_HIM_TO_THE_EARTHCALLER   = 26413,
    QUEST_ONE_WITH_THE_GROUND           = 27934,
    QUEST_SEALING_THE_WAY               = 26501,
    QUEST_CLOSE_ESCORT                  = 26632,
    QUEST_REACTIVATE_THE_CONSTRUCTS     = 26762,
    QUEST_FUNGAL_MONSTROSITIES          = 26792,
    QUEST_THE_MIDDLE_FRAGMENT           = 27938,
    QUEST_THE_VERY_EARTH_BENEATH_OUR    = 26326,
    QUEST_CRUMBLING_DEFENSES            = 26312,
    QUEST_VIOLENT_GALE                  = 26426,
    QUEST_A_ROCK_AMONGST_MANY           = 26871,
    QUEST_PEBBLE                        = 28869,
    QUEST_CLINGY                        = 26440,
    QUEST_PETRIFIED_DELICACIES          = 26507,
    QUEST_DONT_STOP_MOVING              = 26656,
    QUEST_A_HEAD_FULL_OF_WIND           = 26581,
    QUEST_SPROUT_NO_MORE                = 26791,
    QUEST_RESCUE_THE_STONEFATHER        = 26836,
    QUEST_AT_THE_STONEMOTHERS_CALL      = 26750,
    QUEST_AUDIENCE                      = 26752,
    QUEST_RALLYING_THE_EARTHEN_RING     = 26827,
    QUEST_THE_BINDING                   = 26971,
    QUEST_THE_STONE_THRONE              = 26709,
    QUEST_BENEATH_THE_SURFACE           = 28488,
    QUEST_LOST_IN_THE_DEEPS             = 26710,

    PHASE_QUEST_ZONE_SPECIFIC_1         = 59073,
    PHASE_QUEST_ZONE_SPECIFIC_2         = 59074,
    PHASE_QUEST_ZONE_SPECIFIC_3         = 59087,
    PHASE_QUEST_ZONE_SPECIFIC_4         = 67789,
    PHASE_QUEST_ZONE_SPECIFIC_5         = 68480,
    PHASE_QUEST_ZONE_SPECIFIC_6         = 68481,
    PHASE_QUEST_ZONE_SPECIFIC_7         = 68482,
    PHASE_QUEST_ZONE_SPECIFIC_8         = 68483,

    SPELL_INVISIBILITY_DETECTION_1      = 49416,
    SPELL_INVISIBILITY_DETECTION_2      = 49417,
    SPELL_INVISIBILITY_DETECTION_3      = 60922,

    TYPE_CREATURE_SCRIPT_ID             = 100,
    TYPE_PLAYER_GUID_ADD                = 101,
    TYPE_PLAYER_GUID_REMOVE             = 102,
    ACTION_TRIGGER_SCRIPTED_EVENT       = -100,
};

enum
{
    TYPE_ATTACKER_ID            = 1,
    TYPE_FIGHTER_TYPE           = 2,
    TYPE_ATTACKERS_COUNT        = 3,

    TYPE_ATTACKER_GUID_ADD      = 4,
    TYPE_DEFENDER_GUID_ADD      = 5,
    TYPE_ATTACKER_GUID_REMOVE   = 6,
    TYPE_DEFENDER_GUID_REROLL   = 7,

    ID_DEFENDER                 = 1,
    ID_ATTACKER                 = 2,

    ACTION_INITIALIZE           = -101,
};

enum AeoseraEvent
{
    NPC_BOULDER_PLATFORM        = 45191,
    NPC_TERRATH                 = 42466,
    NPC_AEOSERA                 = 43641,

    ACTION_START_AEOSERA_EVENT  = 1,
    ACTION_SUMMON_AEOSERA       = 2,
    ACTION_AEOSERA_START_BATTLE = 3,
    ACTION_BOULDER_DESTROYERD   = 4,
    ACTION_BOULDER_DESTROYERD_2 = 5,
    ACTION_BOLDER_DESPAWN       = 6
};

class zone_deepholm : public WorldMapScript
{
    public:
        zone_deepholm() : WorldMapScript("zone_deepholm", 646) { }

    private:
        class InitAfterLoadEvent : public BasicEvent
        {
            public:
                InitAfterLoadEvent(Player* player)
                    : m_player(player)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    uint32 invisDetectAuraEntry = 0;
                    uint32 phaseAuraEntry = 0;

                    m_player->ToPlayer()->GetPhaseMgr().SetCustomPhase(1);

                    uint32 areaId = m_player->GetAreaId();

                    if (m_player->GetQuestStatus(QUEST_WHERES_GOLDMINE) != QUEST_STATUS_NONE
                        && m_player->GetQuestStatus(QUEST_TAKE_HIM_TO_THE_EARTHCALLER) == QUEST_STATUS_NONE)
                    {
                        invisDetectAuraEntry = SPELL_INVISIBILITY_DETECTION_1;
                    }
                    else if (m_player->GetQuestStatus(QUEST_TAKE_HIM_TO_THE_EARTHCALLER) == QUEST_STATUS_INCOMPLETE)
                        m_player->CastSpell((Unit*)NULL, 80441, false);
                    else if (m_player->GetQuestStatus(QUEST_THE_MIDDLE_FRAGMENT) == QUEST_STATUS_REWARDED
                             && m_player->GetQuestStatus(QUEST_VIOLENT_GALE) != QUEST_STATUS_REWARDED)
                    {
                        invisDetectAuraEntry = 88957;
                        m_player->ToPlayer()->GetPhaseMgr().SetCustomPhase(4);
                    }

                    if (m_player->GetQuestStatus(QUEST_RESCUE_THE_STONEFATHER) == QUEST_STATUS_REWARDED
                        && m_player->GetQuestStatus(QUEST_THE_MIDDLE_FRAGMENT) != QUEST_STATUS_REWARDED)
                    {
                        invisDetectAuraEntry = 88957;
                    }

                    if (m_player->GetQuestStatus(QUEST_AT_THE_STONEMOTHERS_CALL) != QUEST_STATUS_NONE)
                    {
                        invisDetectAuraEntry = 88957;
                    }
                    
                    if (m_player->GetQuestStatus(QUEST_PEBBLE) == QUEST_STATUS_COMPLETE && areaId == 5294)
                    {
                        m_player->CastSpell(m_player, 80667);
                    }

                    if ((m_player->GetQuestStatus(QUEST_CLINGY) != QUEST_STATUS_NONE && m_player->GetQuestStatus(QUEST_CLINGY) != QUEST_STATUS_REWARDED)
                        || (m_player->GetQuestStatus(QUEST_PETRIFIED_DELICACIES) != QUEST_STATUS_NONE && m_player->GetQuestStatus(QUEST_PETRIFIED_DELICACIES) != QUEST_STATUS_REWARDED))
                    {
                        m_player->CastSpell(m_player, 80665);
                    }

                    if (m_player->GetQuestStatus(QUEST_RALLYING_THE_EARTHEN_RING) == QUEST_STATUS_REWARDED && m_player->GetQuestStatus(QUEST_THE_BINDING) == QUEST_STATUS_NONE)
                    {
                        m_player->ToPlayer()->GetPhaseMgr().SetCustomPhase(8);
                    }

                    if (areaId == 5303)
                    {
                        if (m_player->GetQuestStatus(QUEST_THE_BINDING) == QUEST_STATUS_INCOMPLETE)
                            m_player->GetPhaseMgr().SetCustomPhase(16);
                        if (m_player->GetQuestStatus(QUEST_THE_BINDING) == QUEST_STATUS_COMPLETE || (m_player->GetQuestStatus(QUEST_THE_BINDING) == QUEST_STATUS_REWARDED && m_player->GetQuestStatus(QUEST_THE_STONE_THRONE) != QUEST_STATUS_REWARDED))
                            m_player->GetPhaseMgr().SetCustomPhase(32);
                    }

                    if (m_player->GetQuestStatus(QUEST_THE_STONE_THRONE) == QUEST_STATUS_REWARDED && (areaId == 5395 || areaId == 5291 || areaId == 5335 || areaId == 5303))
                    {
                        m_player->GetPhaseMgr().SetCustomPhase(64);
                    }
                    
                    if (areaId == 5296 && m_player->GetQuestStatus(QUEST_THE_STONE_THRONE) != QUEST_STATUS_NONE)
                    {
                        m_player->GetPhaseMgr().SetCustomPhase(64);
                    }

                    m_player->RemoveAurasByType(SPELL_AURA_PHASE, ObjectGuid::Empty, phaseAuraEntry);
                    //m_player->RemoveAurasByType(SPELL_AURA_MOD_INVISIBILITY_DETECT, 0, invisDetectAuraEntry);

                    if (m_player->GetQuestStatus(QUEST_CRUMBLING_DEFENSES) != QUEST_STATUS_INCOMPLETE && m_player->GetQuestStatus(QUEST_AUDIENCE) == QUEST_STATUS_NONE && m_player->GetQuestStatus(QUEST_THE_STONE_THRONE) != QUEST_STATUS_REWARDED)
                        m_player->RemoveAurasByType(SPELL_AURA_MOD_INVISIBILITY_DETECT, ObjectGuid::Empty, invisDetectAuraEntry);

                    if (phaseAuraEntry && !m_player->HasAura(phaseAuraEntry))
                        m_player->CastSpell(m_player, phaseAuraEntry, true);

                    if (invisDetectAuraEntry && !m_player->HasAura(invisDetectAuraEntry))
                        m_player->CastSpell(m_player, invisDetectAuraEntry, true);

                    return true;
                }

                Player* m_player;
        };

        void OnPlayerRessurect(Map* /*map*/, Player* player)
        {
            player->m_Events.AddEvent(new InitAfterLoadEvent(player), player->m_Events.CalculateTime(250));
        }

        void OnPlayerEnterMap(Map* /*map*/, Player* player)
        {
            player->m_Events.AddEvent(new InitAfterLoadEvent(player), player->m_Events.CalculateTime(250));
        }

        void OnPlayerEnterArea(Map* /*map*/, Player* player, uint32 oldArea, uint32 newArea)
        {
            if (oldArea == newArea)
                return;

            if (oldArea == 5355)
            {
                player->RemoveAura(74967);
                player->RemoveAura(74968);
            }

            if (newArea == 5355)
            {
                QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_BLOCK_THE_GATES);

                if (itr == player->getQuestStatusMap().end())
                {
                    if (player->GetQuestStatus(QUEST_BLOCK_THE_GATES) == QUEST_STATUS_REWARDED)
                    {
                        player->CastSpell(player, 74967, true);
                        player->CastSpell(player, 74968, true);
                    }
                }
                else
                {
                    QuestStatusData& questStatus = itr->second;

                    if (questStatus.CreatureOrGOCount[0])
                        player->CastSpell(player, 74967, true);

                    if (questStatus.CreatureOrGOCount[1])
                        player->CastSpell(player, 74968, true);
                }
            }

            if (newArea == 5296 && (player->GetQuestStatus(QUEST_AUDIENCE) == QUEST_STATUS_COMPLETE || player->GetQuestStatus(QUEST_AUDIENCE) == QUEST_STATUS_REWARDED))
            {
                player->CastSpell(player, 84712);
                player->CastSpell(player, 84035);
                player->CastSpell(player, 84019);
                player->CastSpell(player, 83936);
            }

            if (newArea == 5395 || newArea == 5291 || newArea == 5335 || newArea == 5303)
            {
                if (player->GetQuestStatus(QUEST_RALLYING_THE_EARTHEN_RING) == QUEST_STATUS_INCOMPLETE)
                {
                    player->CastSpell(player, 83304);
                }
            }

            if (newArea == 5293)
            {
                if (player->GetQuestStatus(QUEST_BENEATH_THE_SURFACE) == QUEST_STATUS_INCOMPLETE)
                {
                    player->CastSpell(player, 49417);
                }

                if (player->GetQuestStatus(QUEST_LOST_IN_THE_DEEPS) == QUEST_STATUS_INCOMPLETE)
                {
                    player->CastSpell(player, 92897);
                }
            }

            if (oldArea == 5293)
            {
                player->RemoveAurasDueToSpell(49417);
                player->RemoveAurasDueToSpell(92897);
            }

            player->m_Events.AddEvent(new InitAfterLoadEvent(player), player->m_Events.CalculateTime(250));
        }
};

namespace Deepholm
{
    class AnyCreatureInObjectRangeCheck
    {
        public:
            AnyCreatureInObjectRangeCheck(WorldObject const* obj, float range)
                : i_obj(obj)
                , i_range(range)
            { }

            bool operator()(Creature* creature)
            {
                if (creature->IsAlive() && i_obj->IsWithinDistInMap(creature, i_range) && creature != i_obj)
                    return true;

                return false;
            }

        private:
            WorldObject const* i_obj;
            float i_range;
    };

    class DeepholmScriptMgr
    {
        DeepholmScriptMgr() { }
        ~DeepholmScriptMgr() { }

        public:
            static DeepholmScriptMgr* instance()
            {
                static DeepholmScriptMgr mgr;
                return &mgr;
            }

            void AddCreature(Creature* creature)
            {
                auto itr = std::make_pair(creature->GetEntry(), creature->GetGUID());
                creatures.insert(itr);
            }

            void RemoveCreature(uint32 entry)
            {
                auto itr = creatures.find(entry);
                if (itr != creatures.end())
                    creatures.erase(itr);
            }

            void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* /*invoker*/)
            {
                switch (eventId)
                {
                    case 25897:
                        {
                            if (ObjectGuid guid = GetCreatureGUID(44148))
                                if (Creature* creature = ObjectAccessor::GetCreature(*object, guid))
                                    return;

                            static const Position StonescaleMatriarchSP = { -289.995f, 552.119f, 284.432f, 5.044623f };
                            object->SummonCreature(44148, StonescaleMatriarchSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                        }
                        break;
                    case 25943:
                        {
                            if (ObjectGuid guid = GetCreatureGUID(44289))
                                if (Creature* creature = ObjectAccessor::GetCreature(*object, guid))
                                    return;

                            static const Position AbyssionSP = { 366.6723f, -551.7946f, 269.2373f, 2.58127f };
                            object->SummonCreature(44289, AbyssionSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                        }
                        break;
                    case 25815:
                    {
                            if (Creature* terrathOld = object->FindNearestCreature(NPC_TERRATH, 50.f))
                            {
                                terrathOld->AI()->DoAction(ACTION_START_AEOSERA_EVENT);
                                break;
                            }

                            static const Position TerrathSP = { 1962.55f, 1332.75f, 175.6953f, 1.256637f };
                            Creature* terrath = object->SummonCreature(NPC_TERRATH, TerrathSP, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 600000);
                            if (!terrath)
                                return;

                            Position tPos = { 1967.885f, 1350.045f, 177.017f };
                            terrath->GetMotionMaster()->MoveSplinePoint(tPos);
                            terrath->m_Events.AddEvent(new DelayEventDoAction(terrath, ACTION_START_AEOSERA_EVENT), terrath->m_Events.CalculateTime(terrath->GetSplineDuration()));
                    }
                        break;
                }
            }

            ObjectGuid GetCreatureGUID(uint32 entry) const
            {
                auto itr = creatures.find(entry);
                if (itr != creatures.end())
                    return itr->second;

                return ObjectGuid::Empty;
            }

            void InitBattleFrontForFighter(Creature* fighter)
            {
                // First select all creatures in radius
                CreatureList creatures;
                creatures.push_front(fighter);
                AnyCreatureInObjectRangeCheck checker(fighter, 30.f);
                Trinity::CreatureListSearcher<AnyCreatureInObjectRangeCheck> searcher(fighter, creatures, checker);
                Trinity::VisitAllNearbyObjects(fighter, 30.0f, searcher);

                if (creatures.empty())
                    return;

                // Then sort creatures to defenders and attackers
                CreatureList defendersInitialized;
                CreatureList eliteDefendersInitialized;
                CreatureList attackersInitialized;

                CreatureList defenders;
                CreatureList eliteDefenders;
                CreatureList attackers;

                for (auto itr = creatures.begin(); itr != creatures.end(); ++itr)
                {
                    Creature* creature = (*itr);

                    if (creature->IsAIEnabled())
                    {
                        if (uint32 fighterId = creature->AI()->GetData(TYPE_FIGHTER_TYPE))
                        {
                            if (fighterId == ID_DEFENDER)
                            {
                                if (creature->AI()->GetData(TYPE_ATTACKERS_COUNT))
                                {
                                    if (creature->isElite())
                                        eliteDefendersInitialized.push_back(creature);
                                    else
                                        defendersInitialized.push_back(creature);
                                }
                                else
                                {
                                    if (creature->isElite())
                                    {
                                        creature->AI()->DoAction(ACTION_INITIALIZE);
                                        eliteDefenders.push_back(creature);
                                    }
                                    else
                                    {
                                        creature->AI()->DoAction(ACTION_INITIALIZE);
                                        defenders.push_back(creature);
                                    }
                                }
                            }
                            else if (fighterId == ID_ATTACKER)
                            {
                                if (!creature->AI()->GetGUID(TYPE_DEFENDER_GUID_ADD))
                                {
                                    creature->AI()->DoAction(ACTION_INITIALIZE);
                                    attackers.push_back(creature);
                                }
                                else
                                    attackersInitialized.push_back(creature);
                            }
                        }
                    }
                }

                // First we should calculate proportion of initialized fighters and not initialized
                // and determine do we need to increase amount of attackers per defender or decrease
                uint32 defendersCountInitialized = defendersInitialized.size() + eliteDefendersInitialized.size() * 2;
                uint32 attackersCountInitialized = attackersInitialized.size();

                // Now we should calculate proportion of attackers to defenders and how many attackers should attack single defender
                uint32 defendersCount = defenders.size() + eliteDefenders.size() * 2;
                uint32 attackersCount = attackers.size();
                uint32 defendersTotalCount = defendersCountInitialized + defendersCount;
                uint32 proportionInitialized = defendersCountInitialized ? uint32(floor(float(attackersCountInitialized) / float(defendersCountInitialized))) : 0;
                uint32 proportionNew = defendersTotalCount ? uint32(floor(float(attackersCountInitialized + attackersCount) / float(defendersTotalCount))) : 0;

                if (proportionNew < proportionInitialized)
                {
                    // In new proportion we have more defenders than attackers
                    // Now we should calculate have many attackers we must erase from initialized defenders

                    if (!proportionNew)
                        proportionNew = 1;

                    uint32 defendersToAttackers = proportionNew * defendersCount;
                    uint32 attackersInitializedToErase = defendersToAttackers > attackersCount ? defendersToAttackers - attackersCount : 0;
                    uint32 attackersInitializedToErasePerDefender = uint32(floor(float(attackersInitializedToErase) / float(defendersCountInitialized)));

                    if (attackersInitializedToErasePerDefender)
                        attackersInitializedToErasePerDefender = 1;

                    EraseAttackersFromDefenders(fighter, attackers, eliteDefendersInitialized, attackersInitializedToErasePerDefender + 1, attackersInitializedToErase);
                    EraseAttackersFromDefenders(fighter, attackers, defendersInitialized, attackersInitializedToErasePerDefender, attackersInitializedToErase);

                    if (attackersInitializedToErase)
                    {
                        EraseAttackersFromDefenders(fighter, attackers, eliteDefendersInitialized, 1, attackersInitializedToErase);
                        EraseAttackersFromDefenders(fighter, attackers, defendersInitialized, 1, attackersInitializedToErase);
                    }

                    // First select initial pairs attacker - defender
                    FillFoes(attackers, eliteDefenders, 1);
                    FillFoes(attackers, defenders, 1);

                    // Now allocate forces according to proportion
                    FillFoes(attackers, eliteDefenders, 2 * proportionInitialized);
                    FillFoes(attackers, defenders, proportionInitialized);

                    // Possible we have some free attackers, but total free attackers would be lower than defenders
                    if (attackers.size() > 0)
                    {
                        FillFoes(attackers, eliteDefenders, 2 * proportionInitialized + 1);
                        FillFoes(attackers, defenders, proportionInitialized + 1);
                    }
                }
                else
                {
                    // In new proportion we have more attackers than defenders, first fill new defenders if exist, then add more attackers for old defenders
                    // First select initial pairs attacker - defender
                    FillFoes(attackers, eliteDefenders, 1);
                    FillFoes(attackers, defenders, 1);

                    // Now allocate forces according to proportion, first fill new defenders with same amount of attackers as initialized defenders
                    if (proportionInitialized)
                    {
                        FillFoes(attackers, eliteDefenders, 2 * proportionInitialized);
                        FillFoes(attackers, defenders, proportionInitialized);

                        defenders.splice(defenders.begin(), defendersInitialized);
                        eliteDefenders.splice(eliteDefenders.begin(), eliteDefendersInitialized);
                    }

                    // Fill defenders with attackers
                    FillFoes(attackers, eliteDefenders, 2 * proportionNew);
                    FillFoes(attackers, defenders, proportionNew);

                    // Possible we have some free attackers, but total free attackers would be lower than defenders
                    if (attackers.size() > 0)
                    {
                        FillFoes(attackers, eliteDefenders, 2 * proportionNew + 1);
                        FillFoes(attackers, defenders, proportionNew + 1);
                    }
                }
            }

            void EraseAttackersFromDefenders(Creature* fighter, CreatureList & attackers, CreatureList & defenders, uint32 maxAttackersPerDefender, uint32& attackersInitializedToErasePerDefender)
            {
                for (auto defender = defenders.begin(); defender != defenders.end(); ++defender)
                {
                    if (!(*defender)->IsAIEnabled())
                        continue;

                    for (uint8 i = 0; i < maxAttackersPerDefender; ++i)
                    {
                        if (ObjectGuid guid = (*defender)->AI()->GetGUID(TYPE_DEFENDER_GUID_REROLL))
                        {
                            if (Creature* attacker = ObjectAccessor::GetCreature(*fighter, guid))
                            {
                                attackers.push_back(attacker);

                                if (attackersInitializedToErasePerDefender)
                                    --attackersInitializedToErasePerDefender;
                            }
                        }
                    }
                }
            }

            void FillFoes(CreatureList & attackers, CreatureList & defenders, uint32 maxAttackersPerDefender)
            {
                for (auto defender = defenders.begin(); defender != defenders.end(); ++defender)
                {
                    if (!(*defender)->IsAIEnabled())
                        continue;

                    uint32 attackersCount = (*defender)->AI()->GetData(TYPE_ATTACKERS_COUNT);

                    if (attackersCount >= maxAttackersPerDefender)
                        continue;

                    for (auto attacker = attackers.begin(); attacker != attackers.end();)
                    {
                        if ((*attacker)->IsValidAttackTarget(*defender))
                        {
                            if (!(*attacker)->IsAIEnabled())
                                continue;

                            (*attacker)->AI()->SetData(TYPE_ATTACKER_ID, attackersCount);
                            (*attacker)->AI()->SetGUID((*defender)->GetGUID(), TYPE_DEFENDER_GUID_ADD);
                            (*defender)->AI()->SetGUID((*attacker)->GetGUID(), TYPE_ATTACKER_GUID_ADD);
                            (*defender)->Attack((*attacker), true);
                            (*attacker)->Attack((*defender), true);

                            ++attackersCount;
                            if (attackersCount == maxAttackersPerDefender)
                            {
                                attackers.erase(attacker);
                                break;
                            }
                        }

                        attacker = attackers.erase(attacker);
                    }
                }
            }

        private:
            typedef std::map<uint32, ObjectGuid> ObjectsMap;

            ObjectsMap creatures;
    };

    #define sDeepholmScriptMgr DeepholmScriptMgr::instance()
};

struct deepholm_eternal_fighter_ai : public virtual ScriptedAI
{
    deepholm_eternal_fighter_ai(Creature* creature) : ScriptedAI(creature) { }

    bool IsImmunedToSpell(Unit const* caster, SpellInfo const* /*spellInfo*/) const
    {
        if (caster != me && caster->GetTypeId() == TYPEID_UNIT && !caster->ToCreature()->IsPet())
            return true;

        return false;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
        {
            if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
            {
                damage = 0;
                me->getThreatManager().addThreat(attacker, 0.f);
            }
        }
        else
        {
            if (Unit* victim = me->GetVictim())
            {
                if (victim->GetTypeId() == TYPEID_UNIT)
                {
                    me->getThreatManager().resetAllAggro();
                    me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                    AttackStart(attacker);
                }
            }
        }
    }
};

struct deepholm_defender_ai : public virtual ScriptedAI
{
    deepholm_defender_ai(Creature* creature)
        : ScriptedAI(creature)
        , initialized(false)
    { }

    typedef GuidList AttackersList;

    AttackersList attackers;
    bool initialized;

    void DoAction(int32 action)
    {
        if (action == ACTION_INITIALIZE)
            initialized = true;
    }

    void SetGUID(ObjectGuid guid, int32 type)
    {
        switch (type)
        {
            case TYPE_ATTACKER_GUID_ADD:
                {
                    if (!initialized)
                        initialized = true;

                    attackers.push_back(guid);
                }
                break;
            case TYPE_ATTACKER_GUID_REMOVE:
                {
                    attackers.remove(guid);

                    if (attackers.empty())
                    {
                        initialized = false;
                        Deepholm::sDeepholmScriptMgr->InitBattleFrontForFighter(me);
                    }
                    else
                    {
                        uint32 attackerId = 0;

                        for (auto itr = attackers.begin(); itr != attackers.end(); ++itr)
                        {
                            if (Creature* attacker = ObjectAccessor::GetCreature(*me, *itr))
                                if (attacker->IsAIEnabled())
                                    attacker->AI()->SetData(TYPE_ATTACKER_ID, attackerId);

                            ++attackerId;
                        }
                    }
                }
                break;
        }
    }

    uint32 GetData(uint32 type) const
    {
        if (type == TYPE_FIGHTER_TYPE)
            return ID_DEFENDER;

        if (type == TYPE_ATTACKERS_COUNT)
            return attackers.size();

        return 0;
    }

    ObjectGuid GetGUID(int32 type) const
    {
        if (type == TYPE_DEFENDER_GUID_REROLL)
        {
            ObjectGuid guid;

            if (attackers.size() > 1)
            {
                AttackersList& tempAttackers = const_cast<AttackersList&>(attackers);
                guid = tempAttackers.back();
                tempAttackers.pop_back();
            }

            return guid;
        }

        return ObjectGuid::Empty;
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat())
            return false;

        if (Unit* victim = GetVictim())
        {
            AttackStart(victim);
            return true;
        }

        EnterEvadeMode();
        return false;
    }

    Unit* GetVictim()
    {
        if (Unit* target = SelectPlayerVictim())
            return target;

        if (!attackers.empty())
            if (Unit* target = ObjectAccessor::GetUnit(*me, attackers.front()))
                return target;

        return NULL;
    }

    void _EnterCombat()
    {
        if (!initialized)
            Deepholm::sDeepholmScriptMgr->InitBattleFrontForFighter(me);
    }
};

struct deepholm_attacker_ai : public virtual ScriptedAI
{
    deepholm_attacker_ai(Creature* creature)
        : ScriptedAI(creature)
        , chaseTimer(0)
        , defenderGUID()
        , attackerId(0)
        , initialized(false)
    { }

    ObjectGuid defenderGUID;
    uint32 chaseTimer;
    uint32 attackerId;
    bool initialized;

    void InitializeAI()
    {
        SetCombatMovement(false);
        Reset();
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_INITIALIZE)
            initialized = true;
    }

    void SetData(uint32 type, uint32 data)
    {
        if (type == TYPE_ATTACKER_ID)
            attackerId = data;
    }

    void SetGUID(ObjectGuid guid, int32 type)
    {
        if (type == TYPE_DEFENDER_GUID_ADD)
        {
            initialized = true;
            defenderGUID = guid;
        }
    }

    uint32 GetData(uint32 type) const
    {
        if (type == TYPE_FIGHTER_TYPE)
            return ID_ATTACKER;

        return 0;
    }

    ObjectGuid GetGUID(int32 type) const
    {
        if (type == TYPE_DEFENDER_GUID_ADD)
            return defenderGUID;

        return ObjectGuid::Empty;
    }

    void OnDespawn()
    {
        if (initialized)
        {
            if (Creature* defender = ObjectAccessor::GetCreature(*me, defenderGUID))
                if (defender->IsAIEnabled())
                    defender->AI()->SetGUID(me->GetGUID(), TYPE_ATTACKER_GUID_REMOVE);

            defenderGUID.Clear();
            initialized = false;
        }
    }

    void _JustDied()
    {
        if (Creature* defender = ObjectAccessor::GetCreature(*me, defenderGUID))
            if (defender->IsAIEnabled())
                defender->AI()->SetGUID(me->GetGUID(), TYPE_ATTACKER_GUID_REMOVE);

        defenderGUID.Clear();
        initialized = false;
    }

    void _EnterCombat()
    {
        if (!initialized)
            Deepholm::sDeepholmScriptMgr->InitBattleFrontForFighter(me);
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat())
            return false;

        if (Unit* victim = GetVictim())
        {
            AttackStart(victim);
            return true;
        }

        defenderGUID.Clear();
        initialized = false;
        EnterEvadeMode();
        return false;
    }

    Unit* GetVictim()
    {
        if (Unit* target = SelectPlayerVictim())
            return target;

        if (Unit* target = ObjectAccessor::GetUnit(*me, defenderGUID))
            return target;

        return NULL;
    }

    bool Update(uint32 diff)
    {
        if (!UpdateVictim())
            return false;

        if (chaseTimer <= diff)
        {
            if (Unit* target = GetVictim())
            {
                chaseTimer = 250;
                float x, y, z;
                float dist = target->GetCombatReach() + me->GetCombatReach();
                float angle = 0.f;

                if (target->GetTypeId() != TYPEID_PLAYER && target->IsAIEnabled())
                {
                    uint32 attackersCount = target->GetAI()->GetData(TYPE_ATTACKERS_COUNT);

                    if (attackersCount)
                        angle = 2 * M_PI * attackerId / attackersCount;
                }
                else if (initialized)
                {
                    if (Creature* defender = ObjectAccessor::GetCreature(*me, defenderGUID))
                        if (defender->IsAIEnabled())
                            defender->AI()->SetGUID(me->GetGUID(), TYPE_ATTACKER_GUID_REMOVE);

                    defenderGUID.Clear();
                    initialized = false;
                }

                Position::NormalizeOrientation(angle);
                target->GetNearPoint2D(x, y, dist, target->GetOrientation() + angle, false);
                z = target->GetMap()->GetHeight(target->GetPhaseMask(), x, y, target->GetPositionZ());
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, target);
            }
        }
        else
            chaseTimer -= diff;

        return true;
    }
};

class spell_deepholm_gunship_down_announcing_trigger : public SpellScriptLoader
{
    public:
        spell_deepholm_gunship_down_announcing_trigger() : SpellScriptLoader("spell_deepholm_gunship_down_announcing_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (caster && target)
                    sCreatureTextMgr->SendChat(target, GetSpellInfo()->Effects[effIndex].BasePoints, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, true, 0.f);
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

class npc_deepholm_energized_geode : public CreatureScript
{
    public:
        npc_deepholm_energized_geode() : CreatureScript("npc_deepholm_energized_geode") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void BeforeDied(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, 84163, true);
            }
        };
};

class npc_deepholm_lodestone_elemental : public CreatureScript
{
    public:
        npc_deepholm_lodestone_elemental() : CreatureScript("npc_deepholm_lodestone_elemental") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_REPULSION_FIELD       = 1,
                EVENT_MAGNETIC_ATTRACTION   = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_REPULSION_FIELD, urand(3500, 7000));
            }

            void BeforeDied(Unit* /*who*/)
            {
                events.Reset();
                me->CastSpell((Unit*)NULL, 84163, true);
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
                        case EVENT_REPULSION_FIELD:
                            me->CastSpell((Unit*)NULL, 86806, false);
                            events.ScheduleEvent(EVENT_MAGNETIC_ATTRACTION, 0);
                            break;
                        case EVENT_MAGNETIC_ATTRACTION:
                            me->CastSpell(me->GetVictim(), 86804, false);
                            events.ScheduleEvent(EVENT_REPULSION_FIELD, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_energy_capture : public SpellScriptLoader
{
    public:
        spell_deepholm_energy_capture() : SpellScriptLoader("spell_deepholm_energy_capture") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->CastSpell(target, 84170, true);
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

class npc_deepholm_slain_crew_member : public CreatureScript
{
    public:
        npc_deepholm_slain_crew_member(const char* scriptName, uint32 summonSpellEntry)
            : CreatureScript(scriptName)
            , summonSpellEntry_(summonSpellEntry)
        { }

    private:
        uint32 summonSpellEntry_;

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature, summonSpellEntry_);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 summonSpellEntry)
                : ScriptedAI(creature)
                , summonSpellEntry_(summonSpellEntry)
                , active(true)
            { }

            enum
            {
                ACTION_INVIS        = 1,
                ACTION_CLEAR_INVIS  = 2,
            };

            uint32 summonSpellEntry_;
            bool active;

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (spell->Id == 79614)
                {
                    if (Player* player = caster->ToPlayer())
                        player->KilledMonsterCredit(42758);

                    if (active)
                    {
                        active = false;
                        me->CastSpell(caster, summonSpellEntry_, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INVIS), me->m_Events.CalculateTime(5000));
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INVIS:
                        me->CastSpell(me, 49414, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CLEAR_INVIS), me->m_Events.CalculateTime(60000));
                        break;
                    case ACTION_CLEAR_INVIS:
                        active = true;
                        me->RemoveAura(49414);
                        break;
                }
            }
        };
};

class npc_deepholm_slain_crew_member_spirit : public CreatureScript
{
    public:
        npc_deepholm_slain_crew_member_spirit() : CreatureScript("npc_deepholm_slain_crew_member_spirit") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SAY_FALLEN_SPIRIT_FRIENDLY  = 1,
                SAY_FALLEN_SPIRIT_HOSTILE   = 2,
            };

            void IsSummonedBy(Unit* summoner)
            {
                if (!urand(0, 1))
                    Talk(SAY_FALLEN_SPIRIT_FRIENDLY);
                else
                {
                    Talk(SAY_FALLEN_SPIRIT_HOSTILE);
                    me->setFaction(14);
                    AttackStart(summoner);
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

class go_deepholm_spool_of_rope : public GameObjectScript
{
    public:
        go_deepholm_spool_of_rope() : GameObjectScript("go_deepholm_spool_of_rope") { }

    private:
        bool OnGossipHello(Player* player, GameObject* /*go*/)
        {
            player->CastSpell((Unit*)NULL, 80994, false);
            return false;
        }
};

class npc_deepholm_twilight_saboteur : public CreatureScript
{
    public:
        npc_deepholm_twilight_saboteur() : CreatureScript("npc_deepholm_twilight_saboteur") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                TALK_AGGRO = 1,
            };

            void IsSummonedBy(Unit* summoner)
            {
                Talk(TALK_AGGRO, summoner->GetGUID(), true);
                AttackStart(summoner);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_first_mate_moody : public CreatureScript
{
    public:
        npc_deepholm_first_mate_moody() : CreatureScript("npc_deepholm_first_mate_moody") { }

    private:
        enum
        {
            SAY_THANKS = 1,
        };

        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() == QUEST_WITHOUT_A_CAPTAIN_OR_CREW)
                if (creature->IsAIEnabled())
                    creature->AI()->Talk(SAY_THANKS, player->GetGUID(), true);

            return false;
        }
};

const Position StormbeakSP = { -1.488151f, -0.482422f, -25.01285f, 3.124139f };

class npc_deepholm_mornorokk_the_hateful : public CreatureScript
{
    public:
        npc_deepholm_mornorokk_the_hateful() : CreatureScript("npc_deepholm_mornorokk_the_hateful") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SHADOW_BOLT           = 1,
                EVENT_CORRUPTION            = 2,
                EVENT_FEAR                  = 3,

                ACTION_SAY_GOTCHA           = 1,
                ACTION_MORNOROKK_JUMP       = 2,
                ACTION_FINISH_JUMP          = 3,
                ACTION_SUMMON_STORMBEAK     = 4,
                ACTION_MYLRA_SAY_OVER_HERE  = 5,
                ACTION_MYLRA_CAST_CHAINS    = 6,
                ACTION_ENTER_STORMBEAK      = 7,
                ACTION_SAY_LET_ME_GO        = 8,
                ACTION_MYLRA_SAY_FREAK      = 9,
                ACTION_STORMBEAK_FLY_AWAY_1 = 10,
                ACTION_STORMBEAK_FLY_AWAY_2 = 11,
                ACTION_DESPAWN              = 12,

                SAY_I_GIVE_UP               = 1,
                SAY_GOTCHA                  = 2,
                SAY_PIPSQUEAK               = 3,
                SAY_LET_ME_GO               = 4,

                MYLRA_SAY_OVER_HERE         = 1,
                MYLRA_SAY_FREAK             = 2,

                MORNOROKK_DESPAWN_EVENT_ID  = 1000000,
            };

            EventMap events;
            ObjectGuid stormbeakGUID;
            ObjectGuid mylraGUID;
            bool subdued;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                stormbeakGUID.Clear();
                mylraGUID.Clear();
                subdued = false;
                me->setFaction(14);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!subdued && me->HealthBelowPctDamaged(30, damage))
                {
                    subdued = true;
                    Talk(SAY_I_GIVE_UP);
                    me->setFaction(35);
                    me->RemoveAllAuras();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->CombatStop(true);
                    me->SetFacingToObject(attacker);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(30000), true, MORNOROKK_DESPAWN_EVENT_ID);
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                passenger->m_movementInfo.transport.pos.Relocate(-0.4416f, -1.4166f, 1.5417f);
                enterPos.Relocate(-0.4416f, -1.4166f, 1.5417f);
            }

            void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool apply)
            {
                if (apply)
                {
                    me->m_Events.DeleteEventId(MORNOROKK_DESPAWN_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_GOTCHA), me->m_Events.CalculateTime(1000));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SAY_GOTCHA:
                        Talk(SAY_GOTCHA);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_JUMP), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_MORNOROKK_JUMP:
                        me->CastSpell((Unit*)NULL, 79799, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_JUMP), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_FINISH_JUMP:
                        Talk(SAY_PIPSQUEAK);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_STORMBEAK), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_SUMMON_STORMBEAK:
                        {
                            if (Transport* transport = me->GetTransport())
                            {
                                if (Creature* stormbeak = transport->SummonPassenger(42887, StormbeakSP, TEMPSUMMON_MANUAL_DESPAWN, NULL, 0, me))
                                {
                                    stormbeakGUID = stormbeak->GetGUID();

                                    if (Creature* mylra = me->SummonCreature(42892, *stormbeak))
                                    {
                                        mylraGUID = mylra->GetGUID();
                                        mylra->EnterVehicle(stormbeak);
                                    }

                                    stormbeak->GetMotionMaster()->MoveSplinePoint(-29.08215f, 0.4669991f, 9.560181f, 15.f, false, true, NULL, 0.f, true);
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_OVER_HERE), me->m_Events.CalculateTime(stormbeak->GetSplineDuration()));
                                }
                            }
                        }
                        break;
                    case ACTION_MYLRA_SAY_OVER_HERE:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_OVER_HERE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_CAST_CHAINS), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_MYLRA_CAST_CHAINS:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                mylra->CastSpell(me, 80069, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENTER_STORMBEAK), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_ENTER_STORMBEAK:
                        {
                            me->ExitVehicle();
                            me->CastSpell((Unit*)NULL, 80633, false);
                            me->CastSpell(me, 51254, false);
                            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);

                            if (Creature* stormbeak = ObjectAccessor::GetCreature(*me, stormbeakGUID))
                                me->EnterVehicle(stormbeak);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LET_ME_GO), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_SAY_LET_ME_GO:
                        Talk(SAY_LET_ME_GO);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_FREAK), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_MYLRA_SAY_FREAK:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_FREAK);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STORMBEAK_FLY_AWAY_1), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_STORMBEAK_FLY_AWAY_1:
                        {
                            if (Creature* stormbeak = ObjectAccessor::GetCreature(*me, stormbeakGUID))
                            {
                                stormbeak->GetMotionMaster()->MoveSplinePoint(1.855103f, 0.6798706f, -34.32904f, 15.f, false, true, NULL, 0.f, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STORMBEAK_FLY_AWAY_2), me->m_Events.CalculateTime(stormbeak->GetSplineDuration()));
                            }
                        }
                        break;
                    case ACTION_STORMBEAK_FLY_AWAY_2:
                        {
                            if (Creature* stormbeak = ObjectAccessor::GetCreature(*me, stormbeakGUID))
                            {
                                stormbeak->GetMotionMaster()->MoveSplinePoint(6.58313f, -26.1589f, -42.17334f, 15.f, false, true, NULL, 0.f, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(stormbeak->GetSplineDuration()));
                            }
                        }
                        break;
                    case ACTION_DESPAWN:
                        {
                            me->ExitVehicle();

                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                            {
                                mylra->ExitVehicle();
                                mylra->DespawnOrUnsummon();
                            }

                            if (Creature* stormbeak = ObjectAccessor::GetCreature(*me, stormbeakGUID))
                                stormbeak->DespawnOrUnsummon();

                            mylraGUID.Clear();
                            stormbeakGUID.Clear();
                            me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 0);
                events.ScheduleEvent(EVENT_CORRUPTION, urand(3500, 7000));
                events.ScheduleEvent(EVENT_FEAR, urand(10000, 20000));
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
                        case EVENT_SHADOW_BOLT:
                            me->CastSpell(me->GetVictim(), 9613, false);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, 3000);
                            break;
                        case EVENT_CORRUPTION:
                            me->CastSpell(me->GetVictim(), 32063, false);
                            events.ScheduleEvent(EVENT_CORRUPTION, urand(10000, 20000));
                            break;
                        case EVENT_FEAR:
                            me->CastSpell(me->GetVictim(), 22678, false);
                            events.ScheduleEvent(EVENT_FEAR, urand(15000, 30000));
                            break;
                    }
                }
            }
        };
};

class npc_deepholm_stormbeak_interrogation : public CreatureScript
{
    public:
        npc_deepholm_stormbeak_interrogation() : CreatureScript("npc_deepholm_stormbeak_interrogation") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature)
                : VehicleAI(creature)
                , mylraGUID()
                , mornorokkGUID()
            { }

            enum
            {
                ACTION_MOVE_TO_ROTOR                    = 1,
                ACTION_MOVE_DOWN                        = 2,
                ACTION_MOVE_UP                          = 3,
                ACTION_MYLRA_SAY_SUNSHINE               = 4,
                ACTION_MORNOROKK_SAY_WAIT               = 5,
                ACTION_MYLRA_SAY_DAUGHTER               = 6,
                ACTION_MYLRA_SAY_OGRE                   = 7,
                ACTION_MORNOROKK_SAY_STOP_ID            = 8,
                ACTION_MYLRA_SAY_YOU_CAN_START          = 9,
                ACTION_MORNOROKK_SAY_DELIVERED          = 10,
                ACTION_MORNOROKK_SAY_PULL_ME_UP         = 11,
                ACTION_MYLRA_SAY_NOT_IN_DANGER          = 12,
                ACTION_SUMMON_WIND_SERVANTS             = 13,
                ACTION_MORNOROKK_SAY_WHAT_HAVE_YOU_DONE = 14,
                ACTION_MORNOROKK_CAST_CHAIN_LIGHTNING   = 15,
                ACTION_MORNOROKK_FALL                   = 16,
                ACTION_MORNOROKK_FALL_TO_ROTOR          = 17,
                ACTION_MYLRA_SAY_INTERESTING            = 18,
                ACTION_MOVE_BACK_1                      = 19,
                ACTION_MOVE_BACK_2                      = 20,
                ACTION_DESPAWN                          = 21,

                MYLRA_SAY_SUNSHINE                      = 1,
                MYLRA_SAY_DAUGHTER                      = 2,
                MYLRA_SAY_OGRE                          = 3,
                MYLRA_SAY_YOU_CAN_START                 = 4,
                MYLRA_SAY_NOT_IN_DANGER                 = 5,
                MYLRA_SAY_INTERESTING                   = 6,

                MORNOROKK_SAY_WAIT                      = 1,
                MORNOROKK_SAY_STOP_ID                   = 2,
                MORNOROKK_SAY_DELIVERED                 = 3,
                MORNOROKK_SAY_PULL_ME_UP                = 4,
                MORNOROKK_SAY_WHAT_HAVE_YOU_DONE        = 5,
            };

            ObjectGuid mylraGUID;
            ObjectGuid mornorokkGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());

                if (Creature* mylra = me->SummonCreature(42965, *me))
                {
                    mylraGUID = mylra->GetGUID();
                    mylra->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());
                    mylra->EnterVehicle(me, 0);
                }

                if (Creature* mornorokk = me->SummonCreature(42964, *me))
                {
                    mornorokkGUID = mornorokk->GetGUID();
                    mornorokk->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());
                    mornorokk->EnterVehicle(me, 1);
                    mornorokk->CastSpell(me, 80706, false);
                }

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_ROTOR), me->m_Events.CalculateTime(2000));
            }

            void OnDespawn()
            {
                if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                    mylra->DespawnOrUnsummon();

                if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                    mornorokk->DespawnOrUnsummon();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MOVE_TO_ROTOR:
                        me->GetMotionMaster()->MoveSplinePoint(-20.05005f, 56.88869f, 26.37808f, 15.f, false, true, NULL, 0.f, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_SUNSHINE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_DOWN), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_MOVE_DOWN:
                        me->GetMotionMaster()->MoveSplinePoint(-21.75464f, 57.59444f, 12.40439f, 15.f, false, true, NULL, 0.f, true);
                        break;
                    case ACTION_MOVE_UP:
                        me->GetMotionMaster()->MoveSplinePoint(-21.8772f, 57.44263f, 23.87943f, 15.f, false, true, NULL, 0.f, true);
                        break;
                    case ACTION_MYLRA_SAY_SUNSHINE:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_SUNSHINE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_SAY_WAIT), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_MORNOROKK_SAY_WAIT:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                                if (mornorokk->IsAIEnabled())
                                    mornorokk->AI()->Talk(MORNOROKK_SAY_WAIT);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_UP), me->m_Events.CalculateTime(3000));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_DAUGHTER), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_MYLRA_SAY_DAUGHTER:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_DAUGHTER);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_DOWN), me->m_Events.CalculateTime(6000));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_OGRE), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_MYLRA_SAY_OGRE:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_OGRE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_UP), me->m_Events.CalculateTime(5000));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_SAY_STOP_ID), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_MORNOROKK_SAY_STOP_ID:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                                if (mornorokk->IsAIEnabled())
                                    mornorokk->AI()->Talk(MORNOROKK_SAY_STOP_ID);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_DOWN), me->m_Events.CalculateTime(8000));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_YOU_CAN_START), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_MYLRA_SAY_YOU_CAN_START:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_YOU_CAN_START);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_SAY_DELIVERED), me->m_Events.CalculateTime(10000));
                        }
                        break;
                    case ACTION_MORNOROKK_SAY_DELIVERED:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                                if (mornorokk->IsAIEnabled())
                                    mornorokk->AI()->Talk(MORNOROKK_SAY_DELIVERED);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_SAY_PULL_ME_UP), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_MORNOROKK_SAY_PULL_ME_UP:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                                if (mornorokk->IsAIEnabled())
                                    mornorokk->AI()->Talk(MORNOROKK_SAY_PULL_ME_UP);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_NOT_IN_DANGER), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_MYLRA_SAY_NOT_IN_DANGER:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_NOT_IN_DANGER);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_WIND_SERVANTS), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_SUMMON_WIND_SERVANTS:
                        me->CastSpell((Unit*)NULL, 80713, false);
                        me->CastSpell((Unit*)NULL, 80714, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_SAY_WHAT_HAVE_YOU_DONE), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_MORNOROKK_SAY_WHAT_HAVE_YOU_DONE:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                                if (mornorokk->IsAIEnabled())
                                    mornorokk->AI()->Talk(MORNOROKK_SAY_WHAT_HAVE_YOU_DONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_CAST_CHAIN_LIGHTNING), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_MORNOROKK_CAST_CHAIN_LIGHTNING:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                                mornorokk->CastSpell((Unit*)NULL, 80998, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_FALL), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_MORNOROKK_FALL:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                            {
                                mornorokk->setVehicleEjectPos(-21.75464f, 57.59444f, 5.40439f, me->GetOrientation());
                                mornorokk->ExitVehicle();
                                mornorokk->ExitTransport();
                                mornorokk->GetMotionMaster()->MoveFall();
                            }

                            me->RemoveAura(80706);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORNOROKK_FALL_TO_ROTOR), me->m_Events.CalculateTime(50));
                        }
                        break;
                    case ACTION_MORNOROKK_FALL_TO_ROTOR:
                        {
                            if (Creature* mornorokk = ObjectAccessor::GetCreature(*me, mornorokkGUID))
                            {
                                mornorokk->CastSpell(mornorokk, 80705, false);
                                mornorokk->SetDisplayId(11686);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MYLRA_SAY_INTERESTING), me->m_Events.CalculateTime(1500));
                        }
                        break;
                    case ACTION_MYLRA_SAY_INTERESTING:
                        {
                            if (Creature* mylra = ObjectAccessor::GetCreature(*me, mylraGUID))
                                if (mylra->IsAIEnabled())
                                    mylra->AI()->Talk(MYLRA_SAY_INTERESTING);

                            if (Player* summoner = me->ToTempSummon()->GetSummonerPlayer())
                                summoner->KilledMonsterCredit(43198);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_BACK_1), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_MOVE_BACK_1:
                        me->GetMotionMaster()->MoveSplinePoint(36.17163f, 42.62024f, 41.47714f, 15.f, false, true, NULL, 0.f, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_BACK_2), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_MOVE_BACK_2:
                        me->GetMotionMaster()->MoveSplinePoint(50.04089f, 2.538391f, 42.23047f, 15.f, false, true, NULL, 0.f, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_DESPAWN:
                        me->DespawnOrUnsummon();
                        break;
                }
            }
        };
};

class npc_deepholm_enslaved_miner : public CreatureScript
{
    public:
        npc_deepholm_enslaved_miner() : CreatureScript("npc_deepholm_enslaved_miner") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_RESCUE_ENSLAVED_VILLAGER  = 70354,
            };

            void SpellHit(Unit* caster, SpellInfo const* spell)
            {
                if (spell->Id == SPELL_RESCUE_ENSLAVED_VILLAGER)
                {
                    if (Player* player = caster->ToPlayer())
                    {
                        QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_QUESTION_THE_SLAVES);

                        if (itr == player->getQuestStatusMap().end())
                            return;

                        QuestStatusData& questStatus = itr->second;

                        uint16 savedMinersCount = questStatus.CreatureOrGOCount[0];

                        if (savedMinersCount < 6)
                        {
                            Talk(savedMinersCount, player->GetGUID(), true);
                            player->KilledMonsterCredit(44772);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                            me->ForcedDespawn(3000);
                        }
                    }
                }
            }
        };
};

class go_deepholm_trogg_crate : public GameObjectScript
{
    public:
        go_deepholm_trogg_crate() : GameObjectScript("go_deepholm_trogg_crate") { }

    private:
        enum
        {
            TROGG_SAY_CRATE = 1,
        };

        bool OnGossipHello(Player* player, GameObject* /*go*/)
        {
            if (Creature* trogg = player->SummonCreature(44936, 613.85f, -616.598f, 144.807f, 1.898f, TEMPSUMMON_TIMED_DESPAWN, 60000))
            {
                if (trogg->IsAIEnabled())
                {
                    trogg->AI()->Talk(TROGG_SAY_CRATE, player->GetGUID(), true);
                    trogg->AI()->AttackStart(player);
                }
            }

            return false;
        }
};

class at_deepholm_quicksilver : public AreaTriggerScript
{
    public:
        at_deepholm_quicksilver() : AreaTriggerScript("at_deepholm_quicksilver") { }

    private:
        enum
        {
            OGRE_SAY_SHE_COMES      = 1,

            DEFAULT_BASIC_EVENT_IT  = 1000000,
        };

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (player->HasAura(83699) && player->GetQuestStatus(QUEST_QUICKSILVER_SUBMERSION) == QUEST_STATUS_INCOMPLETE)
            {
                if (Creature* millhouse = player->FindNearestCreature(44875, 30.f))
                {
                    if (Creature* ogre = millhouse->FindNearestCreature(44879, 30.f))
                        if (ogre->IsAIEnabled())
                            ogre->AI()->Talk(OGRE_SAY_SHE_COMES, player->GetGUID(), true);

                    millhouse->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_IT + player->GetGUID().GetCounter());
                    millhouse->m_Events.AddEvent(new DelayEventCastSpell(millhouse, 95405, player->GetGUID()), millhouse->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_IT + player->GetGUID().GetCounter());
                }
            }

            return true;
        }
};

class npc_deepholm_quicksilver_submersion_camera : public CreatureScript
{
    public:
        npc_deepholm_quicksilver_submersion_camera() : CreatureScript("npc_deepholm_quicksilver_submersion_camera") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                EVENT_SUMMON_EVENT_CREATURES    = 1,
                EVENT_AZIL_SAY_FORGEMASTER      = 2,
                EVENT_MILLHOUSE_SAY_FRAGMENT    = 3,
                EVENT_AZIL_SAY_WELL_DONE        = 4,
                EVENT_MILLHOUSE_SAY_OF_COURSE   = 5,
                EVENT_MILLHOUSE_SAY_ME_ASKING   = 6,
                EVENT_AZIL_SAY_WE_HAVE_FRIENDS  = 7,
                EVENT_AZIL_GO_AWAY              = 8,
                EVENT_DESPAWN                   = 9,

                AZIL_SAY_FORGEMASTER            = 1,
                AZIL_SAY_WELL_DONE              = 2,
                AZIL_SAY_WE_HAVE_FRIENDS        = 3,

                MILLHOUSE_SAY_FRAGMENT          = 1,
                MILLHOUSE_SAY_OF_COURSE         = 2,
                MILLHOUSE_SAY_ME_ASKING         = 3,
            };

            EventMap events;
            ObjectGuid millhouseGUID;
            ObjectGuid azilGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->SetPhaseMask(2, true);
                summoner->SetPhaseMask(2, true);
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_SEER_CREATURE, summoner->GetGUID());
                events.ScheduleEvent(EVENT_SUMMON_EVENT_CREATURES, 500);
            }

            void JustSummoned(Creature* summoned)
            {
                summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_SEER_CREATURE, me->ToTempSummon()->GetSummonerGUID());

                switch (summoned->GetEntry())
                {
                    case 51434:
                        millhouseGUID = summoned->GetGUID();
                        break;
                    case 44881:
                        azilGUID = summoned->GetGUID();
                        summoned->GetMotionMaster()->MoveSplinePath(1, false, true, 3.5f);
                        break;
                }
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    who->CastSpell(who, 89404, false);
            }

            void OnDespawn()
            {
                if (Creature* azil = ObjectAccessor::GetCreature(*me, azilGUID))
                    azil->DespawnOrUnsummon();

                if (Creature* millhouse = ObjectAccessor::GetCreature(*me, millhouseGUID))
                    millhouse->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_EVENT_CREATURES:
                            me->CastSpell((Unit*)NULL, 95398, false);
                            me->CastSpell((Unit*)NULL, 95404, false);
                            events.ScheduleEvent(EVENT_AZIL_SAY_FORGEMASTER, 8500);
                            break;
                        case EVENT_AZIL_SAY_FORGEMASTER:
                            {
                                if (Creature* azil = ObjectAccessor::GetCreature(*me, azilGUID))
                                    if (azil->IsAIEnabled())
                                        azil->AI()->Talk(AZIL_SAY_FORGEMASTER, me->ToTempSummon()->GetSummonerGUID(), true);

                                events.ScheduleEvent(EVENT_MILLHOUSE_SAY_FRAGMENT, 8000);
                            }
                            break;
                        case EVENT_MILLHOUSE_SAY_FRAGMENT:
                            {
                                if (Creature* millhouse = ObjectAccessor::GetCreature(*me, millhouseGUID))
                                    if (millhouse->IsAIEnabled())
                                        millhouse->AI()->Talk(MILLHOUSE_SAY_FRAGMENT, me->ToTempSummon()->GetSummonerGUID(), true);

                                me->CastSpell((Unit*)NULL, 83916, false);
                                events.ScheduleEvent(EVENT_AZIL_SAY_WELL_DONE, 5000);
                            }
                            break;
                        case EVENT_AZIL_SAY_WELL_DONE:
                            {
                                if (Creature* azil = ObjectAccessor::GetCreature(*me, azilGUID))
                                    if (azil->IsAIEnabled())
                                        azil->AI()->Talk(AZIL_SAY_WELL_DONE, me->ToTempSummon()->GetSummonerGUID(), true);

                                events.ScheduleEvent(EVENT_MILLHOUSE_SAY_OF_COURSE, 4000);
                            }
                            break;
                        case EVENT_MILLHOUSE_SAY_OF_COURSE:
                            {
                                if (Creature* millhouse = ObjectAccessor::GetCreature(*me, millhouseGUID))
                                    if (millhouse->IsAIEnabled())
                                        millhouse->AI()->Talk(MILLHOUSE_SAY_OF_COURSE, me->ToTempSummon()->GetSummonerGUID(), true);

                                events.ScheduleEvent(EVENT_MILLHOUSE_SAY_ME_ASKING, 5500);
                            }
                            break;
                        case EVENT_MILLHOUSE_SAY_ME_ASKING:
                            {
                                if (Creature* millhouse = ObjectAccessor::GetCreature(*me, millhouseGUID))
                                    if (millhouse->IsAIEnabled())
                                        millhouse->AI()->Talk(MILLHOUSE_SAY_ME_ASKING, me->ToTempSummon()->GetSummonerGUID(), true);

                                events.ScheduleEvent(EVENT_AZIL_SAY_WE_HAVE_FRIENDS, 10000);
                            }
                            break;
                        case EVENT_AZIL_SAY_WE_HAVE_FRIENDS:
                            {
                                if (Creature* azil = ObjectAccessor::GetCreature(*me, azilGUID))
                                    if (azil->IsAIEnabled())
                                        azil->AI()->Talk(AZIL_SAY_WE_HAVE_FRIENDS, me->ToTempSummon()->GetSummonerGUID(), true);

                                events.ScheduleEvent(EVENT_AZIL_GO_AWAY, 5000);
                            }
                            break;
                        case EVENT_AZIL_GO_AWAY:
                            {
                                if (Creature* azil = ObjectAccessor::GetCreature(*me, azilGUID))
                                    azil->GetMotionMaster()->MoveSplinePath(2, false, true, 3.5f);

                                events.ScheduleEvent(EVENT_DESPAWN, 5000);
                            }
                            break;
                        case EVENT_DESPAWN:
                            me->CastSpell((Unit*)NULL, 85215, false);
                            me->CastSpell(me, 51254, false);
                            break;
                    }
                }
            }
        };
};

class spell_deepholm_despawn_event_creature : public SpellScriptLoader
{
    public:
        spell_deepholm_despawn_event_creature() : SpellScriptLoader("spell_deepholm_despawn_event_creature") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class SummonerFilter
            {
                public:
                    SummonerFilter(ObjectGuid summonerGUID)
                        : m_summonerGUID(summonerGUID)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Creature* target = object->ToCreature())
                            if (target->IsSummon())
                                return !(target->IsSummon() && target->ToTempSummon()->GetSummonerGUID() == m_summonerGUID);

                        return true;
                    }

                private:
                    ObjectGuid m_summonerGUID;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                ObjectGuid summonerGUID;

                if (Unit* caster = GetCaster())
                    if (Creature* creature = caster->ToCreature())
                        if (creature->IsSummon())
                            summonerGUID = creature->ToTempSummon()->GetSummonerGUID();

                targets.remove_if(SummonerFilter(summonerGUID));
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->DespawnOrUnsummon();
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_maziel : public CreatureScript
{
    public:
        npc_deepholm_maziel() : CreatureScript("npc_deepholm_maziel") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_MERCURIAL_ABSORPTION  = 1,
                EVENT_MERCURY_RAIN          = 2,

                SPELL_MERCURIAL_ABSORPTION  = 86766,
                SPELL_MERCURY_RAIN          = 86810,

                SAY_AGGRO                   = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_MERCURIAL_ABSORPTION, urand(2500, 5000));
                events.ScheduleEvent(EVENT_MERCURY_RAIN, urand(5000, 10000));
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
                        case EVENT_MERCURIAL_ABSORPTION:
                            me->CastSpell(me, SPELL_MERCURIAL_ABSORPTION, false);
                            events.ScheduleEvent(EVENT_MERCURIAL_ABSORPTION, urand(5000, 10000));
                            break;
                        case EVENT_MERCURY_RAIN:
                            me->CastSpell(me, SPELL_MERCURY_RAIN, false);
                            events.ScheduleEvent(EVENT_MERCURY_RAIN, urand(15000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_mercurial_absorption : public SpellScriptLoader
{
    public:
        spell_deepholm_mercurial_absorption() : SpellScriptLoader("spell_deepholm_mercurial_absorption") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnProc(AuraEffect const*, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                Unit* caster = GetCaster();
                Unit* target = eventInfo.GetActor();
                const SpellInfo* spellInfo = eventInfo.GetSpellInfo();

                if (caster && target && spellInfo)
                    caster->CastSpell(target, spellInfo, true);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl;
        }
};

class spell_deepholm_mercury_rain : public SpellScriptLoader
{
    public:
        spell_deepholm_mercury_rain() : SpellScriptLoader("spell_deepholm_mercury_rain") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    for (uint8 i = 0; i < urand(5, 10); ++i)
                        caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[effIndex].BasePoints, false);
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

class spell_deepholm_carve_meat : public SpellScriptLoader
{
    public:
        spell_deepholm_carve_meat() : SpellScriptLoader("spell_deepholm_carve_meat") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                SPELL_MAKE_MEAT = 106020,
                MODEL_ID_CURVED = 31843,
            };

            SpellCastResult CheckCast()
            {
                if (Unit* target = GetExplTargetUnit())
                    if (target->GetDisplayId() == MODEL_ID_CURVED)
                        return SPELL_FAILED_BAD_TARGETS;

                return SPELL_CAST_OK;
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->SetDisplayId(MODEL_ID_CURVED);
                    caster->CastSpell(caster, SPELL_MAKE_MEAT, true);
                }
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_stonescale_matriarch : public CreatureScript
{
    public:
        npc_deepholm_stonescale_matriarch() : CreatureScript("npc_deepholm_stonescale_matriarch") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_STONE_SPIKE       = 1,
                EVENT_SAND_BREATH       = 2,

                INFORM_SUMMONER_APPEAR  = 1,
                INFORM_SNARED           = 2,

                ACTION_MOVE_GROUND      = 1,
                ACTION_ON_THE_GROUND    = 2,
                ACTION_SNARED           = 3,
                ACTION_DESPAWN          = 4,
            };

            EventMap events;
            SummonList summons;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());

                if (ObjectGuid guid = Deepholm::sDeepholmScriptMgr->GetCreatureGUID(me->GetEntry()))
                {
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                        creature->DespawnOrUnsummon();

                    Deepholm::sDeepholmScriptMgr->RemoveCreature(me->GetEntry());
                }

                Deepholm::sDeepholmScriptMgr->AddCreature(me);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void EnterEvadeMode()
            {
                me->DespawnOrUnsummon();
            }

            void IsSummonedBy(Unit* summoner)
            {
                Talk(INFORM_SUMMONER_APPEAR, summoner->GetGUID(), true);
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 20.f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MOVE_GROUND:
                        me->GetMotionMaster()->MoveLand(0, -102.976f, 456.196f, 165.1679f, 2.5f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_THE_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_ON_THE_GROUND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->SendSetPlayHoverAnim(false);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                        me->SendMovementSetSplineAnim(Movement::ToGround);
                        me->SetHomePosition(-102.976f, 456.196f, 165.1679f, 2.64f);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SNARED), me->m_Events.CalculateTime(500));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SNARED:
                        {
                            Talk(INFORM_SNARED);
                            me->CastSpell(me, 83852, false);

                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                AttackStart(summoner);
                                me->AddThreat(summoner, std::numeric_limits<float>::max());
                            }

                            struct TwilightSnareBunnyPos
                            {
                                Position BunnyA;
                                Position BunnyB;
                            };

                            static const TwilightSnareBunnyPos TSBunnySP[4] =
                            {
                                { { -111.215f, 449.123f, 165.9023f, 0.645f }, { -94.7951f, 463.863f, 164.3413f, 0.000f } },
                                { { -94.7899f, 447.352f, 165.1143f, 0.645f }, { -110.844f, 465.273f, 166.1943f, 0.645f } },
                                { { -91.8438f, 456.210f, 163.9273f, 5.410f }, { -113.880f, 457.269f, 166.4653f, 6.056f } },
                                { { -102.267f, 468.495f, 164.7563f, 6.056f }, { -103.446f, 444.460f, 165.3283f, 6.056f } },
                            };

                            for (uint8 i = 0; i < 4; ++i)
                            {
                                Creature* bunnyA = me->SummonCreature(44144, TSBunnySP[i].BunnyA);
                                Creature* bunnyB = me->SummonCreature(44144, TSBunnySP[i].BunnyB);

                                if (bunnyA && bunnyB)
                                    bunnyA->CastSpell(bunnyB, 82576, false);
                            }
                        }
                        break;
                    case ACTION_DESPAWN:
                        me->DespawnOrUnsummon();
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_STONE_SPIKE, 0);
                events.ScheduleEvent(EVENT_SAND_BREATH, urand(3500, 7000));
            }

            void OnDespawn()
            {
                summons.DespawnAll();
                Deepholm::sDeepholmScriptMgr->RemoveCreature(me->GetEntry());
            }

            void JustDied(Unit* /*killer*/)
            {
                summons.DespawnAll();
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
                        case EVENT_STONE_SPIKE:
                            me->CastSpell(me->GetVictim(), 83861, false);
                            events.ScheduleEvent(EVENT_STONE_SPIKE, 2000);
                            break;
                        case EVENT_SAND_BREATH:
                            me->CastSpell((Unit*)NULL, 85802, false);
                            events.ScheduleEvent(EVENT_SAND_BREATH, urand(10000, 15000));
                            break;
                    }
                }
            }
        };
};

class spell_deepholm_send_event : public SpellScriptLoader
{
    public:
        spell_deepholm_send_event() : SpellScriptLoader("spell_deepholm_send_event") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleSendEvent(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    Deepholm::sDeepholmScriptMgr->ProcessEvent(caster, GetSpellInfo()->Effects[effIndex].MiscValue, NULL);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_stonescale_drake : public CreatureScript
{
    public:
        npc_deepholm_stonescale_drake() : CreatureScript("npc_deepholm_stonescale_drake") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_VICTIM  = 1,
                EVENT_STONE_SPIKE   = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
            }

            void JustSummoned(Creature* summoned)
            {
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
                events.ScheduleEvent(EVENT_STONE_SPIKE, urand(3500, 7000));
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
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (!me->IsWithinMeleeRange(target))
                                    {
                                        float x, y, z = target->GetPositionZ();
                                        me->GetNearPoint2D(x, y, me->GetDistance2d(target), me->GetAngle(target));
                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z + 4.f);
                                        init.Launch();
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                            }
                            break;
                        case EVENT_STONE_SPIKE:
                            me->CastSpell(me->GetVictim(), 83861, false);
                            events.ScheduleEvent(EVENT_STONE_SPIKE, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_twilight_dragonstalker : public CreatureScript
{
    public:
        npc_deepholm_twilight_dragonstalker() : CreatureScript("npc_deepholm_twilight_dragonstalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_SIPHON_DRAKE = 1,
            };

            void InitializeAI()
            {
                JustReachedHome();
            }

            void JustReachedHome()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SIPHON_DRAKE), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SIPHON_DRAKE)
                    if (Creature* drake = me->FindNearestCreature(43971, 30.f))
                        if (drake->HasAura(29266))
                            me->CastSpell(drake, 82355, false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_disrupt_gate : public SpellScriptLoader
{
    public:
        spell_deepholm_disrupt_gate() : SpellScriptLoader("spell_deepholm_disrupt_gate") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (caster && target)
                {
                    if (Player* player = caster->ToPlayer())
                    {
                        player->KilledMonsterCredit(target->GetEntry());

                        switch (target->GetEntry())
                        {
                            case 44930:
                                player->CastSpell(player, 83886, false);
                                player->CastSpell(player, 74967, false);
                                break;
                            case 44931:
                                player->CastSpell(player, 83887, false);
                                player->CastSpell(player, 74968, false);
                                break;
                        }
                    }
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

class npc_deepholm_earthcaller_yevaa : public CreatureScript
{
    public:
        npc_deepholm_earthcaller_yevaa() : CreatureScript("npc_deepholm_earthcaller_yevaa") { }

    private:
        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_WHERES_GOLDMINE)
            {
                player->CastSpell(player, SPELL_INVISIBILITY_DETECTION_1, false);
                player->SaveToDB();
            }

            return false;
        }
};

const GOPosition AbyssionGOSP[3] =
{
    { 180.424f, -510.451f, 171.881f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 185.203f, -502.891f, 171.705f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 185.203f, -502.891f, 171.705f, 0.f, 0.f, 0.f, 0.f, 0.f },
};

class npc_deepholm_abyssion : public CreatureScript
{
    public:
        npc_deepholm_abyssion() : CreatureScript("npc_deepholm_abyssion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_RIFT_BARRAGE      = 1,
                EVENT_TWILIGHT_SHIELD   = 2,
                EVENT_SHADOW_NOVA       = 3,
                EVENT_TWILIGHT_BREATH   = 4,

                INFORM_SUMMONER_APPEAR  = 1,
                INFORM_SNARED           = 2,
                INFORM_SHADOW_NOVA      = 3,
                INFORM_FRAGMENT_DROPS   = 4,

                ACTION_MOVE_GROUND      = 1,
                ACTION_ON_THE_GROUND    = 2,
                ACTION_SNARED           = 3,
                ACTION_DESPAWN          = 4,
            };

            EventMap events;
            SummonList summons;
            ObjectGuid bannerGUID;
            ObjectGuid fragmentGUID;
            ObjectGuid fragmentFrameGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());

                if (ObjectGuid guid = Deepholm::sDeepholmScriptMgr->GetCreatureGUID(me->GetEntry()))
                {
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                        creature->DespawnOrUnsummon();

                    Deepholm::sDeepholmScriptMgr->RemoveCreature(me->GetEntry());
                }

                Deepholm::sDeepholmScriptMgr->AddCreature(me);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void EnterEvadeMode()
            {
                me->DespawnOrUnsummon();
            }

            void IsSummonedBy(Unit* summoner)
            {
                Talk(INFORM_SUMMONER_APPEAR, summoner->GetGUID(), true);
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 20.f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));

                if (GameObject* go = summoner->SummonGameObject(205206, AbyssionGOSP[0]))
                    bannerGUID = go->GetGUID();

                static const Position ShamanSP[2] =
                {
                    { 203.012f, -606.971f, 171.0233f, 1.308997f },
                    { 205.851f, -608.720f, 171.7320f, 1.463159f },
                };

                for (uint8 i = 0; i < 2; ++i)
                {
                    if (Creature* shaman = summoner->SummonCreature(44998, ShamanSP[i]))
                    {
                        if (shaman->IsAIEnabled())
                            shaman->AI()->SetData(TYPE_CREATURE_SCRIPT_ID, i);

                        summons.Summon(shaman);
                    }
                }

                static const Position MylraSP = { 204.632f, -607.01f, 171.1233f, 1.370636f };

                if (Creature* mylra = summoner->SummonCreature(44956, MylraSP))
                    summons.Summon(mylra);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MOVE_GROUND:
                        me->GetMotionMaster()->MoveLand(0, 181.f, -511.441f, 171.9665f, 2.5f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_THE_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_ON_THE_GROUND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->SendSetPlayHoverAnim(false);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                        me->SendMovementSetSplineAnim(Movement::ToGround);
                        me->SetHomePosition(181.f, -511.441f, 171.9665f, 2.64f);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SNARED), me->m_Events.CalculateTime(500));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SNARED:
                        {
                            Talk(INFORM_SNARED);
                            me->CastSpell(me, 83852, false);

                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                AttackStart(summoner);
                                me->AddThreat(summoner, std::numeric_limits<float>::max());
                            }

                            struct TwilightSnareBunnyPos
                            {
                                Position BunnyA;
                                Position BunnyB;
                            };

                            static const TwilightSnareBunnyPos TSBunnySP[4] =
                            {
                                { { 180.578f, -522.413f, 171.6163f, 6.056f }, { 181.757f, -498.377f, 171.5233f, 6.056f } },
                                { { 173.181f, -501.599f, 171.3813f, 0.645f }, { 189.234f, -519.519f, 171.5863f, 0.645f } },
                                { { 170.144f, -509.604f, 171.3563f, 6.056f }, { 192.181f, -510.661f, 171.3543f, 5.410f } },
                                { { 172.809f, -517.748f, 171.4723f, 0.645f }, { 189.229f, -503.009f, 171.7823f, 0.000f } },
                            };

                            for (uint8 i = 0; i < 4; ++i)
                            {
                                Creature* bunnyA = me->SummonCreature(44144, TSBunnySP[i].BunnyA);
                                Creature* bunnyB = me->SummonCreature(44144, TSBunnySP[i].BunnyB);

                                if (bunnyA && bunnyB)
                                    bunnyA->CastSpell(bunnyB, 82576, false);
                            }
                        }
                        break;
                    case ACTION_DESPAWN:
                        me->DespawnOrUnsummon();
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_RIFT_BARRAGE, 0);
                events.ScheduleEvent(EVENT_TWILIGHT_SHIELD, urand(5000, 10000));
                events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(7000, 14000));
                events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(10000, 20000));
            }

            void OnDespawn()
            {
                if (GameObject* go = ObjectAccessor::GetGameObject(*me, bannerGUID))
                    go->Delete();

                if (GameObject* go = ObjectAccessor::GetGameObject(*me, fragmentGUID))
                    go->Delete();

                if (GameObject* go = ObjectAccessor::GetGameObject(*me, fragmentFrameGUID))
                    go->Delete();

                summons.DespawnAll();
                Deepholm::sDeepholmScriptMgr->RemoveCreature(me->GetEntry());
            }

            void JustDied(Unit* /*killer*/)
            {
                Talk(INFORM_FRAGMENT_DROPS);
                summons.DespawnEntry(44144);
                events.Reset();

                if (GameObject* go = me->SummonGameObject(204967, AbyssionGOSP[1]))
                    fragmentGUID = go->GetGUID();

                if (GameObject* go = me->SummonGameObject(204968, AbyssionGOSP[2]))
                    fragmentFrameGUID = go->GetGUID();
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
                        case EVENT_RIFT_BARRAGE:
                            me->CastSpell(me->GetVictim(), 82878, false);
                            events.ScheduleEvent(EVENT_RIFT_BARRAGE, 2000);
                            break;
                        case EVENT_TWILIGHT_SHIELD:
                            me->CastSpell(me, 84052, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_SHIELD, urand(10000, 20000));
                            break;
                        case EVENT_SHADOW_NOVA:
                            Talk(INFORM_SHADOW_NOVA);
                            me->CastSpell((Unit*)NULL, 82883, false);
                            events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(20000, 30000));
                            break;
                        case EVENT_TWILIGHT_BREATH:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    me->SetFacingTo(me->GetAngle(victim));
                                    me->CastSpell(me->GetVictim(), 82876, false);
                                }

                                events.DelayEvents(4000);
                                events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(8000, 16000));
                            }
                            break;
                    }
                }
            }
        };
};

class npc_deepholm_stormcaller_mylra_at_abyssion : public CreatureScript
{
    public:
        npc_deepholm_stormcaller_mylra_at_abyssion() : CreatureScript("npc_deepholm_stormcaller_mylra_at_abyssion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_LIGHTNING_BOLT        = 1,
                EVENT_HEALING_WAVE          = 2,
                EVENT_HEALING_STREAM_TOTEM  = 3,

                ACTION_AT_POSITION          = 1,

                SAY_HE_IS_COMING            = 1,
            };

            EventMap events;
            SummonList summons;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_AT_POSITION)
                {
                    Talk(SAY_HE_IS_COMING);
                    me->SetHomePosition(*me);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void OnDespawn()
            {
                summons.DespawnAll();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
                events.ScheduleEvent(EVENT_HEALING_STREAM_TOTEM, urand(5000, 10000));
                events.ScheduleEvent(EVENT_HEALING_WAVE, urand(7000, 14000));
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
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 15801, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3000);
                            break;
                        case EVENT_HEALING_STREAM_TOTEM:
                            me->CastSpell((Unit*)NULL, 35199, false);
                            events.ScheduleEvent(EVENT_HEALING_STREAM_TOTEM, urand(15000, 30000));
                            break;
                        case EVENT_HEALING_WAVE:
                            me->CastSpell(me, 84036, false);
                            events.ScheduleEvent(EVENT_HEALING_WAVE, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_earthen_ring_shaman_at_abyssion : public CreatureScript
{
    public:
        npc_deepholm_earthen_ring_shaman_at_abyssion() : CreatureScript("npc_deepholm_earthen_ring_shaman_at_abyssion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_LIGHTNING_BOLT    = 1,
                EVENT_HEALING_WAVE      = 2,
                EVENT_FLAME_SHOCK       = 3,

                ACTION_AT_POSITION      = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CREATURE_SCRIPT_ID)
                {
                    me->GetMotionMaster()->MoveSplinePath(data, false, false, 0.f, false, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_AT_POSITION)
                {
                    me->SetHomePosition(*me);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
                events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(2500, 5000));
                events.ScheduleEvent(EVENT_HEALING_WAVE, urand(7000, 14000));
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
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 57780, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3000);
                            break;
                        case EVENT_FLAME_SHOCK:
                            me->CastSpell(me->GetVictim(), 15039, false);
                            events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(5000, 10000));
                            break;
                        case EVENT_HEALING_WAVE:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    me->CastSpell(summoner, 84036, false);

                                events.ScheduleEvent(EVENT_HEALING_WAVE, urand(7000, 14000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_magmatooth : public CreatureScript
{
    public:
        npc_deepholm_magmatooth() : CreatureScript("npc_deepholm_magmatooth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLAME_SHOCK       = 1,
                EVENT_RUSH_OF_FLAME     = 2,
                EVENT_MAGMA_WAVE        = 3,

                ACTION_SAY_DEEPHOLM     = 1,
                ACTION_SAY_I_CAN_SENSE  = 2,
                ACTION_SAY_CONTRACT     = 3,

                SAY_DEEPHOLM            = 1,
                SAY_I_CAN_SENSE         = 2,
                SAY_CONTRACT            = 3,
                SAY_NOOOOO              = 4,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (Player* player = summoner->ToPlayer())
                {
                    player->DespawnAllSummonsWithEntry(me->GetEntry());

                    if (player->AddSummonedCreature(me))
                    {
                        me->CastSpell(me, 78293, false);
                        me->SetFacingTo(me->GetAngle(player));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEEPHOLM), me->m_Events.CalculateTime(1000));
                        return;
                    }
                }

                me->DespawnOrUnsummon();
            }

            void OnDespawn()
            {
                if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
                    player->DeleteSummonedWithGuid(me->GetEntry(), me->GetGUID());
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SAY_DEEPHOLM:
                        Talk(SAY_DEEPHOLM);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_I_CAN_SENSE), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_SAY_I_CAN_SENSE:
                        Talk(SAY_I_CAN_SENSE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_CONTRACT), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_SAY_CONTRACT:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                Talk(SAY_CONTRACT, summoner->GetGUID());
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                AttackStart(summoner);
                                me->AddThreat(summoner, std::numeric_limits<float>::max());
                            }
                            else
                                me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(2500, 5000));
                events.ScheduleEvent(EVENT_RUSH_OF_FLAME, urand(2500, 5000));
                events.ScheduleEvent(EVENT_MAGMA_WAVE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                Talk(SAY_NOOOOO);
                events.Reset();

                if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
                    player->DeleteSummonedWithGuid(me->GetEntry(), me->GetGUID());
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
                        case EVENT_FLAME_SHOCK:
                            me->CastSpell(me->GetVictim(), 13729, false);
                            events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(5000, 10000));
                            break;
                        case EVENT_RUSH_OF_FLAME:
                            me->CastSpell(me->GetVictim(), 75025, false);
                            events.ScheduleEvent(EVENT_MAGMA_WAVE, urand(5000, 10000));
                            break;
                        case EVENT_MAGMA_WAVE:
                            me->CastSpell(me->GetVictim(), 83018, false);
                            events.ScheduleEvent(EVENT_RUSH_OF_FLAME, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_goldmines_fire_totem : public CreatureScript
{
    public:
        npc_deepholm_goldmines_fire_totem() : CreatureScript("npc_deepholm_goldmines_fire_totem") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void IsSummonedBy(Unit* summoner)
            {
                if (Player* player = summoner->ToPlayer())
                    if (!player->SelectSummonedCreature(45099))
                        player->CastSpell(player, 82043, false);
            }
        };
};

class spell_deepholm_rush_of_flame : public SpellScriptLoader
{
    public:
        spell_deepholm_rush_of_flame() : SpellScriptLoader("spell_deepholm_rush_of_flame") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    float angle = caster->GetOrientation();
                    float dist = 5.f;
                    float x, y, z;

                    for (uint8 i = 0; i < 4; ++i)
                    {
                        caster->GetNearPoint2D(x, y, dist, angle, false);
                        z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, caster->GetPositionZ());
                        caster->CastSpell(x, y, z, GetSpellInfo()->Effects[effIndex].BasePoints, false);
                        dist += 5.f;
                    }
                }
            }

            void Register()
            {
                OnEffectLaunchTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_initiate_goldmine : public CreatureScript
{
    public:
        npc_deepholm_initiate_goldmine() : CreatureScript("npc_deepholm_initiate_goldmine") { }

    private:
        enum
        {
            SAY_EUREKA = 1,
        };

        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() == QUEST_SOMETHING_THAT_BURNS)
            {
                creature->CastSpell(creature, 80410, false);
                creature->m_Events.AddEvent(new DelayEventTalkTo(creature, SAY_EUREKA, player->GetGUID(), true), creature->m_Events.CalculateTime(3000));
            }

            return false;
        }

        bool OnQuestAccept(Player* player, Creature* /*creature*/, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_TAKE_HIM_TO_THE_EARTHCALLER)
            {
                player->CastSpell(player, 80439, false);
                player->RemoveAura(SPELL_INVISIBILITY_DETECTION_1);
                player->SaveToDB();
            }

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLAME_SHOCK       = 1,
                EVENT_LAVA_BURST        = 2,
                EVENT_LIGHTNING_BOLT    = 3,
                EVENT_STONESKIN_TOTEM   = 4,
                EVENT_SEARING_TOTEM     = 5,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 79892, false);
                me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
                events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(2500, 5000));
                events.ScheduleEvent(EVENT_STONESKIN_TOTEM, urand(2500, 5000));
                events.ScheduleEvent(EVENT_SEARING_TOTEM, urand(3500, 7000));
                events.ScheduleEvent(EVENT_LAVA_BURST, urand(7000, 14000));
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
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 79884, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3000);
                            break;
                        case EVENT_FLAME_SHOCK:
                            me->CastSpell(me->GetVictim(), 79890, false);
                            events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(5000, 10000));
                            break;
                        case EVENT_LAVA_BURST:
                            me->CastSpell(me, 79886, false);
                            events.ScheduleEvent(EVENT_LAVA_BURST, urand(7000, 14000));
                            break;
                        case EVENT_STONESKIN_TOTEM:
                            me->CastSpell((Unit*)NULL, 78222, false);
                            break;
                        case EVENT_SEARING_TOTEM:
                            me->CastSpell((Unit*)NULL, 81203, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_explosive_bonding_compound : public SpellScriptLoader
{
    public:
        spell_deepholm_explosive_bonding_compound() : SpellScriptLoader("spell_deepholm_explosive_bonding_compound") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (caster && target)
                    if (Player* player = caster->ToPlayer())
                        player->KilledMonsterCredit(target->GetEntry());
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

class npc_deepholm_flint_oremantle_follower : public CreatureScript
{
    public:
        npc_deepholm_flint_oremantle_follower() : CreatureScript("npc_deepholm_flint_oremantle_follower") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public FollowerAI
        {
            creature_script_impl(Creature* creature)
                : FollowerAI(creature)
                , speachId(SAY_INTRO)
            { }

            enum
            {
                ACTION_TALK                     = 1,
                ACTION_SAY_EARTHCALLER          = 2,
                ACTION_SAY_AID_TO_STONEHEARTH   = 3,
                ACTION_SAY_CRAG_ROCKCRUSHER     = 4,
                TYPE_SPEACH_ID                  = 1,

                SAY_INTRO                       = 1, // 1 - 9
                SAY_INTRO_DONE                  = 9,
                SAY_EARTHCALLER                 = 10,
                SAY_AID_TO_STONEHEARTH          = 11,
                SAY_CRAG_ROCKCRUSHER            = 12,

                YEVAA_WHAT_HAVE_WE              = 1,
            };

            uint8 speachId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetWalk(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void DespawnOnDistanceFail()
            {
                if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
                    if (!player->IsFlying() && player->GetQuestStatus(QUEST_TAKE_HIM_TO_THE_EARTHCALLER) == QUEST_STATUS_INCOMPLETE)
                        player->CastSpell((Unit*)NULL, 80441, false);
            }

            void OnDespawn()
            {
                if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
                    player->DeleteSummonedWithGuid(me->GetEntry(), me->GetGUID());
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (Player* player = summoner->ToPlayer())
                {
                    // Flint could be despawned by FollowerAI while he too far away from player,
                    // in that case we should get speachId from him and save it in resummoned Flint
                    if (Creature* flint = player->SelectSummonedCreature(me->GetEntry()))
                        if (flint->IsAIEnabled())
                            speachId = flint->AI()->GetData(TYPE_SPEACH_ID);

                    player->DespawnAllSummonsWithEntry(me->GetEntry());

                    if (player->AddSummonedCreature(me))
                    {
                        me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());
                        SetFollowAngle(M_PI);
                        SetMaxFollowDist(20.f);
                        SetIngoreLeaderGroup(true);
                        StartFollow(player);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TALK), me->m_Events.CalculateTime(0));
                        return;
                    }
                }

                me->DespawnOrUnsummon();
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_SPEACH_ID)
                    return speachId;

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TALK:
                        {
                            Talk(speachId, me->ToTempSummon()->GetSummonerGUID(), true);

                            if (speachId < SAY_INTRO_DONE)
                            {
                                ++speachId;
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TALK), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_TRIGGER_SCRIPTED_EVENT:
                        {
                            SetFollowComplete(true);
                            SetMaxFollowDist(100.f);
                            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                            if (Creature* yevaa = me->FindNearestCreature(42573, 50.f))
                            {
                                if (yevaa->IsAIEnabled())
                                    yevaa->AI()->Talk(YEVAA_WHAT_HAVE_WE, me->ToTempSummon()->GetSummonerGUID(), true);

                                me->GetMotionMaster()->MoveSplinePoint(980.056f, 524.094f, -49.335f, 0.f, false, false, yevaa);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_EARTHCALLER), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_SAY_EARTHCALLER:
                        Talk(SAY_EARTHCALLER, me->ToTempSummon()->GetSummonerGUID(), true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_AID_TO_STONEHEARTH), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SAY_AID_TO_STONEHEARTH:
                        Talk(SAY_AID_TO_STONEHEARTH, me->ToTempSummon()->GetSummonerGUID(), true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_CRAG_ROCKCRUSHER), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SAY_CRAG_ROCKCRUSHER:
                        Talk(SAY_CRAG_ROCKCRUSHER, me->ToTempSummon()->GetSummonerGUID(), true);
                        me->DespawnOrUnsummon(30000);
                        break;
                }
            }
        };
};

class at_deepholm_temple_of_earth : public AreaTriggerScript
{
    public:
        at_deepholm_temple_of_earth() : AreaTriggerScript("at_deepholm_temple_of_earth") { }

    private:
        enum
        {
            OGRE_SAY_SHE_COMES      = 1,

            DEFAULT_BASIC_EVENT_IT  = 1000000,
        };

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (Creature* flint = player->SelectSummonedCreature(43047))
            {
                if (player->GetQuestStatus(QUEST_TAKE_HIM_TO_THE_EARTHCALLER) == QUEST_STATUS_INCOMPLETE)
                {
                    player->CompleteQuest(QUEST_TAKE_HIM_TO_THE_EARTHCALLER);

                    if (flint->IsAIEnabled())
                        flint->AI()->DoAction(ACTION_TRIGGER_SCRIPTED_EVENT);
                }
            }

            return true;
        }
};

class npc_deepholm_emerald_colossus : public CreatureScript
{
    public:
        npc_deepholm_emerald_colossus() : CreatureScript("npc_deepholm_emerald_colossus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CRYSTALLINE_KICK  = 1,

                ACTION_SUNDERING        = 1,
                ACTION_RETURN_TO_FIGHT  = 2,
            };

            EventMap events;
            bool sundered;

            void Reset()
            {
                events.Reset();
                sundered = false;
                me->UpdateEntry(me->GetOriginalEntry());
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TRIGGER_SCRIPTED_EVENT:
                        {
                            if (!sundered)
                            {
                                sundered = true;
                                me->CastSpell(me, 78320, false);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUNDERING), me->m_Events.CalculateTime(1000));
                            }
                        }
                        break;
                    case ACTION_SUNDERING:
                        {
                            me->SetEntry(44229);
                            me->UpdateAllStats();
                            me->DealDamage(me, me->CountPctFromMaxHealth(10));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN_TO_FIGHT), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_RETURN_TO_FIGHT:
                        me->RemoveAura(78320);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CRYSTALLINE_KICK, urand(3500, 5000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetEntry() != 44229 || damage >= me->GetHealth())
                    return;

                float healthPctDamaged = float(me->GetHealth() - damage) / float(me->GetMaxHealth());

                if (healthPctDamaged > 0.3f)
                    me->SetObjectScale(healthPctDamaged);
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

                if (me->HasUnitState(UNIT_STATE_CASTING) || me->GetReactState() == REACT_PASSIVE)
                    return;

                if (events.ExecuteEvent() == EVENT_CRYSTALLINE_KICK)
                {
                    me->CastSpell(me->GetVictim(), 86610, false);
                    events.ScheduleEvent(EVENT_CRYSTALLINE_KICK, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_the_axe_of_earthly_sundering : public SpellScriptLoader
{
    public:
        spell_deepholm_the_axe_of_earthly_sundering() : SpellScriptLoader("spell_deepholm_the_axe_of_earthly_sundering") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->SetInCombatWith(target);
                    target->SetInCombatWith(caster);
                    target->AddThreat(caster, std::numeric_limits<float>::max());

                    target->CastSpell(caster, 82845, false);
                    target->CastSpell(caster, 82849, false);

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_TRIGGER_SCRIPTED_EVENT);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_slate_quicksand : public CreatureScript
{
    public:
        npc_deepholm_slate_quicksand() : CreatureScript("npc_deepholm_slate_quicksand") { }

    private:
        enum
        {
            SAY_LET_ME_KNOW = 1,
        };

        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_TAKE_HIM_TO_THE_EARTHCALLER)
                if (creature->IsAIEnabled())
                    creature->AI()->Talk(SAY_LET_ME_KNOW, player->GetGUID(), true);

            return false;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            if (action == GOSSIP_ACTION_INFO_DEF + 1)
                player->CastSpell(player, 82852, false);

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            enum
            {
                MENU_ID_RITUAL      = 12227,
                ACTION_START_EVENT  = 1,
            };

            if (player->GetQuestStatus(QUEST_ONE_WITH_THE_GROUND) == QUEST_STATUS_INCOMPLETE)
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_RITUAL, ACTION_START_EVENT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

class npc_deepholm_one_with_the_ground_ritual : public CreatureScript
{
    public:
        npc_deepholm_one_with_the_ground_ritual() : CreatureScript("npc_deepholm_one_with_the_ground_ritual") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                ACTION_START_MOVE   = 1,
                ACTION_FINISH_MOVE  = 2,
            };

            void IsSummonedBy(Unit* summoner)
            {
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVE), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_MOVE:
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 25.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_MOVE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_FINISH_MOVE:
                        {
                            if (Player* summoner = me->ToTempSummon()->GetSummonerPlayer())
                                summoner->KilledMonsterCredit(44290);

                            me->RemoveAllAuras();
                            me->DespawnOrUnsummon(2000);
                        }
                        break;
                }
            }
        };
};

class npc_deepholm_avalanchion : public CreatureScript
{
    public:
        npc_deepholm_avalanchion() : CreatureScript("npc_deepholm_avalanchion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BOULDER       = 1,
                EVENT_EARTH_SPIKE   = 2,
                EVENT_EARTH_SHOCK   = 3,
                EVENT_SHOCKWAVE     = 4,

                SAY_AGGRO           = 1,
                SAY_DIED            = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_EARTH_SHOCK, 1000);
                events.ScheduleEvent(EVENT_BOULDER, urand(2500, 5000));
                events.ScheduleEvent(EVENT_EARTH_SPIKE, urand(4000, 8000));
                events.ScheduleEvent(EVENT_SHOCKWAVE, urand(6000, 12000));
            }

            void JustDied(Unit* /*killer*/)
            {
                Talk(SAY_DIED);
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
                        case EVENT_BOULDER:
                            me->CastSpell(me->GetVictim(), 81147, false);
                            events.ScheduleEvent(EVENT_BOULDER, urand(3500, 7000));
                            break;
                        case EVENT_EARTH_SPIKE:
                            me->CastSpell(me->GetVictim(), 80117, false);
                            events.ScheduleEvent(EVENT_EARTH_SPIKE, urand(5000, 10000));
                            break;
                        case EVENT_EARTH_SHOCK:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (victim->HasUnitState(UNIT_STATE_CASTING))
                                    {
                                        me->CastSpell(victim, 13728, false);
                                        events.ScheduleEvent(EVENT_EARTH_SHOCK, urand(5000, 10000));
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_EARTH_SHOCK, 1000);
                            }
                            break;
                        case EVENT_SHOCKWAVE:
                            me->CastSpell(me->GetVictim(), 79872, false);
                            events.ScheduleEvent(EVENT_SHOCKWAVE, urand(8000, 16000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_jade_rager : public CreatureScript
{
    public:
        npc_deepholm_jade_rager() : CreatureScript("npc_deepholm_jade_rager") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_defender_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_defender_ai(creature)
            { }

            enum
            {
                EVENT_RUMBLING_RUSH = 1,
                EVENT_SHOCKWAVE     = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_RUMBLING_RUSH, urand(3500, 7000));
                events.ScheduleEvent(EVENT_SHOCKWAVE, urand(5000, 10000));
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
                        case EVENT_RUMBLING_RUSH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 30.f, true))
                                {
                                    me->getThreatManager().resetAllAggro();
                                    me->getThreatManager().addThreat(target, std::numeric_limits<float>::max());
                                    AttackStart(target);
                                    me->CastSpell(target, 86606, false);
                                }

                                events.ScheduleEvent(EVENT_RUMBLING_RUSH, urand(5000, 10000));
                            }
                            break;
                        case EVENT_SHOCKWAVE:
                            me->CastSpell(me->GetVictim(), 79872, false);
                            events.ScheduleEvent(EVENT_SHOCKWAVE, urand(8000, 16000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_twilight_centurion : public CreatureScript
{
    public:
        npc_deepholm_twilight_centurion() : CreatureScript("npc_deepholm_twilight_centurion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_attacker_ai(creature)
            { }

            enum
            {
                EVENT_DEMORALIZING_SHOUT    = 1,
                EVENT_SHIELD_BASH           = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_DEMORALIZING_SHOUT, urand(3500, 7000));
                events.ScheduleEvent(EVENT_SHIELD_BASH, urand(3500, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEMORALIZING_SHOUT:
                            me->CastSpell((Unit*)NULL, 13730, false);
                            events.ScheduleEvent(EVENT_DEMORALIZING_SHOUT, urand(15000, 20000));
                            break;
                        case EVENT_SHIELD_BASH:
                            me->CastSpell(me->GetVictim(), 82800, false);
                            events.ScheduleEvent(EVENT_SHIELD_BASH, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_twilight_binder : public CreatureScript
{
    public:
        npc_deepholm_twilight_binder() : CreatureScript("npc_deepholm_twilight_binder") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_attacker_ai(creature)
            { }

            enum
            {
                EVENT_ARCANE_EXPLOSION  = 1,
                EVENT_TWILIGHT_BOLT     = 2,
                EVENT_ARCANE_BLAST      = 3,
                EVENT_SLOW              = 4,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_TWILIGHT_BOLT, 0);
                events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(3500, 7000));
                events.ScheduleEvent(EVENT_SLOW, urand(5000, 10000));
                events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(7000, 14000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TWILIGHT_BOLT:
                            me->CastSpell(me->GetVictim(), 78129, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_BOLT, 2500);
                            break;
                        case EVENT_ARCANE_EXPLOSION:
                            me->CastSpell((Unit*)NULL, 22938, false);
                            events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(10000, 20000));
                            break;
                        case EVENT_ARCANE_BLAST:
                            me->CastSpell(me->GetVictim(), 79868, false);
                            events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(5000, 10000));
                            break;
                        case EVENT_SLOW:
                            me->CastSpell(me->GetVictim(), 79880, false);
                            events.ScheduleEvent(EVENT_SLOW, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_stone_trogg_ambusher : public CreatureScript
{
    public:
        npc_deepholm_stone_trogg_ambusher() : CreatureScript("npc_deepholm_stone_trogg_ambusher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_attacker_ai(creature)
            { }

            enum
            {
                EVENT_HEROIC_STRIKE         = 1,
                EVENT_DEMORALIZING_SHOUT    = 2,
                EVENT_HAMSTRING             = 3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_HAMSTRING, urand(3500, 7000));
                events.ScheduleEvent(EVENT_DEMORALIZING_SHOUT, urand(5000, 20000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HEROIC_STRIKE:
                            me->CastSpell(me->GetVictim(), 57846, false);
                            events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(2500, 5000));
                            break;
                        case EVENT_DEMORALIZING_SHOUT:
                            me->CastSpell((Unit*)NULL, 13730, false);
                            events.ScheduleEvent(EVENT_DEMORALIZING_SHOUT, urand(10000, 20000));
                            break;
                        case EVENT_HAMSTRING:
                            {
                                if (Unit* victim = me->GetVictim())
                                    if (victim->GetTypeId() == TYPEID_PLAYER)
                                        me->CastSpell(me->GetVictim(), 9080, false);

                                events.ScheduleEvent(EVENT_HAMSTRING, urand(3500, 7000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_stonehearth_defender : public CreatureScript
{
    public:
        npc_deepholm_stonehearth_defender() : CreatureScript("npc_deepholm_stonehearth_defender") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_defender_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_defender_ai(creature)
                , deepholm_eternal_fighter_ai(creature)
            { }

            enum
            {
                EVENT_SUNDER_ARMOR  = 1,
                EVENT_THUNDERCLAP   = 2,
                EVENT_SHOCKWAVE     = 3,
                EVENT_THROW         = 4,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_THROW, 0);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(3500, 7000));
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(5000, 20000));
                events.ScheduleEvent(EVENT_SHOCKWAVE, urand(5000, 20000));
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
                        case EVENT_SUNDER_ARMOR:
                            {
                                if (Unit* victim = me->GetVictim())
                                    if (me->GetExactDistSq(victim) < 64.f)
                                        me->CastSpell(victim, 11971, false);

                                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(3500, 7000));
                            }
                            break;
                        case EVENT_THUNDERCLAP:
                            {
                                if (Unit* victim = me->GetVictim())
                                    if (me->GetExactDistSq(victim) < 64.f)
                                        me->CastSpell((Unit*)NULL, 8078, false);

                                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(15000, 20000));
                            }
                            break;
                        case EVENT_SHOCKWAVE:
                            {
                                if (Unit* victim = me->GetVictim())
                                    if (me->GetExactDistSq(victim) < 64.f)
                                        me->CastSpell(victim, 79872, false);

                                events.ScheduleEvent(EVENT_SHOCKWAVE, urand(8000, 16000));
                            }
                            break;
                        case EVENT_THROW:
                            {
                                if (Unit* victim = me->GetVictim())
                                    if (me->GetExactDistSq(victim) >= 64.f)
                                        me->CastSpell(victim, 87832, false);

                                events.ScheduleEvent(EVENT_THROW, 1500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_stonefathers_banner : public CreatureScript
{
    public:
        npc_deepholm_stonefathers_banner() : CreatureScript("npc_deepholm_stonefathers_banner") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                float x, y, z;
                me->GetPosition(x, y, z);
                me->GetMotionMaster()->MoveSplinePoint(x, y, z - 50.f, 50.f, false, true);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 80669, me->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            }
        };
};

class spell_deepholm_stonefathers_boon : public SpellScriptLoader
{
    public:
        spell_deepholm_stonefathers_boon() : SpellScriptLoader("spell_deepholm_stonefathers_boon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SAY_BOON    = 1,
                SPELL_BOON  = 80668,
            };

            class EventBoon : public BasicEvent
            {
                public:
                    EventBoon(Creature* creature, ObjectGuid playerGUID)
                        : m_creature(creature)
                        , m_playerGUID(playerGUID)
                    { }

                private:
                    bool Execute(uint64 /*time*/, uint32 /*diff*/)
                    {
                        if (Player* player = ObjectAccessor::GetPlayer(*m_creature, m_playerGUID))
                        {
                            if (m_creature->IsAIEnabled())
                                m_creature->AI()->Talk(SAY_BOON, m_playerGUID, true);

                            player->KilledMonsterCredit(m_creature->GetEntry());
                            m_creature->CastSpell(m_creature, SPELL_BOON, false);
                        }
                        return true;
                    }

                private:
                    Creature* m_creature;
                    ObjectGuid m_playerGUID;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (caster && target)
                    target->m_Events.AddEvent(new EventBoon(target, caster->GetGUID()), target->m_Events.CalculateTime(1500));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_deepholm_stonefathers_banner : public SpellScriptLoader
{
    public:
        spell_deepholm_stonefathers_banner() : SpellScriptLoader("spell_deepholm_stonefathers_banner") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.f, 0.f, 50.f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_stone_trogg_digger : public CreatureScript
{
    public:
        npc_deepholm_stone_trogg_digger() : CreatureScript("npc_deepholm_stone_trogg_digger") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_attacker_ai(creature)
            { }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    TYPE_GEOMANCER_SEALING_ID   = 100,
    TYPE_GEOMANCER_ID           = 101,

    GEOMANCER_ID_DEFAULT        = 0,
    GEOMANCER_ID_SEALER         = 1,

    ID_GEOMANCER_AT_ARMORY      = 0,
    ID_GEOMANCER_AT_INN         = 1,
    ID_GEOMANCER_AT_BARRACKS    = 2,
    ID_GEOMANCER_AT_SHRINE      = 3,
};

struct deepholm_earthen_geomancer_ai : public deepholm_eternal_fighter_ai, public deepholm_defender_ai
{
    deepholm_earthen_geomancer_ai(Creature* creature)
        : ScriptedAI(creature)
        , deepholm_eternal_fighter_ai(creature)
        , deepholm_defender_ai(creature)
    { }

    enum
    {
        EVENT_FLAME_SHOCK       = 1,
        EVENT_LAVA_BURST        = 2,
        EVENT_LIGHTNING_BOLT    = 3,
        EVENT_STONESKIN_TOTEM   = 4,
        EVENT_SEARING_TOTEM     = 5,
    };

    EventMap events;

    void InitializeAI()
    {
        SetCombatMovement(false);
        Reset();
    }

    void Reset()
    {
        events.Reset();
        me->CastSpell(me, 79892, false);
    }

    uint32 GetData(uint32 type) const
    {
        if (type == TYPE_GEOMANCER_ID)
            return GEOMANCER_ID_DEFAULT;

        return deepholm_defender_ai::GetData(type);
    }

    void EnterCombat(Unit* /*who*/)
    {
        _EnterCombat();
        events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
        events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(2500, 5000));
        events.ScheduleEvent(EVENT_SEARING_TOTEM, urand(3500, 7000));
        events.ScheduleEvent(EVENT_LAVA_BURST, urand(7000, 14000));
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
                case EVENT_LIGHTNING_BOLT:
                    me->CastSpell(me->GetVictim(), 79884, false);
                    events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3000);
                    break;
                case EVENT_FLAME_SHOCK:
                    me->CastSpell(me->GetVictim(), 79890, false);
                    events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(5000, 10000));
                    break;
                case EVENT_LAVA_BURST:
                    me->CastSpell(me, 79886, false);
                    events.ScheduleEvent(EVENT_LAVA_BURST, urand(7000, 14000));
                    break;
                case EVENT_SEARING_TOTEM:
                    me->CastSpell((Unit*)NULL, 81203, false);
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

class npc_deepholm_earthen_geomancer : public CreatureScript
{
    public:
        npc_deepholm_earthen_geomancer() : CreatureScript("npc_deepholm_earthen_geomancer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new deepholm_earthen_geomancer_ai(creature);
        }
};

class npc_deepholm_earthen_geomancer_sealing : public CreatureScript
{
    public:
        npc_deepholm_earthen_geomancer_sealing(const char* scriptName, uint32 killCreditId)
            : CreatureScript(scriptName)
            , m_killCreditId(killCreditId)
        { }

    private:
        uint8 m_killCreditId;

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature, m_killCreditId);
        }

        struct creature_script_impl : public deepholm_earthen_geomancer_ai
        {
            creature_script_impl(Creature* creature, uint32 killCreditId)
                : ScriptedAI(creature)
                , deepholm_earthen_geomancer_ai(creature)
                , m_killCreditId(killCreditId)
            { }

            uint32 m_killCreditId;

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_GEOMANCER_SEALING_ID:
                        return m_killCreditId;
                    case TYPE_GEOMANCER_ID:
                        return GEOMANCER_ID_SEALER;
                }

                return deepholm_defender_ai::GetData(type);
            }
        };
};

class go_deepholm_sealing_the_way_rockslide : public GameObjectScript
{
    public:
        go_deepholm_sealing_the_way_rockslide() : GameObjectScript("go_deepholm_sealing_the_way_rockslide") { }

    private:
        GameObjectAI* GetAI(GameObject* go) const
        {
            return new gameobject_script_impl(go);
        }

        struct gameobject_script_impl : public GameObjectAI
        {
            gameobject_script_impl(GameObject* go)
                : GameObjectAI(go)
                , activateTimer(1000)
            { }

            uint32 activateTimer;

            void UpdateAI(uint32 diff)
            {
                if (activateTimer)
                {
                    if (activateTimer > diff)
                        activateTimer -= diff;
                    else
                    {
                        activateTimer = 0;
                        go->SetGoState(GO_STATE_READY);
                    }
                }
            }
        };
};

class spell_deepholm_rockslide_reagent : public SpellScriptLoader
{
    public:
        spell_deepholm_rockslide_reagent() : SpellScriptLoader("spell_deepholm_rockslide_reagent") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            SpellCastResult CheckCast()
            {
                if (Unit* target = GetExplTargetUnit())
                    if (target->IsAIEnabled() && target->GetAI()->GetData(TYPE_GEOMANCER_ID) == GEOMANCER_ID_SEALER)
                        return SPELL_CAST_OK;

                return SPELL_FAILED_BAD_TARGETS;
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();
                Player* player = caster ? caster->ToPlayer() : NULL;

                if (player && target && target->IsAIEnabled())
                {
                    uint32 sealingId = target->AI()->GetData(TYPE_GEOMANCER_SEALING_ID);

                    if (sealingId > 3)
                        return;

                    QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_SEALING_THE_WAY);

                    if (itr == player->getQuestStatusMap().end())
                        return;

                    QuestStatusData& questStatus = itr->second;

                    if (!questStatus.CreatureOrGOCount[sealingId])
                    {
                        static const uint32 SealingKillCredits[4] =
                        {
                            43164,
                            43165,
                            43166,
                            43167,
                        };

                        target->CastSpell((Unit*)NULL, 69493, true);
                        player->KilledMonsterCredit(SealingKillCredits[sealingId]);

                        static const GOPosition RockslideSP[4] =
                        {
                            { 403.686f, 1650.66f, 350.858f, -1.984848f, 0.f, 0.f, -0.8373537f, 0.5466615f },
                            { 410.243f, 1728.32f, 352.633f, 2.3012370f, 0.f, 0.f, 0.91301630f, 0.4079230f },
                            { 454.102f, 1745.76f, 353.297f, 1.4809680f, 0.f, 0.f, 0.67464540f, 0.7381420f },
                            { 502.102f, 1649.45f, 352.870f, -1.330746f, 0.f, 0.f, -0.6173525f, 0.7866867f },
                        };

                        if (GameObject* rockslide = player->SummonGameObject(204343, RockslideSP[sealingId], 0, GO_STATE_ACTIVE))
                            rockslide->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, player->GetGUID());
                    }
                }
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_stone_trogg_berserker : public CreatureScript
{
    public:
        npc_deepholm_stone_trogg_berserker() : CreatureScript("npc_deepholm_stone_trogg_berserker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_attacker_ai(creature)
            { }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_stone_trogg_geomancer : public CreatureScript
{
    public:
        npc_deepholm_stone_trogg_geomancer() : CreatureScript("npc_deepholm_stone_trogg_geomancer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_attacker_ai(creature)
            { }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_needlerock_rider : public CreatureScript
{
    public:
        npc_deepholm_needlerock_rider() : CreatureScript("npc_deepholm_needlerock_rider") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_attacker_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_attacker_ai(creature)
            { }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!deepholm_attacker_ai::Update(diff))
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_earthen_champion : public CreatureScript
{
    public:
        npc_deepholm_earthen_champion() : CreatureScript("npc_deepholm_earthen_champion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_defender_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_defender_ai(creature)
            { }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_injured_earthen : public CreatureScript
{
    public:
        npc_deepholm_injured_earthen() : CreatureScript("npc_deepholm_injured_earthen") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SAY_HEALED  = 1,
            };

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (spell->Id == 80987)
                {
                    if (Player* player = caster->ToPlayer())
                    {
                        Talk(SAY_HEALED, player->GetGUID(), true);
                        player->KilledMonsterCredit(me->GetEntry());
                        me->RemoveAllAuras();
                        me->DespawnOrUnsummon(10000);
                    }
                }
            }
        };
};

class npc_deepholm_war_construct : public CreatureScript
{
    public:
        npc_deepholm_war_construct() : CreatureScript("npc_deepholm_war_construct") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public deepholm_eternal_fighter_ai, public deepholm_defender_ai
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , deepholm_eternal_fighter_ai(creature)
                , deepholm_defender_ai(creature)
            { }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_peak_grindstone : public CreatureScript
{
    public:
        npc_deepholm_peak_grindstone() : CreatureScript("npc_deepholm_peak_grindstone") { }

    private:
        enum
        {
            SAY_LET_ME_KNOW = 1,
        };

        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_CLOSE_ESCORT)
                if (creature->IsAIEnabled())
                    creature->AI()->Talk(SAY_LET_ME_KNOW, player->GetGUID(), true);

            return false;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            if (action == GOSSIP_ACTION_INFO_DEF + 1)
                player->CastSpell(player, 81622, false);

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            enum
            {
                MENU_ID_CATAPULT    = 11916,
                ACTION_START_EVENT  = 1,
            };

            if (player->GetQuestStatus(QUEST_CLOSE_ESCORT) == QUEST_STATUS_INCOMPLETE)
            {
                Creature* catapult = player->SelectSummonedCreature(43509);

                if (!catapult || !catapult->IsAlive())
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_CATAPULT, ACTION_START_EVENT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            }

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

const float CatapultWP[72][3] =
{
    { 706.9230f, 1984.854f, 328.902f },
    { 710.9250f, 1984.222f, 328.374f },
    { 714.7980f, 1983.766f, 328.116f },
    { 718.4640f, 1983.742f, 328.259f },
    { 724.2720f, 1984.286f, 328.872f },
    { 728.8150f, 1985.345f, 328.206f },
    { 733.3940f, 1986.223f, 327.360f },
    { 737.1500f, 1986.700f, 327.113f },
    { 744.7050f, 1987.070f, 326.603f },
    { 750.3280f, 1988.601f, 326.701f },
    { 754.4990f, 1990.037f, 327.160f },
    { 758.0730f, 1992.795f, 327.211f },
    { 761.3600f, 1996.592f, 326.496f },
    { 763.7170f, 2000.272f, 326.095f },
    { 766.5910f, 2003.619f, 326.136f },
    { 768.7150f, 2005.580f, 326.416f },
    { 771.0590f, 2007.045f, 326.558f },
    { 775.6380f, 2008.737f, 326.102f },
    { 781.2760f, 2009.639f, 325.011f },
    { 786.8020f, 2010.047f, 324.491f },
    { 791.6390f, 2010.165f, 324.609f },
    { 798.2410f, 2011.517f, 324.721f },
    { 802.7610f, 2013.086f, 324.987f },
    { 807.0100f, 2015.010f, 325.200f },
    { 810.8470f, 2016.967f, 325.322f },
    { 814.6080f, 2018.736f, 325.383f },
    { 819.3110f, 2020.524f, 325.533f },
    { 822.0030f, 2021.142f, 325.620f },
    { 825.9290f, 2021.251f, 325.715f },
    { 830.0420f, 2020.859f, 325.658f },
    { 834.1480f, 2020.128f, 325.496f },
    { 841.1000f, 2020.778f, 325.215f },
    { 845.3350f, 2021.395f, 325.082f },
    { 850.9780f, 2023.142f, 325.036f },
    { 855.1600f, 2025.232f, 325.044f },
    { 859.3490f, 2028.660f, 324.807f },
    { 862.6530f, 2031.950f, 324.418f },
    { 865.1780f, 2034.598f, 324.217f },
    { 868.0660f, 2037.002f, 323.978f },
    { 870.8330f, 2038.185f, 323.792f },
    { 874.5150f, 2038.788f, 323.773f },
    { 878.0750f, 2038.758f, 323.686f },
    { 883.0230f, 2037.886f, 322.847f },
    { 886.6560f, 2036.870f, 322.020f },
    { 891.4610f, 2035.366f, 321.297f },
    { 896.5050f, 2033.717f, 320.850f },
    { 901.9250f, 2032.652f, 320.890f },
    { 906.9340f, 2032.334f, 320.969f },
    { 911.2130f, 2032.327f, 320.764f },
    { 915.8770f, 2032.286f, 320.299f },
    { 922.6830f, 2031.094f, 319.113f },
    { 927.1980f, 2029.512f, 318.419f },
    { 933.9090f, 2026.643f, 317.742f },
    { 939.4430f, 2024.470f, 317.566f },
    { 944.0750f, 2023.246f, 316.876f },
    { 948.3200f, 2021.690f, 316.577f },
    { 954.1340f, 2018.945f, 316.303f },
    { 960.4070f, 2015.434f, 316.074f },
    { 966.3520f, 2012.094f, 315.415f },
    { 972.2080f, 2009.167f, 314.800f },
    { 978.2150f, 2006.238f, 314.123f },
    { 983.9960f, 2002.893f, 313.315f },
    { 989.1870f, 1999.576f, 312.688f },
    { 994.4450f, 1996.111f, 311.963f },
    { 998.9230f, 1993.058f, 311.038f },
    { 1002.919f, 1989.582f, 310.057f },
    { 1006.629f, 1985.467f, 309.246f },
    { 1010.188f, 1980.728f, 308.770f },
    { 1012.934f, 1976.061f, 308.498f },
    { 1015.162f, 1971.270f, 307.896f },
    { 1017.332f, 1965.894f, 307.466f },
    { 1019.478f, 1960.240f, 306.966f },
};

class npc_deepholm_earthen_catapult_close_escort : public CreatureScript
{
    public:
        npc_deepholm_earthen_catapult_close_escort() : CreatureScript("npc_deepholm_earthen_catapult_close_escort") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , driverGUID()
                , eventState(EVENT_STATE_NOT_STARTED)
                , splineCurrentWaypointId(0)
                , currentWaypointId(0)
            { }

            enum
            {
                EVENT_THUNDER_STONE             = 1,
                EVENT_DRIVER_SAY_ATTACK         = 2,

                ACTION_START_MOVING             = 1,

                DRIVER_SAY_READY                = 1,
                DRIVER_SAY_LETS_GO              = 2,
                DRIVER_SAY_TROGGS_ATTACK        = 3,
                DRIVER_SAY_FAILED               = 4,

                INFORM_STONE_TROGGS_ATTACK_1    = 1,
                INFORM_STONE_TROGGS_ATTACK_2    = 2,
                INFORM_STONE_TROGGS_DEAD        = 3,

                EVENT_STATE_NOT_STARTED         = 0x00,
                EVENT_STATE_IN_PROGRESS         = 0x01,
                EVENT_STATE_WAITING_FOR_PLAYER  = 0x02,
                EVENT_STATE_EVENT_PAUSED        = 0x04,
                EVENT_STATE_FAILED              = 0x08,
                EVENT_STATE_COMBAT              = 0x10,
            };

            EventMap events;
            SummonList summons;
            ObjectGuid driverGUID;
            uint8 eventState;
            uint8 splineCurrentWaypointId;
            uint8 currentWaypointId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode()
            {
                me->DeleteThreatList();
                me->CombatStop();
                ClearEventState(EVENT_STATE_COMBAT);
                MovePathFromcurrentWaypointId();
            }

            void AddEventState(uint32 state)
            {
                eventState |= state;
            }

            bool HasEventState(const uint32 state) const
            {
                return (eventState & state);
            }

            void ClearEventState(uint32 state)
            {
                eventState &= ~state;
            }

            void MovePathFromcurrentWaypointId()
            {
                if (HasEventState(EVENT_STATE_EVENT_PAUSED | EVENT_STATE_COMBAT))
                    return;

                if (currentWaypointId >= 72)
                    return;

                if (currentWaypointId < 71 && me->GetExactDistSq(CatapultWP[currentWaypointId][0], CatapultWP[currentWaypointId][1], CatapultWP[currentWaypointId][2]) < 10.f)
                    ++currentWaypointId;

                Movement::MoveSplineInit init(me);
                G3D::Vector3 vertice(0.f, 0.f, 0.f);
                init.Path().push_back(vertice);

                for (int i = currentWaypointId; i < 72; ++i)
                {
                    vertice.x = CatapultWP[i][0];
                    vertice.y = CatapultWP[i][1];
                    vertice.z = CatapultWP[i][2];
                    init.Path().push_back(vertice);
                }

                init.SetWalk(true);
                init.SetSmooth();
                init.SetUncompressed();
                init.Launch();

                splineCurrentWaypointId = 0;
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (Player* player = summoner->ToPlayer())
                {
                    player->DespawnAllSummonsWithEntry(me->GetEntry());

                    if (player->AddSummonedCreature(me))
                    {
                        if (Creature* driver = summoner->SummonCreature(43635, *me))
                        {
                            driverGUID = driver->GetGUID();
                            driver->EnterVehicle(me);

                            if (driver->IsAIEnabled())
                                driver->AI()->Talk(DRIVER_SAY_READY, summoner->GetGUID(), true);
                        }

                        me->SetOwnerGUID(summoner->GetGUID());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVING), me->m_Events.CalculateTime(2500));
                        return;
                    }
                }

                me->DespawnOrUnsummon();
            }

            void OnDespawn()
            {
                if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
                    player->DeleteSummonedWithGuid(me->GetEntry(), me->GetGUID());

                if (Creature* driver = ObjectAccessor::GetCreature(*me, driverGUID))
                    driver->DespawnOrUnsummon();

                summons.DespawnAll();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_MOVING)
                {
                    MovePathFromcurrentWaypointId();
                    AddEventState(EVENT_STATE_IN_PROGRESS);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 43652 || summoned->GetEntry() == 43847)
                {
                    AttackStart(summoned);
                    summoned->Attack(me, false);
                    summons.Summon(summoned);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    if (!HasEventState(EVENT_STATE_FAILED))
                    {
                        if (Player* summoner = me->ToTempSummon()->GetSummonerPlayer())
                        {
                            SendEncounterFrame(summoner, ENCOUNTER_FRAME_DISENGAGE);
                            summoner->FailQuest(QUEST_CLOSE_ESCORT);
                        }

                        if (Creature* driver = ObjectAccessor::GetCreature(*me, driverGUID))
                        {
                            driver->ExitVehicle();
                            driver->CastSpell(driver, 81238, false);

                            if (driver->IsAIEnabled())
                                driver->AI()->Talk(DRIVER_SAY_FAILED, me->ToTempSummon()->GetSummonerGUID(), true);
                        }

                        AddEventState(EVENT_STATE_FAILED);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->CastSpell(me, 81344, false);
                        me->SetDisplayId(11686);
                        me->DespawnOrUnsummon(10000);
                    }
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                summons.Despawn(summoned);

                if (summons.empty())
                {
                    if (Creature* driver = ObjectAccessor::GetCreature(*me, driverGUID))
                        if (driver->IsAIEnabled())
                            driver->AI()->Talk(DRIVER_SAY_LETS_GO, me->ToTempSummon()->GetSummonerGUID(), true);

                    ClearEventState(EVENT_STATE_EVENT_PAUSED);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (me->isMoving())
                    me->StopMoving();

                AddEventState(EVENT_STATE_COMBAT);
                events.ScheduleEvent(EVENT_THUNDER_STONE, 0);
                events.ScheduleEvent(EVENT_DRIVER_SAY_ATTACK, 3000);
            }

            void UpdateAI(uint32 diff)
            {
                if (HasEventState(EVENT_STATE_IN_PROGRESS) && !HasEventState(EVENT_STATE_EVENT_PAUSED | EVENT_STATE_COMBAT))
                {
                    Unit* summoner = me->ToTempSummon()->GetSummoner();

                    if (!HasEventState(EVENT_STATE_WAITING_FOR_PLAYER))
                    {
                        if (me->IsSplineEnabled() && splineCurrentWaypointId != me->movespline->currentPathIdx())
                        {
                            splineCurrentWaypointId = me->movespline->currentPathIdx();
                            ++currentWaypointId;

                            switch (currentWaypointId)
                            {
                                case 25:
                                    {
                                        static const Position AmbushSP[3] =
                                        {
                                            { 830.115f, 1993.98f, 324.298f, 3.643f },
                                            { 848.578f, 2027.76f, 325.269f, 3.643f },
                                            { 849.530f, 2022.64f, 325.035f, 3.643f },
                                        };

                                        for (uint8 i = 0; i < 2; ++i)
                                            me->CastSpell(AmbushSP[i], 66854, false);

                                        me->CastSpell(AmbushSP[2], 82027, false);
                                        me->StopMoving();
                                        AddEventState(EVENT_STATE_EVENT_PAUSED);
                                        Talk(INFORM_STONE_TROGGS_ATTACK_1, me->ToTempSummon()->GetSummonerGUID(), true);
                                    }
                                    break;
                                case 50:
                                    {
                                        static const Position AmbushSP[3] =
                                        {
                                            { 960.2639f, 2011.712f, 316.4389f, 2.721f },
                                            { 957.4496f, 2009.911f, 316.9926f, 2.721f },
                                            { 962.6354f, 2014.819f, 315.8606f, 2.721f },
                                        };

                                        for (uint8 i = 0; i < 3; ++i)
                                            me->CastSpell(AmbushSP[i], 66854, false);

                                        me->StopMoving();
                                        AddEventState(EVENT_STATE_EVENT_PAUSED);
                                        Talk(INFORM_STONE_TROGGS_ATTACK_2, me->ToTempSummon()->GetSummonerGUID(), true);
                                    }
                                    break;
                                case 55:
                                    Talk(INFORM_STONE_TROGGS_DEAD, me->ToTempSummon()->GetSummonerGUID(), true);
                                    break;
                                case 71:
                                    {
                                        if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
                                        {
                                            player->KilledMonsterCredit(43649);
                                            SendEncounterFrame(player, ENCOUNTER_FRAME_DISENGAGE);
                                        }

                                        me->SetOwnerGUID(ObjectGuid::Empty);
                                        me->DespawnOrUnsummon(30000);
                                    }
                                    break;
                            }
                        }

                        if (summoner && me->GetExactDistSq(summoner) >= 625.f)
                        {
                            AddEventState(EVENT_STATE_WAITING_FOR_PLAYER);
                            me->StopMoving();
                        }
                    }
                    else
                    {
                        if (summoner && me->GetExactDistSq(summoner) < 625.f)
                        {
                            ClearEventState(EVENT_STATE_WAITING_FOR_PLAYER);
                            MovePathFromcurrentWaypointId();
                        }
                    }
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_THUNDER_STONE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 60.f, false))
                                    if (me->GetDistance(target) > 10.f)
                                        me->CastSpell(target, 81770, false);

                                events.ScheduleEvent(EVENT_THUNDER_STONE, 2000);
                            }
                            break;
                        case EVENT_DRIVER_SAY_ATTACK:
                            {
                                if (Creature* driver = ObjectAccessor::GetCreature(*me, driverGUID))
                                    if (driver->IsAIEnabled())
                                        driver->AI()->Talk(DRIVER_SAY_TROGGS_ATTACK, me->ToTempSummon()->GetSummonerGUID(), true);
                            }
                            break;
                    }
                }
            }
        };
};

class spell_deepholm_earthen_catapult_fx_master : public SpellScriptLoader
{
    public:
        spell_deepholm_earthen_catapult_fx_master() : SpellScriptLoader("spell_deepholm_earthen_catapult_fx_master") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    static const uint32 BoomSpell[6]=
                    {
                        84023,
                        84024,
                        84025,
                        84026,
                        84027,
                        84028,
                    };

                    for (uint8 i = 0; i < 6; ++i)
                        caster->CastSpell((Unit*)NULL, BoomSpell[i], false);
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


class at_deepholm_needlerock_slag : public AreaTriggerScript
{
    public:
        at_deepholm_needlerock_slag() : AreaTriggerScript("at_deepholm_needlerock_slag") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (player->GetQuestStatus(QUEST_CLOSE_ESCORT) == QUEST_STATUS_COMPLETE)
                if (ObjectGuid guid = Deepholm::sDeepholmScriptMgr->GetCreatureGUID(43898))
                    if (Creature* flint = ObjectAccessor::GetCreature(*player, guid))
                        if (flint->IsAIEnabled())
                            flint->AI()->SetGUID(player->GetGUID(), TYPE_PLAYER_GUID_ADD);

            return true;
        }
};

class npc_deepholm_pyrium_lodestone : public CreatureScript
{
    public:
        npc_deepholm_pyrium_lodestone() : CreatureScript("npc_deepholm_pyrium_lodestone") { }

    private:
        enum
        {
            SAY_REACTIVATE = 1,
        };

        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() == QUEST_CLOSE_ESCORT)
                if (ObjectGuid guid = Deepholm::sDeepholmScriptMgr->GetCreatureGUID(43898))
                    if (Creature* flint = ObjectAccessor::GetCreature(*player, guid))
                        if (flint->IsAIEnabled())
                            flint->AI()->SetGUID(player->GetGUID(), TYPE_PLAYER_GUID_REMOVE);

            return false;
        }

        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_REACTIVATE_THE_CONSTRUCTS)
                if (creature->IsAIEnabled())
                    creature->AI()->Talk(SAY_REACTIVATE, player->GetGUID(), true);

            return false;
        }
};

class npc_deepholm_flint_oremantle_at_needlerock_slag : public CreatureScript
{
    public:
        npc_deepholm_flint_oremantle_at_needlerock_slag() : CreatureScript("npc_deepholm_flint_oremantle_at_needlerock_slag") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SAY_HERE_YOU_ARE    = 1,
            };

            GuidSet playersGUID;

            void InitializeAI()
            {
                Deepholm::sDeepholmScriptMgr->AddCreature(me);
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                switch (type)
                {
                    case TYPE_PLAYER_GUID_ADD:
                        {
                            if (playersGUID.find(guid) == playersGUID.end())
                            {
                                playersGUID.insert(guid);
                                Talk(SAY_HERE_YOU_ARE, guid, true);
                            }
                        }
                        break;
                    case TYPE_PLAYER_GUID_REMOVE:
                        {
                            auto itr = playersGUID.find(guid);

                            if (itr != playersGUID.end())
                                playersGUID.erase(itr);
                        }
                        break;
                }
            }
        };
};

class npc_deepholm_earthen_catapult : public CreatureScript
{
    public:
        npc_deepholm_earthen_catapult() : CreatureScript("npc_deepholm_earthen_catapult") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            void InitializeAI()
            {
                me->m_SightDistance = 250.f;
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_FULL_SPEED_PITCHING);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
                me->SetControlled(true, UNIT_STATE_ROOT);
                Reset();
            }
        };
};

class npc_deepholm_deactivated_war_construct : public CreatureScript
{
    public:
        npc_deepholm_deactivated_war_construct() : CreatureScript("npc_deepholm_deactivated_war_construct") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SAY_REACTIVATED = 1,
            };

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void OnSpellClick(Unit* clicker, bool& result)
            {
                if (Player* player = clicker->ToPlayer())
                    player->KilledMonsterCredit(me->GetEntry());

                Talk(SAY_REACTIVATED);
                me->RemoveAllAuras();
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->UpdateEntry(43996);

                if (Creature* trogg = me->FindNearestCreature(43995, 30.f))
                    AttackStart(trogg);

                me->DespawnOrUnsummon(30000);
            }
        };
};

class npc_deepholm_slate_quicksand_at_needlerock_chasm : public CreatureScript
{
    public:
        npc_deepholm_slate_quicksand_at_needlerock_chasm() : CreatureScript("npc_deepholm_slate_quicksand_at_needlerock_chasm") { }

    private:
        enum
        {
            SAY_WAR_GUARDIAN = 1,
        };

        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_FUNGAL_MONSTROSITIES)
                if (creature->IsAIEnabled())
                    creature->AI()->Talk(SAY_WAR_GUARDIAN, player->GetGUID(), true);

            return false;
        }
};

class npc_deepholm_war_guardian : public CreatureScript
{
    public:
        npc_deepholm_war_guardian() : CreatureScript("npc_deepholm_war_guardian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset()
            {
            }

            void DoAction(int32 action)
            {
            }

            void JustSummoned(Creature* summoned)
            {
            }

            void EnterCombat(Unit* /*who*/)
            {
            }

            void JustDied(Unit* /*killer*/)
            {
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

Position TorunskarCampPos = { 1251.f, 710.f, -70.f, .0f };


class npc_deepholm_eatrhcaller_torunskar : public CreatureScript
{
    public:
        npc_deepholm_eatrhcaller_torunskar() : CreatureScript("npc_deepholm_eatrhcaller_torunskar") { }

        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_CRUMBLING_DEFENSES)
            {
                player->CastSpell(player, 87867);
                player->CastSpell(player, 87868);
                player->CastSpell(player, 87869);
            }

            return false;
        }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
        
            enum Events
            {
                EVENT_WATER_SHIELD       = 1,
                EVENT_THREE_SECOND_SPELL,
                EVENT_TEN_SECOND_SPELL,
                EVENT_CHECK_START_COMBAT
            };

            enum Spells
            {
                SPELL_WATER_SHIELD      = 79949,
                SPELL_LIGHTNING_BOLT    = 79884,
                SPELL_CHAIN_HEAL        = 72014,
                SPELL_CHAIN_LIGHTING    = 79913,
                SPELL_LAVA_BURST        = 79886,
                SPELL_THUNDERSTORM      = 79797,
                SPELL_BLOODLAST         = 78154
            };

            enum NPCs
            {
                NPC_SERVANT         = 42479,
                NPC_RUMBLER         = 42527,
                NPC_WALKING_RAMBLER = 42780,

                NPC_AIR_ELEMENTAL   = 44383,
                NPC_YULDRIS         = 44371
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_DEFENSIVE);
                SetCombatMovement(false);
                events.ScheduleEvent(EVENT_WATER_SHIELD, 10 * MINUTE * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_CHECK_START_COMBAT, 5 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_THREE_SECOND_SPELL, 3 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_TEN_SECOND_SPELL, 10 * IN_MILLISECONDS);
                events.CancelEvent(EVENT_CHECK_START_COMBAT);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPct(10.f))
                    damage = 0;
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                switch (events.ExecuteEvent())
                {
                case EVENT_WATER_SHIELD:
                    DoCast(me, SPELL_WATER_SHIELD);
                    DoCast(me, SPELL_BLOODLAST);
                    events.ScheduleEvent(EVENT_WATER_SHIELD, 10 * MINUTE * IN_MILLISECONDS);
                    break;
                case EVENT_THREE_SECOND_SPELL:
                {
                     uint32 chance = urand(0, 99);
                     std::list<Creature*> enemys;
                     std::list<Creature*> allys;
                     me->GetCreatureListWithEntryInGrid(enemys, NPC_SERVANT, 15.f);
                     me->GetCreatureListWithEntryInGrid(enemys, NPC_RUMBLER, 15.f);
                     me->GetCreatureListWithEntryInGrid(enemys, NPC_WALKING_RAMBLER, 15.f);
                     me->GetCreatureListWithEntryInGrid(allys, NPC_AIR_ELEMENTAL, 40.f);
                     me->GetCreatureListWithEntryInGrid(allys, NPC_YULDRIS, 40.f);
                     allys.push_back(me);

                     enemys.remove_if([](Creature* c) -> bool { return !c->IsAlive(); });
                     allys.remove_if([](Creature* c) -> bool { return !c->IsAlive(); });

                     if (chance <= 30)
                     {
                         allys.sort(Trinity::HealthPctOrderPred());
                         if (allys.front()->GetHealthPct() < 80.f)
                            DoCast(allys.front(), SPELL_CHAIN_HEAL);
                     }
                     if (chance > 30 && !enemys.empty())
                     {
                         enemys.sort(Trinity::HealthPctOrderPred());
                         DoCast(enemys.front(), RAND(SPELL_CHAIN_LIGHTING, SPELL_LIGHTNING_BOLT, SPELL_LAVA_BURST));
                     }
                     events.ScheduleEvent(EVENT_THREE_SECOND_SPELL, 3 * IN_MILLISECONDS);
                }
                    break;
                case EVENT_TEN_SECOND_SPELL:
                {
                    std::list<Creature*> enemys;
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_SERVANT, 15.f);
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_RUMBLER, 15.f);
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_WALKING_RAMBLER, 15.f);
                    if (enemys.size() > 3)
                        DoCastAOE(SPELL_THUNDERSTORM);
                    events.ScheduleEvent(EVENT_TEN_SECOND_SPELL, 10 * IN_MILLISECONDS);
                }
                    break;
                case EVENT_CHECK_START_COMBAT:
                {
                     std::list<Creature*> enemys;
                     me->GetCreatureListWithEntryInGrid(enemys, NPC_SERVANT, 15.f);
                     me->GetCreatureListWithEntryInGrid(enemys, NPC_RUMBLER, 15.f);
                     me->GetCreatureListWithEntryInGrid(enemys, NPC_WALKING_RAMBLER, 15.f);
                     if (enemys.empty())
                         break;

                     me->Attack(Trinity::Containers::SelectRandomContainerElement(enemys), false);
                }
                    break;
                }

                if (!UpdateVictim())
                    return;
            }
        };
};

class npc_deepholm_air_elemental : public CreatureScript
{
    public:
        npc_deepholm_air_elemental() : CreatureScript("npc_deepholm_air_elemental") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Spells
            {
                SPELL_CHAIN_LIGHTING = 15659,
                SPELL_THUNDERSTORM   = 79797,
                SPELL_LIGHTNING_BOLT = 79085
            };

            enum Events
            {
                EVENT_FIVE_SECOND_SPELL = 1,
                EVENT_THUNDERSTORM
            };

            enum Npcs
            {
                NPC_WALKING_RUMBLER = 42780
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_DEFENSIVE);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CallForHelp(10.f);
                events.ScheduleEvent(EVENT_FIVE_SECOND_SPELL, 1 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_THUNDERSTORM, 10 * IN_MILLISECONDS);
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (me->IsInCombat())
                    return;
                if (who->GetEntry() != NPC_WALKING_RUMBLER)
                    return;
                if (me->GetDistance2d(who) > 15.f)
                    return;
                //VERSUS
                //if (me->IsInCombat() || who->GetEntry() != NPC_WALKING_RUMBLER || me->GetDistance2d(who) > 15.f)
                //    return;

                DoCast(who, SPELL_CHAIN_LIGHTING);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                switch (events.ExecuteEvent())
                {
                case EVENT_FIVE_SECOND_SPELL:
                    if (me->getAttackers().size() > 1)
                        DoCastVictim(RAND(SPELL_LIGHTNING_BOLT, SPELL_CHAIN_LIGHTING));
                    else
                        DoCastVictim(SPELL_LIGHTNING_BOLT);
                    events.ScheduleEvent(EVENT_FIVE_SECOND_SPELL, 5 * IN_MILLISECONDS);
                    break;
                case EVENT_THUNDERSTORM:
                    if (me->getAttackers().size() > 1)
                        DoCastAOE(SPELL_THUNDERSTORM);
                    events.ScheduleEvent(EVENT_THUNDERSTORM, 10 * IN_MILLISECONDS);
                default:
                    break;
                }
            }
        };
};

class npc_deepholm_irestone_rumbler : public CreatureScript
{
    public:
        npc_deepholm_irestone_rumbler() : CreatureScript("npc_deepholm_irestone_rumbler") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Enums
            {
                NPC_AIR_ELEMENTAL   = 44363,
                NPC_YUILDRIS        = 44371,
                NPC_RUMBLER         = 42527,
                NPC_WALKING_RAMBLER = 42780,

                EVENT_THROW_ROCK    = 1,
                EVENT_CHECK_START_COMBAT = 2,
                SPELL_THROW_ROCK    = 36645
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                events.ScheduleEvent(EVENT_CHECK_START_COMBAT, IN_MILLISECONDS);
                if (me->GetDistance(TorunskarCampPos) > 40.f)
                    me->GetMotionMaster()->MovePoint(0, TorunskarCampPos);
            }

            void JustReachedHome()
            {
                events.ScheduleEvent(EVENT_CHECK_START_COMBAT, IN_MILLISECONDS);
            }

            void TryStartAttack()
            {
                std::list<Creature*> enemys;
                me->GetCreatureListWithEntryInGrid(enemys, NPC_AIR_ELEMENTAL, 30.f);
                me->GetCreatureListWithEntryInGrid(enemys, NPC_YUILDRIS, 30.f);

                if (enemys.empty())
                    return;

                me->Attack(Trinity::Containers::SelectRandomContainerElement(enemys), true);

                events.ScheduleEvent(EVENT_THROW_ROCK, urand(15, 25) * IN_MILLISECONDS);
                events.CancelEvent(EVENT_CHECK_START_COMBAT);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                switch (events.ExecuteEvent())
                {
                case EVENT_THROW_ROCK:
                {
                     Player* player = me->SelectNearestPlayer(30.f);
                     if (player && urand(0, 99) > 50)
                         DoCast(player, SPELL_THROW_ROCK);
                     else
                     if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                         DoCast(target, SPELL_THROW_ROCK);
                     events.ScheduleEvent(EVENT_THROW_ROCK, urand(15, 25) * IN_MILLISECONDS);           
                }
                    break;
                case EVENT_CHECK_START_COMBAT:
                    if (me->GetEntry() == NPC_RUMBLER)
                    {
                        TryStartAttack();
                    }
                    break;
                default:
                    break;
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_servant_of_therazane : public CreatureScript
{
    public:
        npc_deepholm_servant_of_therazane() : CreatureScript("npc_deepholm_servant_of_therazane") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Events
            {
                EVENT_CAST_QUAKE = 1,
                EVENT_CHECK_START_COMBAT,
                EVENT_THROW_BOULDER
            };

            enum Spells
            {
                SPELL_QUAKE = 85855,
                SPELL_THROW_BOULDER = 79671
            };

            enum Npcs
            {
                NPC_AIR_ELEMENTAL = 44363,
                NPC_YUILDRIS = 44371,
                NPC_SERVANT_CAMP = 42479,
                NPC_SERVANT_LOC = 42780,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetRegeneratingHealth(true);
                float dist = me->GetDistance(TorunskarCampPos);
                if (dist > 40.f && dist < 80.f)
                    events.ScheduleEvent(EVENT_THROW_BOULDER, 5 * IN_MILLISECONDS);
                if (dist < 30.f)
                    events.ScheduleEvent(EVENT_CHECK_START_COMBAT, 5 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.CancelEvent(EVENT_CHECK_START_COMBAT);
                events.CancelEvent(EVENT_THROW_BOULDER);
                events.ScheduleEvent(EVENT_CAST_QUAKE, urand(15, 25) * IN_MILLISECONDS);
            }

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == 79688)
                    Talk(0);
                if (spell->Id == 79764)
                {
                    me->DespawnOrUnsummon(5000);
                    me->SetRegeneratingHealth(false);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                switch (events.ExecuteEvent())
                {
                case EVENT_CHECK_START_COMBAT:
                {
                    std::list<Creature*> enemys;
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_AIR_ELEMENTAL, 30.f);
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_YUILDRIS, 30.f);

                    if (enemys.empty())
                        return;

                    me->Attack(Trinity::Containers::SelectRandomContainerElement(enemys), true);

                    events.ScheduleEvent(EVENT_CAST_QUAKE, urand(15, 25) * IN_MILLISECONDS);
                    events.CancelEvent(EVENT_CHECK_START_COMBAT);
                }
                    break;
                case EVENT_CAST_QUAKE:
                    if (me->GetVictim() && me->GetDistance(me->GetVictim()) < 15.f)
                        DoCastVictim(SPELL_QUAKE);
                    events.ScheduleEvent(EVENT_CAST_QUAKE, urand(15, 25) * IN_MILLISECONDS);
                    break;
                case EVENT_THROW_BOULDER:
                    Position pos = TorunskarCampPos;
                    float dist = frand(10.0f, 20.0f);
                    float angle = (float)rand_norm() * static_cast<float>(2 * M_PI);
                    pos.m_positionX += dist * std::cos(angle);
                    pos.m_positionY += dist * std::sin(angle);
                    me->CastSpell(pos, SPELL_THROW_BOULDER, false);
                    events.ScheduleEvent(EVENT_THROW_BOULDER, urand(4, 6) * IN_MILLISECONDS);
                    break;
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class spell_elementium_grapple_line_beam : public SpellScriptLoader
{
    public:
        spell_elementium_grapple_line_beam() : SpellScriptLoader("spell_elementium_grapple_line_beam") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                Unit* caster = GetCaster();
                Unit* target = GetTarget();
                const SpellInfo* spellInfo = aurEff->GetSpellInfo();

                if (caster && target && GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEFAULT)
                {
                    caster->CastSpell(caster, 84008);
                    target->CastSpell(target, 79764);
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl;
        }
};

class npc_deepholm_crumbling_defence : public CreatureScript
{
    public:
        npc_deepholm_crumbling_defence() : CreatureScript("npc_deepholm_crumbling_defence") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) 
            {
                killcreditSpell[NPC_HARGOTH] = 84399;
                killcreditSpell[NPC_MYLRA] = 84398;
                killcreditSpell[NPC_WINTERBLUFF] = 84397;
            };

            enum Npcs
            {
                NPC_HARGOTH = 42788,
                NPC_MYLRA = 44353,
                NPC_WINTERBLUFF = 44352,

                NPC_RUMBLER = 42780,
                NPC_SERVANT = 42781,

            };

            enum Events
            {
                EVENT_SWITCH_TARGET = 1,
                EVENT_RESPAWN_ENEMYS,
                EVENT_FOUR_SECOND_TIMER,
                EVENT_CHECK_WATER_SHIELD
            };

            enum Spells
            {
                SPELL_LIGHTNING_BOLT = 79884,
                SPELL_LAVA_BURST     = 79886,
                SPELL_WATER_SHIELD   = 79949
            };

            EventMap events;
            std::map<uint32, uint32> killcreditSpell;

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPct(85.f))
                    damage = 0;
            }

            void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spell*/, uint32* /*logDamage = nullptr*/) override
            {
                if (victim->HealthBelowPct(85.f))
                    damage = 0;
            }

            void JustReachedHome()
            {
                DoCastAOE(killcreditSpell[me->GetEntry()]);
                Talk(0);
                events.ScheduleEvent(EVENT_RESPAWN_ENEMYS, 30 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SWITCH_TARGET, 33 * IN_MILLISECONDS);
            }

            void Reset()
            {
                events.Reset();
                events.ScheduleEvent(EVENT_SWITCH_TARGET, 3 * IN_MILLISECONDS);
                if (me->GetEntry() != NPC_HARGOTH)
                    DoCastAOE(SPELL_WATER_SHIELD);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SWITCH_TARGET, 3 * IN_MILLISECONDS);
                events.CancelEvent(EVENT_RESPAWN_ENEMYS);
                if (me->GetEntry() != NPC_HARGOTH)
                {
                    events.ScheduleEvent(EVENT_FOUR_SECOND_TIMER, 4 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_CHECK_WATER_SHIELD, 15 * IN_MILLISECONDS);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_SWITCH_TARGET:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    {
                        me->DeleteThreatList();
                        me->AddThreat(target, 10000.f);
                        me->Attack(target, true);
                    }
                    else
                    {
                        std::list<Creature*> enemys;
                        me->GetCreatureListWithEntryInGrid(enemys, NPC_RUMBLER, 10.f);
                        me->GetCreatureListWithEntryInGrid(enemys, NPC_SERVANT, 10.f);
                        if (enemys.empty())
                            break;

                        me->Attack(Trinity::Containers::SelectRandomContainerElement(enemys), false);
                    }
                    events.ScheduleEvent(EVENT_SWITCH_TARGET, 3 * IN_MILLISECONDS);
                    break;
                case EVENT_RESPAWN_ENEMYS:
                {
                    std::list<Creature*> enemys;
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_RUMBLER, 10.f);
                    me->GetCreatureListWithEntryInGrid(enemys, NPC_SERVANT, 10.f);

                    for (auto enemy : enemys)
                    {
                        if (!enemy->IsAlive())
                            enemy->Respawn(true);
                    }

                    break;
                }
                case EVENT_FOUR_SECOND_TIMER:
                    if (me->GetVictim())
                        DoCastVictim(RAND(SPELL_LIGHTNING_BOLT, SPELL_LIGHTNING_BOLT, SPELL_LAVA_BURST), false);
                    events.ScheduleEvent(EVENT_FOUR_SECOND_TIMER, 4 * IN_MILLISECONDS);
                    break;
                case EVENT_CHECK_WATER_SHIELD:
                    if (!me->HasAura(SPELL_WATER_SHIELD))
                        DoCastAOE(SPELL_WATER_SHIELD);
                    break;
                default:
                    break;
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_boden_the_imposing : public CreatureScript
{
    public:
        npc_deepholm_boden_the_imposing() : CreatureScript("npc_deepholm_boden_the_imposing") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Enums
            {
                SPELL_QUEST_ITEM = 79715,
                EVENT_SAY_1 = 1,
                EVENT_SAY_2 = 2,
                EVENT_KICK  = 4
            };

            bool eventStarted;
            EventMap events;
            Player* speaker;

            void Reset()
            {
                events.Reset();
                eventStarted = false;
            }

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == SPELL_QUEST_ITEM && !eventStarted)
                {
                    eventStarted = true;
                    me->StopMoving();
                    me->GetMotionMaster()->MoveIdle();
                    me->SetFacingToObject(who);
                    me->SetTarget(who->GetGUID());
                    who->MonsterSay(200000 + me->GetEntry(), LANG_UNIVERSAL, me->GetGUID());
                    speaker = who->ToPlayer();
                    events.ScheduleEvent(EVENT_SAY_1, 9 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_SAY_2, 18 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_KICK, 32 * IN_MILLISECONDS);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!eventStarted)
                    return;

                if (speaker && me->GetDistance(speaker) > 30.f)
                {
                    speaker = NULL;
                    eventStarted = false;
                    me->SendClearTarget();
                    me->SetTarget(ObjectGuid::Empty);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->Clear(true);
                    events.Reset();
                    ScriptedAI::EnterEvadeMode();
                }


                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_SAY_1:
                    if (speaker)
                        Talk(0, speaker->GetGUID());
                    break;
                case EVENT_SAY_2:
                    Talk(1);
                    break;
                case EVENT_KICK:
                    if (speaker)
                        DoCast(speaker, 79843);
                    eventStarted = false;
                    speaker = NULL;
                    me->SendClearTarget();
                    me->SetTarget(ObjectGuid::Empty);
                    me->GetMotionMaster()->Clear(true);
                    ScriptedAI::EnterEvadeMode();
                    break;
                default:
                    break;
                }
            }
        };
};

class npc_deepholm_dragul_giantbutcher : public CreatureScript
{
    public:
        npc_deepholm_dragul_giantbutcher() : CreatureScript("npc_deepholm_dragul_giantbutcher") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Enums
            {
                SPELL_SHOOT = 84837,
                SPELL_GIANTS_BANE = 86816,

                EVENT_GIANTS_BANE = 1
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_GIANTS_BANE, 6 * IN_MILLISECONDS);
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_GIANTS_BANE)
                {
                    DoCastVictim(SPELL_GIANTS_BANE);
                    events.ScheduleEvent(EVENT_GIANTS_BANE, 15 * IN_MILLISECONDS);
                }

                float dist = me->GetDistance2d(me->GetVictim());
                if (dist >= 5 && 30 >= dist)
                {
                    me->StopMoving();
                    DoSpellAttackIfReady(SPELL_SHOOT);
                }
                else
                {
                    DoMeleeAttackIfReady();
                }
            }
        };
};

class npc_deepholm_rockling : public CreatureScript
{
    public:
        npc_deepholm_rockling() : CreatureScript("npc_deepholm_rockling") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void Reset()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, 1), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                if (action == 1)
                {
                    if (Creature* target = me->FindNearestCreature(42926, 10.f)) //Chain dummy
                    {
                        DoCast(target, 80113); //Chain from right hand
                        target->CastSpell(me, 80112); //Chain from left hand
                    }
                }
            }
        };
};

class npc_deepholm_rock_chains_bunny : public CreatureScript
{
    public:
        npc_deepholm_rock_chains_bunny() : CreatureScript("npc_deepholm_rock_chains_bunny") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == 80351) //Quest item spell
                {
                    me->CastStop();
                    if (Aura* aura = me->GetAura(80113))
                    {
                        if (Unit* caster = aura->GetCaster())
                        {
                            caster->CastStop();
                            Talk(0, who->GetGUID(), true); // Emote
                            who->ToPlayer()->KilledMonsterCredit(caster->GetEntry());
                            Position pos;
                            caster->GetRandomNearPosition(pos, 10.f);
                            caster->GetMotionMaster()->MoveSplinePoint(pos);
                            caster->ToCreature()->DespawnOrUnsummon(caster->GetSplineDuration());
                        }
                    }
                }
            }
        };
};

class at_deepholm_violent_gale : public AreaTriggerScript
{
public:
    at_deepholm_violent_gale() : AreaTriggerScript("at_deepholm_violent_gale") { }

private:
    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger)
    {
        if (trigger->id == 6182)
        {
            if (player->GetQuestStatus(QUEST_VIOLENT_GALE) != QUEST_STATUS_REWARDED)
            {
                player->KilledMonsterCredit(44281);
            }
        }
        else if (trigger->id == 6183)
        {
            player->KilledMonsterCredit(44281);
            player->KilledMonsterCredit(44282);
        }

        return true;
    }
};

class npc_deepholm_colossal_gyreworm : public CreatureScript
{
    public:
        npc_deepholm_colossal_gyreworm() : CreatureScript("npc_deepholm_colossal_gyreworm") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public VehicleAI
        {
            enum Events
            {
                EVENT_CHECK_MOVING = 1
            };

            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            EventMap events;
    
            void Reset()
            {
                DoCast(83897); // Consumption aura trigger 83900 which trigger 83910 cone radius spell to get player into vehicle
                events.ScheduleEvent(EVENT_CHECK_MOVING, 500);

                me->GetMotionMaster()->MoveSplinePath(1, true, true, me->GetSpeed(MOVE_WALK), true);
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (apply)
                {
                    DoCast(who, 95169);
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_CHECK_MOVING:
                    if (Creature* creature = me->FindNearestCreature(44403, 5.f))
                    {
                        if (me->isInBack(creature))
                        {
                            events.ScheduleEvent(EVENT_CHECK_MOVING, 500);
                            break;
                        }

                        SeatMap Seats = me->GetVehicleKit()->Seats;
                        uint8 ret = 0;
                        SeatMap::const_iterator itr;
                        for (itr = Seats.begin(); itr != Seats.end(); ++itr)
                        {
                            if (!itr->second.IsEmpty())
                            {
                                if (Unit* passenger = me->GetVehicleKit()->GetPassenger(itr->first))
                                {
                                    passenger->ExitVehicle();
                                    passenger->RemoveAurasDueToSpell(95169);
                                }
                            }
                        }
                    }
                    events.ScheduleEvent(EVENT_CHECK_MOVING, 500);
                    break;
                }

                VehicleAI::UpdateAI(diff);
            }
        };
};

class spell_deepholm_consuption_aura : public SpellScriptLoader
{
    public:
        spell_deepholm_consuption_aura() : SpellScriptLoader("spell_deepholm_consuption_aura") { }
    
    private:
        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                Unit* target = GetTarget();
                target->ExitVehicle();
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE_PERCENT, AURA_EFFECT_HANDLE_REAL);
            }
        };
};

class spell_consumption_ride_vehicle : public SpellScriptLoader
{
    public:
        spell_consumption_ride_vehicle() : SpellScriptLoader("spell_consumption_ride_vehicle") { }
    
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);
    
            void ScriptEffect(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();
                if (caster && target && target->GetTypeId() == TYPEID_PLAYER)
                {
                    target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints);
                }
            }
    
            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };
    
        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_deepholm_shale_flurry : public SpellScriptLoader
{
public:
    spell_deepholm_shale_flurry() : SpellScriptLoader("spell_deepholm_shale_flurry") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl)

        void HandlePeriodicTick(AuraEffect const* aurEff)
        {
            PreventDefaultAction();
            Unit* caster = GetCaster();
            Unit* target = caster->GetVictim();
            if (target)
            {
                caster->CastSpell(target, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

class spell_deepholm_set_therazane_neutral : public SpellScriptLoader
{
public:
    spell_deepholm_set_therazane_neutral() : SpellScriptLoader("spell_deepholm_set_therazane_neutral") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        void ExtraEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Player* player = GetCaster()->ToPlayer())
            {
                player->SetReputation(1171, 3001);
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

class npc_deepholm_son_of_kor : public CreatureScript
{
    public:
        npc_deepholm_son_of_kor() : CreatureScript("npc_deepholm_son_of_kor") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Spells
            {
                SPELL_COLOSSAL_SWEEP = 80618,
                SPELL_CRUSHING_STOMP = 80613,
                SPELL_HURL_BOULDER   = 84769,
                SPELL_STONE_FIST     = 49676,

                SPELL_MURIATIC_ACID  = 80616,
                SPELL_JASPERTIP_ACID = 80660
            };

            enum Events
            {
                EVENT_COLOSSAL_SWEEP = 1,
                EVENT_CRUSHUNG_STOMP,
                EVENT_HURL_BOULDER
            };

            bool enraged;
            EventMap events;
    
            void Reset()
            {
                enraged = false;
            }

            void EnterCombat(Unit* who)
            {
                if (who->GetTypeId() == TYPEID_UNIT)
                    who->ToCreature()->CallForHelp(60.f);
                events.ScheduleEvent(EVENT_HURL_BOULDER, urand(20, 30) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_COLOSSAL_SWEEP, urand(5, 7) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_CRUSHUNG_STOMP, urand(20, 30) * IN_MILLISECONDS);
            }

            void KilledUnit(Unit* who)
            {
                if (who->GetEntry() == 42521)
                    return;

                Unit::AttackerSet mobs = me->getAttackers();
                if (mobs.empty())
                    return;
                
                if (mobs.size() < 3)
                    return;

                who->AddAura(SPELL_MURIATIC_ACID, me);

                for (Unit::AttackerSet::const_iterator itr = mobs.begin(); itr != mobs.end(); ++itr)
                {
                    if (!(*itr))
                        continue;

                    if ((*itr) == who)
                        continue;

                    Creature* npc = (*itr)->ToCreature();
                    if (!npc)
                        continue;

                    npc->AddAura(SPELL_JASPERTIP_ACID, npc);
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(50, damage) && !me->HasAura(SPELL_STONE_FIST))
                {
                    enraged = true;
                    DoCast(SPELL_STONE_FIST);
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_COLOSSAL_SWEEP:
                    if (me->getAttackers().size() == 1)
                        break;
                    DoCast(SPELL_COLOSSAL_SWEEP);
                    events.ScheduleEvent(EVENT_COLOSSAL_SWEEP, urand(5, 10) * IN_MILLISECONDS);
                    break;
                case EVENT_CRUSHUNG_STOMP:
                    if (me->getAttackers().size() < 3)
                        break;
                    DoCast(SPELL_CRUSHING_STOMP);
                    events.ScheduleEvent(EVENT_CRUSHUNG_STOMP, urand(20, 30) * IN_MILLISECONDS);
                    break;
                case EVENT_HURL_BOULDER:
                    DoCastVictim(SPELL_HURL_BOULDER);
                    events.ScheduleEvent(EVENT_HURL_BOULDER, urand(25, 27) * IN_MILLISECONDS);
                    break;
                default:
                    break;
                }


                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_jaspertip_acid : public SpellScriptLoader
{
public:
    spell_deepholm_jaspertip_acid() : SpellScriptLoader("spell_deepholm_jaspertip_acid") { }

    class spell_deepholm_jaspertip_acid_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_deepholm_jaspertip_acid_AuraScript);

        void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
        {
            PreventDefaultAction();

            if (GetTarget()->GetTypeId() != TYPEID_PLAYER)
                GetCaster()->CastSpell(GetTarget(), aurEff->spellEffectInfo().TriggerSpell, true);
        }

        void Register() override
        {
            OnEffectProc += AuraEffectProcFn(spell_deepholm_jaspertip_acid_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_deepholm_jaspertip_acid_AuraScript();
    }
};

class spell_deepholm_summon_pebble : public SpellScriptLoader
{
    public:
        spell_deepholm_summon_pebble() : SpellScriptLoader("spell_deepholm_summon_pebble") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (GetCaster()->isMoving())
                    return;

                GetCaster()->CastSpell(GetCaster(), aurEff->spellEffectInfo().BasePoints, true);
                GetCaster()->RemoveAurasDueToSpell(GetSpellInfo()->Id);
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

class npc_deepholm_kor_the_immovable : public CreatureScript
{
    public:
        npc_deepholm_kor_the_immovable() : CreatureScript("npc_deepholm_kor_the_immovable") { }

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (quest->GetQuestId() == QUEST_PEBBLE)
                player->CastSpell(player, 80667);
            if (quest->GetQuestId() == QUEST_PETRIFIED_DELICACIES)
                player->CastSpell(player, 80665);

            return true;
        }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
        };
};

class npc_deepholm_peeble : public CreatureScript
{
    public:
        npc_deepholm_peeble() : CreatureScript("npc_deepholm_peeble") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) 
            {
                clingyPoint = { 1199.336f, 1522.916f, 39.8094f };
            }

            enum Events
            {
                EVENT_CLINGY_CHECK_POINT = 1,
                EVENT_CLINGY_CAST_CHANNELING,
                EVENT_CLINGY_CAST_STOP,
                EVENT_CLINGY_SUMMON_GORGER
            };

            enum Spells
            {
                SPELL_CRYSTAL_ABSORB = 84115,
                SPELL_CRYSTAL_KILL_CREDIT = 80680,
                SPELL_SUMMON_GORGER = 80686
            };

            enum Data
            {
                DATA_CLINGY_KILLS = 1,

                DATA_CLINGY_KILLS_COUNT = 10
            };

            enum EventsGroups
            {
                GROUP_CLINGY = 1
            };

            EventMap events;
            uint8 clingyKills;
            uint8 sayCooldown;
            Position clingyPoint;

            void SetData(uint32 type, uint32 data)
            {
                if (type == DATA_CLINGY_KILLS)
                {
                    if (++clingyKills >= DATA_CLINGY_KILLS_COUNT)
                    {
                        DoCastAOE(SPELL_CRYSTAL_KILL_CREDIT);
                        events.CancelEventGroup(GROUP_CLINGY);

                        std::list<Creature *> gorgers;
                        me->GetCreatureListWithEntryInGrid(gorgers, 43171, 50.f);
                        for (auto gorger : gorgers)
                            gorger->DisappearAndDie();

                        if (Unit* owner = me->GetCharmerOrOwner())
                            owner->CastSpell(owner, 80665, true);
                        return;
                    }
                }
            }

            void SpellHit(Unit* /*who*/, SpellInfo const* spell)
            {
                if (spell->Id == 84153) // Petrified Delicacies Complete Trigger - QuestReward spell
                {
                    me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                    me->StopMoving();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveRandom(15.f, true);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->DespawnOrUnsummon(10 * IN_MILLISECONDS);
                }
            }
    
            void Reset()
            {
                events.Reset();
                clingyKills = 0;
                sayCooldown = 1;

                Unit* owner = me->GetCharmerOrOwner();
                Player* player = owner ? owner->ToPlayer() : NULL;

                if (!owner || !player)
                {
                    me->DisappearAndDie();
                    return;
                }

                if (player->GetQuestStatus(QUEST_CLINGY) != QUEST_STATUS_COMPLETE && player->GetQuestStatus(QUEST_CLINGY) != QUEST_STATUS_REWARDED)
                    events.ScheduleEvent(EVENT_CLINGY_CHECK_POINT, 1 * IN_MILLISECONDS, GROUP_CLINGY);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_CLINGY_CHECK_POINT:
                {
                    float dist = me->GetDistance(clingyPoint);
                    if (dist <= 15.f)
                    {
                        me->StopMoving();
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveSplinePoint(clingyPoint);
                        events.ScheduleEvent(EVENT_CLINGY_CAST_CHANNELING, me->GetSplineDuration() + 2 * IN_MILLISECONDS, GROUP_CLINGY);
                        events.CancelEvent(EVENT_CLINGY_CHECK_POINT);
                        break;
                    }
                    else if (15.f <= dist && dist <= 30.f)
                    {
                        if (--sayCooldown <= 0)
                        {
                            Talk(0);
                            sayCooldown = 5;
                        }
                    }
                    events.ScheduleEvent(EVENT_CLINGY_CHECK_POINT, 1 * IN_MILLISECONDS, GROUP_CLINGY);
                }
                    break;
                case EVENT_CLINGY_CAST_CHANNELING:
                    DoCastAOE(SPELL_CRYSTAL_ABSORB);
                    events.ScheduleEvent(EVENT_CLINGY_CAST_STOP, 5 * IN_MILLISECONDS, GROUP_CLINGY);
                    break;
                case EVENT_CLINGY_CAST_STOP:
                    me->CastStop();
                    me->StopMoving();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();
                    events.ScheduleEvent(EVENT_CLINGY_SUMMON_GORGER, 1 * IN_MILLISECONDS, GROUP_CLINGY);
                    break;
                case EVENT_CLINGY_SUMMON_GORGER:
                {
                    uint8 cnt = urand(1, 3);
                    while (cnt > 0)
                    {
                        DoCastAOE(SPELL_SUMMON_GORGER);
                        --cnt;
                    }
                    events.ScheduleEvent(EVENT_CLINGY_SUMMON_GORGER, 5 * IN_MILLISECONDS, GROUP_CLINGY);
                }
                    break;
                }
            }
        };
};

class npc_deepholm_crystal_gorger : public CreatureScript
{
    public:
        npc_deepholm_crystal_gorger() : CreatureScript("npc_deepholm_crystal_gorger") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void Reset()
            {
                Player* player = me->SelectNearestPlayer(50.f);
                if (!player)
                {
                    me->DisappearAndDie();
                    return;
                }

                me->Attack(player, true);
                DoCastVictim(80585);
            }

            void JustDied(Unit* /*who*/)
            {
                std::list<Creature *> pebbles;
                me->GetCreatureListWithEntryInGrid(pebbles, 43116, 51.f);
                for (auto pebble : pebbles)
                    pebble->AI()->SetData(1, 1);
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deepholm_petrifying_gaze : public SpellScriptLoader
{
    public:
        spell_deepholm_petrifying_gaze() : SpellScriptLoader("spell_deepholm_petrifying_gaze") { }
    
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);
    
            void HandleInfusion()
            {
                Player* target = GetHitPlayer();
                if (!target)
                    return;

                Aura* infusion = target->GetAura(86581);
                if (infusion && infusion->GetStackAmount() >= 5)
                {
                    target->CastSpell(target, 86580, TRIGGERED_FULL_MASK);
                }
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleInfusion);
            }
        };
    
        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_deepholm_81632_targets : public SpellScriptLoader
{
    public:
        spell_deepholm_81632_targets() : SpellScriptLoader("spell_deepholm_81632_targets") { }
    
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);
    
            void CheckTarget(WorldObject*& target)
            {
                Unit* caster = GetCaster();
                std::list<Creature*> drakes;
                //target = NULL;
                caster->GetCreatureListWithEntryInGrid(drakes, 42522, 150.f); // Find all Stone Drake in spell range

                drakes.remove_if([](WorldObject* obj) -> bool { // Filter already affected by boulder Drakes
                    if (Unit* target = obj->ToUnit())
                    {
                        if (target->HasAura(82436))
                            return true;

                        if (target->HasAura(84160))
                            return true;

                        if (target->IsInCombat())
                            return true;
                    }

                    return false;
                });

                if (drakes.empty())
                    return;

                target = Trinity::Containers::SelectRandomContainerElement(drakes);
            }
    
            void Register()
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::CheckTarget, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
            }
        };
    
        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_deepholm_stone_drake : public CreatureScript
{
    public:
        npc_deepholm_stone_drake() : CreatureScript("npc_deepholm_stone_drake") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Spells
            {
                SPELL_FEIGN_DEATH   = 82436,
                SPELL_STUN          = 84160,
                SPELL_BOULDER       = 81632,
                                    
                SPELL_WING_BUFFET   = 32914,
                SPELL_STONE_BREATH  = 96134,
                SPELL_GUARDIAN_PING = 82208
            };

            enum Enums
            {
                POINT_FALL_GROUND   = 143,

                ACTION_HIT_BOULDER  = 1,
                ACTION_CONTINUE_FLY = 2
            };

            enum Events
            {
                EVENT_WING_BUFFET  = 1,
                EVENT_STONE_BREATH = 2
            };

            EventMap events;
            bool isFallen;

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == SPELL_BOULDER)
                {
                    me->SetHealth(me->GetMaxHealth() * 0.30);
                    me->SetRegeneratingHealth(false);
                    DoCast(SPELL_FEIGN_DEATH);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_29);
                    me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                    isFallen = true;
                    me->StopMoving();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveFall(POINT_FALL_GROUND);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HIT_BOULDER), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
                if (spell->Id == SPELL_GUARDIAN_PING)
                {
                    if (me->HasAura(SPELL_STUN))
                    {
                        me->SetRegeneratingHealth(true);
                        me->RemoveAurasDueToSpell(SPELL_STUN);
                        me->Attack(who, true);
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                case ACTION_HIT_BOULDER:
                {
                    me->RemoveAurasDueToSpell(SPELL_FEIGN_DEATH);
                    DoCast(SPELL_STUN);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_29);
                    me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                    me->StopMoving();
                    me->GetMotionMaster()->MoveIdle();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CONTINUE_FLY), me->m_Events.CalculateTime(15000));
                }
                    break;
                case ACTION_CONTINUE_FLY:
                    if (me->IsInCombat())
                        return;
                    me->SetRegeneratingHealth(true);
                    me->RemoveAurasDueToSpell(SPELL_STUN);
                    isFallen = false;
                    me->GetMotionMaster()->Clear();
                    EnterEvadeMode();
                    break;
                }
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                isFallen = false;
                events.ScheduleEvent(EVENT_WING_BUFFET, urand(5, 10) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_STONE_BREATH, urand(5, 10) * IN_MILLISECONDS);
                me->GetMotionMaster()->Clear();
                me->SetRegeneratingHealth(true);
                me->RemoveAurasDueToSpell(SPELL_STUN);
            }

            void UpdateAI(uint32 diff)
            {
                if (isFallen || !UpdateVictim())
                    return;

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_WING_BUFFET:
                    DoCastVictim(SPELL_WING_BUFFET);
                    events.ScheduleEvent(EVENT_WING_BUFFET, urand(5, 10) * IN_MILLISECONDS);
                    break;
                case EVENT_STONE_BREATH:
                    DoCastVictim(SPELL_STONE_BREATH);
                    events.ScheduleEvent(EVENT_STONE_BREATH, urand(5, 10) * IN_MILLISECONDS);
                    break;
                }

                DoMeleeAttackIfReady();
            }
        };
};

Position Boulders[19] = {
    { 1989.28f, 1414.35f, 256.8214f, .0f },
    { 1966.86f, 1423.51f, 233.7063f, .0f },
    { 1984.34f, 1389.70f, 255.9563f, .0f },
    { 1996.21f, 1404.06f, 206.8333f, .0f },
    { 1933.99f, 1397.36f, 258.7354f, .0f },
    { 1981.84f, 1422.91f, 225.6353f, .0f },
    { 1955.29f, 1390.40f, 256.3313f, .0f },
    { 1993.71f, 1367.50f, 266.7123f, .0f },
    { 1970.19f, 1378.60f, 258.5053f, .0f },
    { 1974.47f, 1413.09f, 255.5393f, .0f },
    { 1954.17f, 1408.43f, 247.1113f, .0f },
    { 1953.13f, 1377.66f, 258.6933f, .0f },
    { 1967.03f, 1363.34f, 264.4803f, .0f },
    { 1998.31f, 1386.89f, 202.0403f, .0f },
    { 1935.54f, 1370.83f, 258.7654f, .0f },
    { 1971.56f, 1401.93f, 254.5923f, .0f },
    { 1992.64f, 1415.81f, 215.2613f, .0f },
    { 1991.17f, 1375.45f, 196.4623f, .0f },
    { 2002.37f, 1390.12f, 261.0793f, .0f }
};

class npc_deepholm_terrath_the_steady : public CreatureScript
{
    public:
        npc_deepholm_terrath_the_steady() : CreatureScript("npc_deepholm_terrath_the_steady") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_DONT_STOP_MOVING)
                creature->AI()->Talk(0, player->GetGUID());

            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
        {
            std::list<Creature*> guardians;
            creature->GetCreatureListWithEntryInGrid(guardians, 43591, 30.f);

            guardians.remove_if([player](Creature* mob) -> bool {
                return mob->GetCharmerOrOwnerGUID() != player->GetGUID();
            });

            for (auto guardian : guardians)
                guardian->DespawnOrUnsummon(1);

            player->CastSpell(player, 81535);

            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Enums
            {
                EVENT_GRAB_PLAYER = 1,
                EVENT_PUSH_PLAYER = 2
            };

            EventMap events;
            ObjectGuid eventPlayerGUID;
            bool aeoseraSummoned;

            void Reset()
            {
                aeoseraSummoned = false;
                events.Reset();
                eventPlayerGUID.Clear();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_AEOSERA_EVENT)
                {
                    Talk(1);
                    events.ScheduleEvent(EVENT_GRAB_PLAYER, 2 * IN_MILLISECONDS);
                }
                if (action == ACTION_SUMMON_AEOSERA)
                {
                    if (aeoseraSummoned)
                        return;

                    aeoseraSummoned = true;

                    static const Position AeoseraSP = { 2019.437f, 1364.129f, 271.478f, 0.f };
                    Creature* aeosera = me->SummonCreature(NPC_AEOSERA, AeoseraSP, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 600000);
                    if (!aeosera)
                        return;

                    aeosera->AI()->DoAction(ACTION_START_AEOSERA_EVENT);
                    if (eventPlayerGUID)
                        aeosera->AI()->Talk(0, eventPlayerGUID);
                }
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell)
            {
                if (spell->Id == 45485)
                {
                    target->CastSpell(me, 43671);
                    eventPlayerGUID = target->GetGUID();
                    events.ScheduleEvent(EVENT_PUSH_PLAYER, 5 * IN_MILLISECONDS);
                    for (int i = 0; i < 19; ++i)
                    {
                        me->SummonCreature(NPC_BOULDER_PLATFORM, Boulders[i], TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 600000);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_GRAB_PLAYER:
                    if (Player* target = me->SelectNearestPlayer(50.f))
                        DoCast(target, 45485);
                    break;
                case EVENT_PUSH_PLAYER:
                {
                    if (!eventPlayerGUID)
                        break;

                    Talk(2, eventPlayerGUID);
                    me->GetVehicleKit()->RemoveAllPassengers();
                    if (Creature* boulder = me->FindNearestCreature(NPC_BOULDER_PLATFORM, 100.f))
                    {
                        if (Player* player = ObjectAccessor::FindPlayer(eventPlayerGUID))
                            player->CastSpell(boulder, 84361);
                    }
                }
                    break;
                default:
                    break;
                }
            }
        };
};

class npc_deepholm_aeosera : public CreatureScript
{
    public:
        npc_deepholm_aeosera() : CreatureScript("npc_deepholm_aeosera") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Enums
            {
                EVENT_CAST_SEARING_BREATH = 1,

                SPELL_SEARING_BREATH = 84448,
            };

            void DoAction(int32 action)
            {
                if (action == ACTION_START_AEOSERA_EVENT)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->GetMotionMaster()->MoveSplinePath(1, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AEOSERA_START_BATTLE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    allowEnterCombat = false;
                }
                else if (action == ACTION_AEOSERA_START_BATTLE)
                {
                    me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                    me->GetMotionMaster()->MovementExpired();
                    me->GetMotionMaster()->Clear();
                    me->StopMoving();
                    me->GetMotionMaster()->MoveIdle();
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->setFaction(14);

                    events.ScheduleEvent(EVENT_CAST_SEARING_BREATH, 1 * IN_MILLISECONDS);
                }
            }

            EventMap events;
            ObjectGuid boulderGuid;
            bool allowEnterCombat;
    
            void Reset()
            {
                events.Reset();
                boulderGuid.Clear();
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(20, damage))
                {
                    me->CastStop();
                    me->setFaction(35);
                    DoCast(attacker, 96167);
                    attacker->CastSpell(attacker, 96167);
                    me->DespawnOrUnsummon(5000);
                    if (Creature* terrath = me->FindNearestCreature(NPC_TERRATH, 100.f))
                    {
                        terrath->AI()->Talk(3);
                    }
                    Talk(1, attacker->GetGUID());

                    std::list<Creature*> Boulders;
                    me->GetCreatureListWithEntryInGrid(Boulders, NPC_BOULDER_PLATFORM, 100.f);
                    for (auto boulder : Boulders)
                        boulder->AI()->DoAction(ACTION_BOLDER_DESPAWN);

                    damage = 0;
                }
            }

            void EnterCombat(Unit* who)
            {
                if (!allowEnterCombat)
                    return;

                me->GetMotionMaster()->MovementExpired();
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->GetMotionMaster()->MoveIdle();
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setFaction(14);

                events.ScheduleEvent(EVENT_CAST_SEARING_BREATH, 1 * IN_MILLISECONDS);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_CAST_SEARING_BREATH:
                {
                    
                    Player* player = me->SelectNearestPlayer(30.f);
                    if (!player || player->GetPositionZ() < 248.f)
                    {
                        me->SetHealth(me->GetMaxHealth());
                        EnterEvadeMode();
                        return;
                    }

                    if (Creature* boulder = player->GetVehicleCreatureBase())
                        boulder->m_Events.AddEvent(new DelayEventDoAction(boulder, ACTION_BOULDER_DESTROYERD), boulder->m_Events.CalculateTime(8000));

                    me->SetFacingToObject(player);
                    DoCast(player, SPELL_SEARING_BREATH);
                    events.ScheduleEvent(EVENT_CAST_SEARING_BREATH, 10 * IN_MILLISECONDS);
                    if (!allowEnterCombat)
                        allowEnterCombat = true;
                }
                    break;
                }
            }
        };
};

class npc_deepholm_boulder_platform : public CreatureScript
{
    public:
        npc_deepholm_boulder_platform() : CreatureScript("npc_deepholm_boulder_platform") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void PassengerBoarded(Unit* passenger, int8 seat, bool apply)
            {
                if (apply) {
                    passenger->RemoveAurasDueToSpell(VEHICLE_SPELL_PARACHUTE);
                    if (me->GetPositionZ() >= 248.f)
                    {
                        if (Creature* terrath = me->FindNearestCreature(NPC_TERRATH, 100.f))
                            terrath->AI()->DoAction(ACTION_SUMMON_AEOSERA);
                    }
                }
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell)
            {
                if (target->GetTypeId() == TYPEID_PLAYER)
                {
                    if (target->GetVehicle() == NULL)
                    {
                        target->RemoveAurasDueToSpell(VEHICLE_SPELL_PARACHUTE);
                    }
                }
            }

            void DoAction(int32 action)
            {
                if (!me->GetVehicleKit())
                    return;

                if (action == ACTION_BOULDER_DESTROYERD)
                {
                    if (me->GetVehicleKit()->GetPassenger(0))
                        Talk(0, me->GetVehicleKit()->GetPassenger(0)->GetGUID());

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BOULDER_DESTROYERD_2), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID + ACTION_BOULDER_DESTROYERD);
                }
                else if (action == ACTION_BOULDER_DESTROYERD_2)
                {
                    me->GetVehicleKit()->RemoveAllPassengers();
                    DoCastAOE(84509);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->GetMotionMaster()->MoveFall();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BOLDER_DESPAWN), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID + ACTION_BOULDER_DESTROYERD_2);
                }
                else if (action == ACTION_BOLDER_DESPAWN)
                {
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + ACTION_BOULDER_DESTROYERD);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + ACTION_BOULDER_DESTROYERD_2);
                    me->GetVehicleKit()->RemoveAllPassengers();
                    me->DespawnOrUnsummon(1000);
                }
            }
        };
};

class npc_opalescent_guardian : public CreatureScript
{
    public:
        npc_opalescent_guardian() : CreatureScript("npc_opalescent_guardian") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Enums
            {
                ACTION_AFTER_SUMMON = 1,

                EVENT_CHECK_POINT = 1
            };

            EventMap events;
            Position pos;

            void Reset()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AFTER_SUMMON), me->m_Events.CalculateTime(1000));
                pos = { 2305.778f, 341.3394f, 171.3487f };
            }

            void DoAction(int32 action)
            {
                Unit* player = me->GetCharmerOrOwner();
                if (!player)
                {
                    me->DisappearAndDie();
                    return;
                }
                me->GetMotionMaster()->MoveFollow(player, 1.f, urand(0, 90) - 45);
                me->SetSpeed(MOVE_RUN, 3.f);
                DoCastAOE(82222);
                events.ScheduleEvent(EVENT_CHECK_POINT, 1000);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case EVENT_CHECK_POINT:
                    if (me->GetDistance(pos) < 120.f)
                    {
                        DoCast(81360);
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveSplinePoint(pos, 5.f);
                        me->DespawnOrUnsummon(me->GetSplineDuration());
                        events.CancelEvent(EVENT_CHECK_POINT);
                    }
                    events.ScheduleEvent(EVENT_CHECK_POINT, 1000);
                    break;
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_doomshrooms : public CreatureScript
{
    public:
        npc_deepholm_doomshrooms() : CreatureScript("npc_deepholm_doomshrooms") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) 
            {
                killed = false;
            }
    
            bool killed;

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;
                    me->SetHealth(1);

                    if (!killed)
                    {
                        me->SetObjectScale(1.f);
                        me->SetRegeneratingHealth(false);
                        DoCastAOE(50542);
                        if (attacker->GetTypeId() == TYPEID_PLAYER)
                            attacker->ToPlayer()->KilledMonsterCredit(me->GetEntry(), me->GetGUID());
                        me->DespawnOrUnsummon(2000);
                        me->CombatStop(false);
                    }

                    killed = true;
                }
            }
        };
};

class npc_deepholm_lorvarius_gorsik : public CreatureScript
{
    public:
        npc_deepholm_lorvarius_gorsik() : CreatureScript("npc_deepholm_lorvarius_gorsik") { }
    
        bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_A_HEAD_FULL_OF_WIND)
            {
                player->CastSpell(player, 81225);
            }
            return true;
        }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == 81359)
                {
                    who->ToCreature()->DespawnOrUnsummon(1);
                }
            }
        };
};

class npc_deepholm_whirly_wind : public CreatureScript
{
    public:
        npc_deepholm_whirly_wind() : CreatureScript("npc_deepholm_whirly_wind") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void Reset()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, 1), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                Unit* player = me->GetCharmerOrOwner();
                if (!player)
                {
                    me->DisappearAndDie();
                    return;
                }
                me->GetMotionMaster()->MoveFollow(player, 1.f, urand(0, 90) - 45);
                me->SetSpeed(MOVE_RUN, 3.0f);
            }

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == 84510 && me->HasAura(81222))
                {
                    DoCast(me, 81223);
                }
            }
        };
};

class npc_deepholm_trogg_attackers : public CreatureScript
{
    public:
        npc_deepholm_trogg_attackers() : CreatureScript("npc_deepholm_trogg_attackers") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool initialize;

            enum Enums
            {
                EVENT_DAMAGE_SELF = 1,
                EVENT_CHECK_ME
            };

            void Reset()
            {
                initialize = false;
                events.Reset();
                TryToInitialize();
                events.ScheduleEvent(EVENT_CHECK_ME, 1000);
            }

            void TryToInitialize()
            {
                std::list<Creature*> defenders;
                me->GetCreatureListWithEntryInGrid(defenders, 43871, 150.f);
                me->GetCreatureListWithEntryInGrid(defenders, 43138, 150.f);
                me->GetCreatureListWithEntryInGrid(defenders, 43232, 150.f);

                if (defenders.empty())
                    return;

                defenders.sort(Trinity::ObjectDistanceOrderPred(me, true));
                defenders.resize(std::min((int)defenders.size(), 5));
                Creature* target = Trinity::Containers::SelectRandomContainerElement(defenders);
                me->GetMotionMaster()->MoveChase(target);
                me->SetRespawnTime(0);
                me->SetRespawnDelay(urand(1, 20));
                me->SetCorpseDelay(0);
                events.ScheduleEvent(EVENT_DAMAGE_SELF, me->GetSplineDuration());
                initialize = true;
            }

            void EnterEvadeMode() { }

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                if (spell->Id == 82297) // Spell from catapult
                {
                    if (Vehicle* catapult = who->GetVehicleKit())
                    {
                        if (Unit* passenger = catapult->GetPassenger(0))
                        {
                            if (passenger->GetTypeId() == TYPEID_PLAYER)
                            {
                                passenger->ToPlayer()->KilledMonsterCredit(43978);
                            }
                        }
                    }
                    me->DisappearAndDie();
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);
                
                uint32 event = events.ExecuteEvent();

                if (event == EVENT_DAMAGE_SELF)
                {
                    me->DealDamage(me, me->GetMaxHealth() / frand(10.f, 20.f));
                    events.ScheduleEvent(EVENT_DAMAGE_SELF, 1 * IN_MILLISECONDS);
                }
                else if (event == EVENT_CHECK_ME)
                {
                    if (!initialize)
                    {
                        TryToInitialize();
                        events.ScheduleEvent(EVENT_CHECK_ME, 1000);
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_giant_mushrom : public CreatureScript
{
    public:
        npc_deepholm_giant_mushrom() : CreatureScript("npc_deepholm_giant_mushrom") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void OnSpellClick(Unit* clicker, bool& result)
            {
                Player* player = clicker->ToPlayer();

                if (player->GetQuestStatus(QUEST_SPROUT_NO_MORE) != QUEST_STATUS_INCOMPLETE)
                    return;

                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->SetCanFly(true);
                DoCast(82458);
                player->KilledMonsterCredit(me->GetEntry());
                me->GetMotionMaster()->MovePoint(1, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() - 20.f);
                me->DespawnOrUnsummon(me->GetSplineDuration());
            }

            void Reset()
            {
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            }
        };
};

enum OremantleEnums
{
    NPC_FLINT_OREMANTLE = 44152,
    NPC_BOULDERGUT      = 44151,
    NPC_OREMANTLE       = 44153,

    ACTION_BOULDERGUT_DIED  = 1001,
    ACTION_STONEFATHER_FREE = 1002,

    SPELL_LEFT_CHAIN = 82623,
    SPELL_RIGHT_CHAIN = 82624
};

class npc_deepholm_stonefather_oremantle : public CreatureScript
{
    public:
        npc_deepholm_stonefather_oremantle() : CreatureScript("npc_deepholm_stonefather_oremantle") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Enums
            {
                ACTION_EVENT_RESETING = 1,
            };

            enum Events
            {
                EVENT_SAY_0 = 1,
                EVENT_SAY_1,
                EVENT_SAY_2,
                EVENT_SAY_3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_RESETING), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EVENT_RESETING:
                    {
                         std::list<Creature*> chains;
                         me->GetCreatureListWithEntryInGrid(chains, 44154, 20.f);
                         for (auto chain : chains)
                         {
                             if (chain->GetPositionX() > 1750)
                                 chain->CastSpell(me, SPELL_LEFT_CHAIN);
                             else
                                 chain->CastSpell(me, SPELL_RIGHT_CHAIN);
                         }

                         if (Creature* flint = me->FindNearestCreature(NPC_FLINT_OREMANTLE, 20.f))
                         {
                             if (Creature* bouldergut = me->FindNearestCreature(NPC_BOULDERGUT, 20.f, false))
                             {
                                 bouldergut->Respawn(true);
                                 flint->AI()->AttackStart(bouldergut);
                                 flint->AddThreat(bouldergut, 100.f);
                                 bouldergut->AddThreat(flint, 100.f);
                             }
                             if (Creature* bouldergut = me->FindNearestCreature(NPC_BOULDERGUT, 20.f, true))
                             {
                                 flint->AI()->AttackStart(bouldergut);
                             }
                         }
                    }
                        break;
                    case ACTION_STONEFATHER_FREE:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        me->DespawnOrUnsummon(40 * IN_MILLISECONDS);
                        events.ScheduleEvent(EVENT_SAY_0, 3 * IN_MILLISECONDS);
                        break;
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_SAY_0:
                        Talk(0);
                        events.ScheduleEvent(EVENT_SAY_1, 5 * IN_MILLISECONDS);
                        break;
                    case EVENT_SAY_1:
                        Talk(1);
                        events.ScheduleEvent(EVENT_SAY_2, 7 * IN_MILLISECONDS);
                        break;
                    case EVENT_SAY_2:
                        Talk(2);
                        events.ScheduleEvent(EVENT_SAY_3, 7 * IN_MILLISECONDS);
                        break;
                    case EVENT_SAY_3:
                        Talk(3);
                        break;
                }
            }
        };
};

class npc_deepholm_flint_oremantle : public CreatureScript
{
    public:
        npc_deepholm_flint_oremantle() : CreatureScript("npc_deepholm_flint_oremantle") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Events
            {
                EVENT_COMMANDING_SHOUT = 1,
                EVENT_SUNDER_ARMOR,
                EVENT_THUNDERCLAP,

                EVENT_GOTO_STONEFATHER,
                EVENT_BROKE_CHAIN,
                EVENT_BROKE_CHAIN_2,
                EVENT_FRIENDLY,
                EVENT_SAY_LAST,

                EVENT_GROUP_BATTLE = 8
            };

            enum Spells
            {
                SPELL_COMMANDING_SHOUT = 80983,
                SPELL_CHARGE           = 22120,
                SPELL_SUNDER_ARMOR     = 11971,
                SPELL_THUNDERCLAP      = 8078,
            };

            EventMap events;
            bool isEventStarted;

            void Reset()
            {
                events.Reset();
                isEventStarted = false;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BOULDERGUT_DIED)
                {
                    events.CancelEventGroup(EVENT_GROUP_BATTLE);
                    me->GetMotionMaster()->MoveSplinePoint(me->GetHomePosition());
                    events.ScheduleEvent(EVENT_GOTO_STONEFATHER, me->GetSplineDuration());
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                damage = 0;
            }

            void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spell*/, uint32* /*logDamage = nullptr*/) override
            {
                damage = 0;
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_COMMANDING_SHOUT, 1 * IN_MILLISECONDS, EVENT_GROUP_BATTLE);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(0, 10) * IN_MILLISECONDS, EVENT_GROUP_BATTLE);
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(6, 10) * IN_MILLISECONDS, EVENT_GROUP_BATTLE);

                DoCast(who, SPELL_CHARGE);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_COMMANDING_SHOUT:
                        DoCast(SPELL_COMMANDING_SHOUT);
                        events.ScheduleEvent(EVENT_COMMANDING_SHOUT, 20 * IN_MILLISECONDS, EVENT_GROUP_BATTLE);
                        break;
                    case EVENT_SUNDER_ARMOR:
                        DoCastVictim(SPELL_SUNDER_ARMOR);
                        events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9, 19) * IN_MILLISECONDS, EVENT_GROUP_BATTLE);
                        break;
                    case EVENT_THUNDERCLAP:
                        DoCast(SPELL_THUNDERCLAP);
                        events.ScheduleEvent(EVENT_THUNDERCLAP, urand(6, 10) * IN_MILLISECONDS, EVENT_GROUP_BATTLE);
                        break;
                    case EVENT_GOTO_STONEFATHER:
                    {
                        Position next = { 1747.727f, 1809.747f, 357.1966f };
                        me->GetMotionMaster()->MoveSplinePoint(next);
                        if (Creature* stonefather = me->FindNearestCreature(NPC_OREMANTLE, 20.f))
                        {
                            me->SetFacingToObject(stonefather);
                        }
                    }
                        events.ScheduleEvent(EVENT_BROKE_CHAIN, me->GetSplineDuration());
                        break;
                    case EVENT_BROKE_CHAIN:
                        Talk(1);
                        if (Creature* stonefather = me->FindNearestCreature(NPC_OREMANTLE, 20.f))
                        {
                            stonefather->RemoveAurasDueToSpell(SPELL_RIGHT_CHAIN);
                        }
                        events.ScheduleEvent(EVENT_BROKE_CHAIN_2, 5 * IN_MILLISECONDS);
                        break;
                    case EVENT_BROKE_CHAIN_2:
                        Talk(2);
                        if (Creature* stonefather = me->FindNearestCreature(NPC_OREMANTLE, 20.f))
                        {
                            stonefather->RemoveAurasDueToSpell(SPELL_LEFT_CHAIN);
                            stonefather->AI()->DoAction(ACTION_STONEFATHER_FREE);
                        }
                        me->SetFacingTo(4.328416f);
                        me->DespawnOrUnsummon(40 * IN_MILLISECONDS);
                        events.ScheduleEvent(EVENT_FRIENDLY, 5 * IN_MILLISECONDS);
                        events.ScheduleEvent(EVENT_SAY_LAST, 28 * IN_MILLISECONDS);
                        break;
                    case EVENT_FRIENDLY:
                        me->setFaction(35);
                        break;
                    case EVENT_SAY_LAST:
                        Talk(3);
                        break;
                }

                DoMeleeAttackIfReady();
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!isEventStarted
                    && who->GetTypeId() == TYPEID_PLAYER
                    && who->GetDistance(me) < 20.f)
                {
                    Talk(0, who->GetGUID());
                    isEventStarted = true;
                    events.RescheduleEvent(EVENT_COMMANDING_SHOUT, 1 * IN_MILLISECONDS, EVENT_GROUP_BATTLE);
                }
            }
        };
};

class npc_deepholm_bouldergut : public CreatureScript
{
    public:
        npc_deepholm_bouldergut() : CreatureScript("npc_deepholm_bouldergut") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Events
            {
                EVENT_BATTLE_SHOUT = 1,
                EVENT_ENRAGE,
                EVENT_SLAM
            };

            enum Spells
            {
                SPELL_BATTLE_SHOUT = 32064,
                SPELL_ENRAGE       = 56646,
                SPELL_SLAM         = 79881
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_BATTLE_SHOUT, 1 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_ENRAGE, urand(10, 15) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SLAM, 10 * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*who*/)
            {
                if (Creature* flint = me->FindNearestCreature(NPC_FLINT_OREMANTLE, 20.f))
                {
                    flint->AI()->DoAction(ACTION_BOULDERGUT_DIED);
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_BATTLE_SHOUT:
                        DoCast(SPELL_BATTLE_SHOUT);
                        events.ScheduleEvent(EVENT_BATTLE_SHOUT, urand(20, 25) * IN_MILLISECONDS);
                        break;
                    case EVENT_ENRAGE:
                        DoCast(SPELL_ENRAGE);
                        events.ScheduleEvent(EVENT_ENRAGE, urand(10, 15) * IN_MILLISECONDS);
                        break;
                    case EVENT_SLAM:
                        DoCast(SPELL_SLAM);
                        events.ScheduleEvent(EVENT_ENRAGE, 10 * IN_MILLISECONDS);
                        break;
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_maruut : public CreatureScript
{
    public:
        npc_deepholm_maruut() : CreatureScript("npc_deepholm_maruut") { }
    
        bool OnQuestAccept(Player* player, Creature* /* NULL */, Quest const* quest)
        {
            if (quest->GetQuestId() == QUEST_THE_VERY_EARTH_BENEATH_OUR)
            {
                player->CastSpell(player, 88957);
                player->GetPhaseMgr().SetCustomPhase(4);
                player->SetReputation(1171, -42000);
            }

            return false;
        }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
        };
};

class npc_deepholm_verlok_pillartumbler : public CreatureScript
{
    public:
        npc_deepholm_verlok_pillartumbler() : CreatureScript("npc_deepholm_verlok_pillartumbler") { }
    
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Enums
            {
                ACTION_START_FALL = 1,
                ACTION_FALL_END = 2,
                ACTION_MOVE_TO_POINT = 3,
                ACTION_DESPAWN = 4,

                SPELL_FALL_STUN = 81352,
                SPELL_CRUSH_ARMOR = 33661,
                SPELL_HARMSTRING = 9080,

                EVENT_CRUSH_ARMOR = 1,
                EVENT_HAMSTRING = 2
            };

            EventMap events;

            void Reset()
            {
                me->SetRespawnDelay(0);
                me->SetRespawnTime(urand(0, 5));
                me->SetCorpseDelay(10);
                me->SetRegeneratingHealth(false);
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FALL), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_START_FALL)
                {
                    float tz = me->GetMap()->GetHeight(me->GetPhaseMask(), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() - 50, true, MAX_FALL_DISTANCE);
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(me->GetPositionX(), me->GetPositionY(), tz, false);
                    init.SetVelocity(4.5f);
                    init.SetFall();
                    init.Launch();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FALL_END), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID + ACTION_START_FALL);
                }
                else if (action == ACTION_FALL_END)
                {
                    me->SetReactState(REACT_DEFENSIVE);
                    DoCast(me, SPELL_FALL_STUN);
                    me->SetHealth(me->GetMaxHealth() * 0.7f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_POINT), me->m_Events.CalculateTime(10 * IN_MILLISECONDS), true, DEFAULT_BASIC_EVENT_ID + ACTION_FALL_END);
                }
                else if (action == ACTION_MOVE_TO_POINT)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    Position despawnPos = { 1960.2542f, -596.8239f, 172.0671f };
                    me->GetMotionMaster()->MoveSplinePoint(despawnPos);
                    me->SetSpeed(MOVE_RUN, 2.5f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID + ACTION_MOVE_TO_POINT);
                }
                else if (action == ACTION_DESPAWN)
                {
                    me->SetCorpseDelay(10);
                    me->DespawnOrUnsummon(0);
                }
            }

            void EnterEvadeMode()
            {
                DoAction(ACTION_MOVE_TO_POINT);
            }

            void EnterCombat(Unit* who)
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + ACTION_START_FALL);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + ACTION_FALL_END);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + ACTION_MOVE_TO_POINT);
                me->RemoveAurasDueToSpell(SPELL_FALL_STUN);

                events.ScheduleEvent(EVENT_CRUSH_ARMOR, urand(5, 15) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_HAMSTRING, urand(10, 15) * IN_MILLISECONDS);
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_CRUSH_ARMOR:
                        DoCastVictim(SPELL_CRUSH_ARMOR);
                        events.ScheduleEvent(EVENT_CRUSH_ARMOR, urand(5, 15) * IN_MILLISECONDS);
                        break;
                    case EVENT_HAMSTRING:
                        DoCastVictim(SPELL_HARMSTRING);
                        events.ScheduleEvent(EVENT_HAMSTRING, urand(10, 15) * IN_MILLISECONDS);
                        break;
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum GlupEvent
{
    NPC_GLOP = 43372,
    NPC_NORSALA = 43503,

    ACTION_PART_TWO = 1001,
    ACTION_GLOP_DIED = 1002,
};

class npc_deepholm_earthmender_norsala : public CreatureScript
{
    public:
        npc_deepholm_earthmender_norsala() : CreatureScript("npc_deepholm_earthmender_norsala") { }

        bool OnGossipSelect(Player* player, Creature* me, uint32 /* null */, uint32 /* null */)
        {
            me->AI()->DoAction(ACTION_START_EVENT);
            player->KilledMonsterCredit(me->GetEntry());
            player->CLOSE_GOSSIP_MENU();

            return true;
        }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum Enums
        {
            ACTION_START_EVENT = 1,


            EVENT_START_EVENT = 1,
            EVENT_SAY_1_TO_GLUP = 2,
            EVENT_START_PERSECUTION = 3,
            EVENT_PERSECUTION_1 = 4,
            EVENT_CAST_RANDOM_SPELL = 5,
            EVENT_CHASE = 6,
            EVENT_PERSECUTION_2 = 7,
            EVENT_PERSECUTION_3 = 8,

            SPELL_LIGHTNING_BOLT = 79884,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            bool isEventStarted;
            ObjectGuid glopGUID;
            EventMap events;
    
            void DoAction(int32 action)
            {
                switch (action)
                {
                	case ACTION_START_EVENT:
                        Talk(0);
                        isEventStarted = true;
                        events.ScheduleEvent(EVENT_START_EVENT, 2000);
                		break;
                    case ACTION_PART_TWO:
                        events.ScheduleEvent(EVENT_PERSECUTION_2, 2 * IN_MILLISECONDS);
                        break;
                    case ACTION_GLOP_DIED:
                        me->DespawnOrUnsummon(10 * IN_MILLISECONDS);
                        break;
                }
            }

            void Reset()
            {
                isEventStarted = false;
                glopGUID.Clear();
                events.Reset();
                me->SetRespawnDelay(0);
                me->SetRespawnTime(0);
                me->SetCorpseDelay(0);
                me->DespawnOrUnsummon(10 * MINUTE * IN_MILLISECONDS); //Reset event after 10 min
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!isEventStarted)
                    return;

                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_START_EVENT:
                    {
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->GetMotionMaster()->MoveSplinePath(1);
                        events.ScheduleEvent(EVENT_SAY_1_TO_GLUP, me->GetSplineDuration());
                    }
                		break;
                    case EVENT_SAY_1_TO_GLUP:
                    {
                        if (Creature* glop = me->FindNearestCreature(NPC_GLOP, 15.f))
                        {
                            glopGUID = glop->GetGUID();
                            glop->AI()->DoAction(ACTION_START_EVENT);
                            me->SetTarget(glopGUID);
                        }
                        else
                        {
                            me->DespawnOrUnsummon(1);
                            return;
                        }
                        Talk(1);
                        events.ScheduleEvent(EVENT_START_PERSECUTION, 8 * IN_MILLISECONDS);
                    }
                        break;
                    case EVENT_START_PERSECUTION:
                    {
                        if (!glopGUID)
                        {
                            me->DespawnOrUnsummon(0);
                            return;
                        }
                        if (Creature* glop = ObjectAccessor::GetCreature(*me, glopGUID))
                        {
                            DoCast(glop, SPELL_LIGHTNING_BOLT);
                        }
                        events.ScheduleEvent(EVENT_PERSECUTION_1, 3.5f * IN_MILLISECONDS);
                    }
                        break;
                    case EVENT_PERSECUTION_1:
                        Talk(2);
                        events.ScheduleEvent(EVENT_CAST_RANDOM_SPELL, 1 * IN_MILLISECONDS);
                        events.ScheduleEvent(EVENT_CHASE, 1 * IN_MILLISECONDS);
                        if (Creature* glop = ObjectAccessor::GetCreature(*me, glopGUID))
                        {
                            me->AddThreat(glop, 1000.f);
                            glop->AddThreat(me, 1.f);
                        }
                        break;
                    case EVENT_CAST_RANDOM_SPELL:
                        if (Creature* glop = ObjectAccessor::GetCreature(*me, glopGUID))
                            DoCast(glop, RAND(79913, 79886, 79884));
                        events.ScheduleEvent(EVENT_CAST_RANDOM_SPELL, 3 * IN_MILLISECONDS);
                        break;
                    case EVENT_CHASE:
                        if (!me->HasUnitState(UNIT_STATE_CASTING))
                        {
                            if (Creature* glop = ObjectAccessor::GetCreature(*me, glopGUID))
                                me->GetMotionMaster()->MoveChase(glop);
                        }
                        events.ScheduleEvent(EVENT_CHASE, 1 * IN_MILLISECONDS);
                        break;
                    case EVENT_PERSECUTION_2:
                        Talk(3);
                        events.ScheduleEvent(EVENT_PERSECUTION_3, 5 * IN_MILLISECONDS);
                        break;
                    case EVENT_PERSECUTION_3:
                        Talk(4);
                        //events.ScheduleEvent(EVENT_PERSECUTION_3, 5 * IN_MILLISECONDS);
                        break;
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_glop : public CreatureScript
{
    public:
        npc_deepholm_glop() : CreatureScript("npc_deepholm_glop") {}

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Enums
            {
                EVENT_START_EVENT = 1,
                EVENT_START_EVENT_2 = 2,
                EVENT_START_PERSECUTION = 3,
                EVENT_JUMP_1 = 4,
                EVENT_PERSECUTION_1 = 5,
                EVENT_FIRST_POINT_REACHED = 6,
                EVENT_THROW_BOOMSHROOM = 7,
                EVENT_PERSECUTION_2 = 8,
                EVENT_JUMP_2 = 9,
                EVENT_PERSECUTION_3 = 10,
                EVENT_SECOND_POINT_REACHED = 11,
                EVENT_PERSECUTION_4 = 12,
                EVENT_JUMP_3 = 13,
                EVENT_PERSECUTION_5 = 14,
                EVENT_FINAL_POINT_REACHED = 15,

                ACTION_START_EVENT = 1,

                SPELL_THROW_BOOMSHROOM = 81320,
                SPELL_FUNGAL_GROWTH = 81304,
            };

            EventMap events;
            bool isEventStarted;
            bool isFirstPointCompleted;
            bool isSecondPointCompleted;

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_EVENT:
                    {
                        isEventStarted = true;
                        events.ScheduleEvent(EVENT_START_EVENT, 6 * IN_MILLISECONDS);
                    }
                        break;
                }
            }

            void Reset()
            {
                isEventStarted = false;
                isFirstPointCompleted = false;
                isSecondPointCompleted = false;
                me->SetReactState(REACT_PASSIVE);
                me->SetRegeneratingHealth(false);
                me->SetSpeed(MOVE_WALK, 6);
                me->SetRespawnDelay(0);
                me->SetRespawnTime(0);
                me->SetCorpseDelay(10 * IN_MILLISECONDS);
                me->DespawnOrUnsummon(10 * MINUTE * IN_MILLISECONDS); //Reset event after 10 min
            }

            void JustDied(Unit* who)
            {
                Talk(4);
                if (Creature* norsala = me->FindNearestCreature(NPC_NORSALA, 25.f))
                {
                    norsala->AI()->DoAction(ACTION_GLOP_DIED);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isFirstPointCompleted && me->HealthBelowPctDamaged(66, damage))
                {
                    isFirstPointCompleted = true;
                    events.CancelEvent(EVENT_THROW_BOOMSHROOM);
                    events.ScheduleEvent(EVENT_PERSECUTION_2, 1);

                    if (Creature* norsala = me->FindNearestCreature(NPC_NORSALA, 15.f))
                    {
                        norsala->AI()->DoAction(ACTION_PART_TWO);
                    }
                }
                if (!isSecondPointCompleted && me->HealthBelowPctDamaged(33, damage))
                {
                    isSecondPointCompleted = true;
                    events.CancelEvent(EVENT_THROW_BOOMSHROOM);
                    events.ScheduleEvent(EVENT_PERSECUTION_4, 1);
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                if (!isEventStarted)
                    return;

                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_START_EVENT:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        Talk(0);
                        events.ScheduleEvent(EVENT_START_EVENT_2, 1 * IN_MILLISECONDS);
                		break;
                    case EVENT_START_EVENT_2:
                    {
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        std::list<Player*> plrs;
                        me->GetPlayerListInGrid(plrs, 50.f);
                        for (auto plr : plrs)
                        {
                            plr->SetInCombatWith(me);
                            plr->AddThreat(me, 1.f);
                            me->AddThreat(plr, 1.f);
                        }
                        events.ScheduleEvent(EVENT_START_PERSECUTION, 1 * IN_MILLISECONDS);
                    }
                        break;
                    case EVENT_START_PERSECUTION:
                    {
                        Position pos = { 1633.945f, -487.455f, 145.3732f };
                        me->GetMotionMaster()->MoveSplinePoint(pos);
                        events.ScheduleEvent(EVENT_JUMP_1, me->GetSplineDuration());
                    }
                        break;
                    case EVENT_JUMP_1:
                        me->GetMotionMaster()->MoveJump(1606.36f, -484.398f, 155.191f, me->GetSpeed(MOVE_WALK), 13.01f);
                        events.ScheduleEvent(EVENT_PERSECUTION_1, me->GetSplineDuration());
                        break;
                    case EVENT_PERSECUTION_1:
                        me->GetMotionMaster()->MoveSplinePath(1);
                        events.ScheduleEvent(EVENT_FIRST_POINT_REACHED, me->GetSplineDuration());
                        break;
                    case EVENT_FIRST_POINT_REACHED:
                        Talk(1);
                        me->SetFacingTo(-me->GetOrientation());
                        DoCast(SPELL_FUNGAL_GROWTH);
                        events.ScheduleEvent(EVENT_THROW_BOOMSHROOM, 2 * IN_MILLISECONDS);
                        break;
                    case EVENT_THROW_BOOMSHROOM:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                        {
                            DoCast(target, SPELL_THROW_BOOMSHROOM);
                        }
                        events.ScheduleEvent(EVENT_THROW_BOOMSHROOM, 4 * IN_MILLISECONDS);
                        break;
                    case EVENT_PERSECUTION_2:
                        me->GetMotionMaster()->MoveSplinePath(2);
                        events.ScheduleEvent(EVENT_JUMP_2, me->GetSplineDuration());
                        break;
                    case EVENT_JUMP_2:
                        me->GetMotionMaster()->MoveJump(1508.569f, -446.7014f, 169.7493f, me->GetSpeed(MOVE_WALK), 13.0f);
                        events.ScheduleEvent(EVENT_PERSECUTION_3, me->GetSplineDuration());
                        break;
                    case EVENT_PERSECUTION_3:
                        me->GetMotionMaster()->MoveSplinePath(3);
                        events.ScheduleEvent(EVENT_SECOND_POINT_REACHED, me->GetSplineDuration());
                        break;
                    case EVENT_SECOND_POINT_REACHED:
                        Talk(2);
                        me->SetFacingTo(-me->GetOrientation());
                        DoCast(SPELL_FUNGAL_GROWTH);
                        events.ScheduleEvent(EVENT_THROW_BOOMSHROOM, 2 * IN_MILLISECONDS);
                        break;
                    case EVENT_PERSECUTION_4:
                        me->GetMotionMaster()->MoveSplinePath(4);
                        events.ScheduleEvent(EVENT_JUMP_3, me->GetSplineDuration());
                        break;
                    case EVENT_JUMP_3:
                        me->GetMotionMaster()->MoveJump(1516.406f, -567.4566f, 166.3472f, me->GetSpeed(MOVE_WALK), 13.0f);
                        events.ScheduleEvent(EVENT_PERSECUTION_5, me->GetSplineDuration());
                        break;
                    case EVENT_PERSECUTION_5:
                        me->GetMotionMaster()->MoveSplinePath(5);
                        events.ScheduleEvent(EVENT_FINAL_POINT_REACHED, me->GetSplineDuration());
                        break;
                    case EVENT_FINAL_POINT_REACHED:
                        Talk(3);
                        me->SetFacingTo(-me->GetOrientation());
                        DoCast(SPELL_FUNGAL_GROWTH);
                        events.ScheduleEvent(EVENT_THROW_BOOMSHROOM, 2 * IN_MILLISECONDS);
                        break;

                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deepholm_boombshroom : public CreatureScript
{
    public:
        npc_deepholm_boombshroom() : CreatureScript("npc_deepholm_boombshroom") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Enums
            {
                EVENT_GROW   = 1,
                EVENT_GROW_2 = 2,
                EVENT_BOOM   = 3,

                SPELL_BOOM   = 81319
            };

            EventMap events;

            void Reset()
            {
                events.ScheduleEvent(EVENT_GROW, 2 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_GROW_2, 4 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_BOOM, 6 * IN_MILLISECONDS);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                	case EVENT_GROW:
                        me->SetObjectScale(3.f);
                		break;
                    case EVENT_GROW_2:
                        me->SetObjectScale(5.f);
                        break;
                    case EVENT_BOOM:
                        DoCastAOE(SPELL_BOOM);
                        me->SetObjectScale(1.f);
                        me->DespawnOrUnsummon(2000);
                        break;
                }
            }
        };
};

class npc_deepholm_therazane_mother : public CreatureScript
{
    public:
        npc_deepholm_therazane_mother() : CreatureScript("npc_deepholm_therazane_mother") { }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
        {
            if (action == 1)
            {
                creature->AI()->DoAction(1);
                player->CastSpell(player, 82138);
                player->CLOSE_GOSSIP_MENU();

                return true;
            }

            return false;
        }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Events
            {
                EVENT_SAY_2 = 1,
                EVENT_SAY_3 = 2,
                EVENT_SAY_4 = 3,
                EVENT_SAY_5 = 4,
                EVENT_SAY_6 = 5,
                EVENT_SAY_7 = 6,
                EVENT_SAY_8 = 7,
                EVENT_SAY_9 = 8,
                EVENT_SAY_10 = 9,
                EVENT_END = 10,
            };

            bool is_at_the_stonemothers_call;
            EventMap events;

            void Reset()
            {
                is_at_the_stonemothers_call = false;
            }

            void DoAction(int32 action)
            {
                is_at_the_stonemothers_call = true;
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                Talk(0);
                events.ScheduleEvent(EVENT_SAY_2, 4 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_3, 15 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_4, 21 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_5, 42 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_6, 55 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_7, 60 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_8, 75 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_9, 82 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_10, 93 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_END, 101 * IN_MILLISECONDS);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_SAY_2:
                        Talk(1);
                        break;
                    case EVENT_SAY_3:
                        Talk(2);
                        break;
                    case EVENT_SAY_4:
                        Talk(3);
                        break;
                    case EVENT_SAY_5:
                        Talk(4);
                        break;
                    case EVENT_SAY_6:
                        Talk(5);
                        break;
                    case EVENT_SAY_7:
                        Talk(6);
                        break;
                    case EVENT_SAY_8:
                        Talk(7);
                        break;
                    case EVENT_SAY_9:
                        Talk(8);
                        break;
                    case EVENT_SAY_10:
                        Talk(9);
                        break;
                    case EVENT_END:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                }
            }
        };
};

class npc_deepholm_torunskar_theazane : public CreatureScript
{
    public:
        npc_deepholm_torunskar_theazane() : CreatureScript("npc_deepholm_torunskar_theazane") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            enum Events
            {
                EVENT_MOVE = 1,
                EVENT_SAY_1 = 2,
                EVENT_SAY_2 = 3,
                EVENT_SAY_3 = 4,
                EVENT_MOVE_2 = 5,
                EVENT_CAST = 6,
                EVENT_UPDATE_PLAYER = 7,
            };

            EventMap events;

            void Reset()
            {
                me->GetMotionMaster()->MoveSplinePath(1);
                events.ScheduleEvent(EVENT_MOVE, me->GetSplineDuration());
                events.ScheduleEvent(EVENT_SAY_1, 20 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_2, 37 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAY_3, 76 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_CAST, 91 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_MOVE_2, 93 * IN_MILLISECONDS);
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);
                
                switch (events.ExecuteEvent())
                {
                    case EVENT_MOVE:
                        me->GetMotionMaster()->MoveSplinePath(2);
                        break;
                    case EVENT_SAY_1:
                        Talk(0);
                        break;
                    case EVENT_SAY_2:
                        Talk(1);
                        break;
                    case EVENT_SAY_3:
                        Talk(2);
                        break;
                    case EVENT_CAST:
                        DoCast(82453); //Quest kill credit
                        break;
                    case EVENT_MOVE_2:
                        me->GetMotionMaster()->MoveSplinePath(3);
                        events.ScheduleEvent(EVENT_UPDATE_PLAYER, me->GetSplineDuration());
                        break;
                    case EVENT_UPDATE_PLAYER:
                    {
                        std::list<Player*> plrs;
                        me->GetPlayerListInGrid(plrs, 50.f);

                        for (auto player : plrs)
                        {
                            if (player->GetQuestStatus(QUEST_AUDIENCE) == QUEST_STATUS_COMPLETE)
                            {
                                player->CastSpell(player, 84712);
                                player->CastSpell(player, 84035);
                                player->CastSpell(player, 84019);
                                player->CastSpell(player, 83936);
                            }
                        }
                        me->DespawnOrUnsummon(1);
                    }
                        break;
                }
            }
        };
};

class npc_deepholm_rallying_shaman : public CreatureScript
{
    public:
        npc_deepholm_rallying_shaman() : CreatureScript("npc_deepholm_rallying_shaman") { }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
        {
            creature->SetUInt32Value(UNIT_NPC_EMOTESTATE, 378);
            creature->AI()->Talk(0);
            creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            //creature->m_Events.AddEvent(new DelayEventDoAction(creature, 1), creature->m_Events.CalculateTime(3000));
            player->KilledMonsterCredit(44133);
            creature->DespawnOrUnsummon(5000);

            player->CLOSE_GOSSIP_MENU();

            return true;
        }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
        };
};

class npc_deepholm_zoltrik_drakebane : public CreatureScript
{
public:
    npc_deepholm_zoltrik_drakebane() : CreatureScript("npc_deepholm_zoltrik_drakebane") {}

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

        enum Enums
        {
            SPELL_SHOOT = 84837,
            SPELL_CHOKING_SMOKE_BOMBS = 86816,

            CHOKING_SMOKE_BOMBS = 1
        };

        EventMap events;

        void Reset()
        {
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(CHOKING_SMOKE_BOMBS, 2 * IN_MILLISECONDS);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (events.ExecuteEvent() == CHOKING_SMOKE_BOMBS)
            {
                DoCastVictim(SPELL_CHOKING_SMOKE_BOMBS);
                events.ScheduleEvent(CHOKING_SMOKE_BOMBS, 15 * IN_MILLISECONDS);
            }

            float dist = me->GetDistance2d(me->GetVictim());
            if (dist >= 5 && 30 >= dist)
            {
                me->StopMoving();
                DoSpellAttackIfReady(SPELL_SHOOT);
            }
            else
            {
                DoMeleeAttackIfReady();
            }
        }
    };
};

class npc_deepholm_camera_bunny : public CreatureScript
{
    public:
        npc_deepholm_camera_bunny() : CreatureScript("npc_deepholm_camera_bunny") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum Enums
            {
                EVENT_CAST_PHASE_TIMER = 1,
                EVENT_CAST_CHANNELING = 2,
                EVENT_START_MOVE = 3,
                EVENT_EJECT_AND_TELEPORT = 4,
                EVENT_USE_GO = 5,

                SPELL_FLY = 87944,
                SPELL_CHANNELED_BEAM = 82557,
                SPELL_PHASE_SHIFT_TIMER = 87944,

                NPC_BUNNY = 44846,
                GO_FRAGMENTS = 204577,
            };

            EventMap events;
    
            void Reset()
            {
                events.Reset();
                if (Unit* owner = me->GetCharmerOrOwner())
                {
                    DoCast(me, SPELL_FLY);

                    if (Creature* bunny = me->FindNearestCreature(NPC_BUNNY, 100.f))
                    {
                        me->SetFacingToObject(bunny);
                    }

                    events.ScheduleEvent(EVENT_CAST_PHASE_TIMER, 1000);
                    events.ScheduleEvent(EVENT_CAST_CHANNELING, 2000);
                    events.ScheduleEvent(EVENT_START_MOVE, 5000);
                    events.ScheduleEvent(EVENT_USE_GO, 8000);
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_CAST_PHASE_TIMER:
                        if (Unit* owner = me->GetCharmerOrOwner())
                        {
                            DoCast(owner, SPELL_PHASE_SHIFT_TIMER);
                        }
                        break;
                    case EVENT_CAST_CHANNELING:
                        if (Creature* bunny = me->FindNearestCreature(NPC_BUNNY, 100.f))
                        {
                            DoCast(bunny, SPELL_CHANNELED_BEAM);
                        }
                        break;
                    case EVENT_START_MOVE:
                        me->GetMotionMaster()->MoveSplinePath(1);
                        events.ScheduleEvent(EVENT_EJECT_AND_TELEPORT, me->GetSplineDuration());
                        break;
                    case EVENT_EJECT_AND_TELEPORT:
                        me->GetVehicleKit()->RemoveAllPassengers();
                        if (Unit* owner = me->GetCharmerOrOwner())
                        {
                            Position tpos = { 999.052f, 535.096f, -49.3348f };
                            owner->NearTeleportTo(tpos);
                            owner->ToPlayer()->GetPhaseMgr().SetCustomPhase(32);
                        }
                        me->DespawnOrUnsummon(1000);
                        break;
                    case EVENT_USE_GO:
                        if (GameObject* fragments = me->FindNearestGameObject(GO_FRAGMENTS, 100.f))
                        {
                            fragments->Use(me);
                        }
                        break;
                }
            }
        };
};

class npc_deepholm_boom_crystalbunny : public CreatureScript
{
    public:
        npc_deepholm_boom_crystalbunny() : CreatureScript("npc_deepholm_boom_crystalbunny") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            enum Enums
            {
                EVENT_TICK_1 = 1,
                EVENT_TICK_2 = 2,
                EVENT_TICK_3 = 3,
                EVENT_BOOM = 4,

                SPELL_TICK = 92825,
                SPELL_BOOM = 92789
            };

            EventMap events;

            void Reset()
            {
                events.Reset();

                events.ScheduleEvent(EVENT_TICK_1, 1 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_TICK_2, 2 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_TICK_3, 3 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_BOOM, 3.5 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_TICK_1:
                    case EVENT_TICK_2:
                    case EVENT_TICK_3:
                        DoCast(SPELL_TICK);
                        break;
                    case EVENT_BOOM:
                        DoCast(SPELL_BOOM);
                        me->DespawnOrUnsummon(1000);
                        break;
                }
            }
        };
};

class npc_deepholm_daily_pebble : public CreatureScript
{
    public:
        npc_deepholm_daily_pebble() : CreatureScript("npc_deepholm_daily_pebble") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            uint32 checkTimer;

            void Reset()
            {
                checkTimer = 1000;
            }
    
            void UpdateAI(uint32 diff)
            {
                if (checkTimer < diff)
                {
                    TC_LOG_INFO("server", "pebble area is %d", me->GetAreaId());
                    if (me->GetAreaId() != 5293 && me->GetAreaId() != 5297)
                    {
                        if (Unit* owner = me->GetCharmerOrOwner())
                        {
                            DoCast(92936);
                            me->GetMotionMaster()->MoveRandom(20.f);
                            me->DespawnOrUnsummon(5000);
                        }
                    }
                    checkTimer = 1000;
                }
                checkTimer -= diff;
                ScriptedAI::UpdateAI(diff);
            }
        };
};

void AddSC_deepholm()
{
    new zone_deepholm();

    new npc_deepholm_energized_geode();
    new npc_deepholm_lodestone_elemental();
    new npc_deepholm_slain_crew_member("npc_deepholm_slain_crew_member_hostile", 79658);
    new npc_deepholm_slain_crew_member("npc_deepholm_slain_crew_member_friendly", 94879);
    new npc_deepholm_slain_crew_member_spirit();
    new npc_deepholm_twilight_saboteur();
    new npc_deepholm_first_mate_moody();
    new npc_deepholm_mornorokk_the_hateful();
    new npc_deepholm_stormbeak_interrogation();
    new npc_deepholm_enslaved_miner();
    new npc_deepholm_quicksilver_submersion_camera();
    new npc_deepholm_maziel();
    new npc_deepholm_stonescale_matriarch();
    new npc_deepholm_stonescale_drake();
    new npc_deepholm_twilight_dragonstalker();
    new npc_deepholm_earthcaller_yevaa();
    new npc_deepholm_abyssion();
    new npc_deepholm_stormcaller_mylra_at_abyssion();
    new npc_deepholm_earthen_ring_shaman_at_abyssion();
    new npc_deepholm_magmatooth();
    new npc_deepholm_goldmines_fire_totem();
    new npc_deepholm_initiate_goldmine();
    new npc_deepholm_flint_oremantle_follower();
    new npc_deepholm_emerald_colossus();
    new npc_deepholm_slate_quicksand();
    new npc_deepholm_one_with_the_ground_ritual();
    new npc_deepholm_avalanchion();
    new npc_deepholm_jade_rager();
    new npc_deepholm_twilight_centurion();
    new npc_deepholm_twilight_binder();
    new npc_deepholm_stone_trogg_ambusher();
    new npc_deepholm_stonehearth_defender();
    new npc_deepholm_stonefathers_banner();
    new npc_deepholm_stone_trogg_digger();
    new npc_deepholm_earthen_geomancer();
    new npc_deepholm_earthen_geomancer_sealing("npc_deepholm_earthen_geomancer_sealing_armory", ID_GEOMANCER_AT_ARMORY);
    new npc_deepholm_earthen_geomancer_sealing("npc_deepholm_earthen_geomancer_sealing_inn", ID_GEOMANCER_AT_INN);
    new npc_deepholm_earthen_geomancer_sealing("npc_deepholm_earthen_geomancer_sealing_barracks", ID_GEOMANCER_AT_BARRACKS);
    new npc_deepholm_earthen_geomancer_sealing("npc_deepholm_earthen_geomancer_sealing_shrine", ID_GEOMANCER_AT_SHRINE);
    new npc_deepholm_stone_trogg_berserker();
    new npc_deepholm_stone_trogg_geomancer();
    new npc_deepholm_needlerock_rider();
    new npc_deepholm_earthen_champion();
    new npc_deepholm_injured_earthen();
    new npc_deepholm_war_construct();
    new npc_deepholm_peak_grindstone();
    new npc_deepholm_earthen_catapult_close_escort();
    new npc_deepholm_pyrium_lodestone();
    new npc_deepholm_flint_oremantle_at_needlerock_slag();
    new npc_deepholm_earthen_catapult();
    new npc_deepholm_deactivated_war_construct();
    new npc_deepholm_slate_quicksand_at_needlerock_chasm();
    new npc_deepholm_war_guardian();
    new npc_deepholm_eatrhcaller_torunskar();
    new npc_deepholm_air_elemental();
    new npc_deepholm_irestone_rumbler();
    new npc_deepholm_servant_of_therazane();
    new npc_deepholm_crumbling_defence();
    new npc_deepholm_boden_the_imposing();
    new npc_deepholm_dragul_giantbutcher();
    new npc_deepholm_rockling();
    new npc_deepholm_rock_chains_bunny();
    new npc_deepholm_colossal_gyreworm();
    new npc_deepholm_son_of_kor();
    new npc_deepholm_kor_the_immovable();
    new npc_deepholm_peeble();
    new npc_deepholm_crystal_gorger();
    new npc_deepholm_stone_drake();
    new npc_deepholm_terrath_the_steady();
    new npc_deepholm_boulder_platform();
    new npc_opalescent_guardian();
    new npc_deepholm_aeosera();
    new npc_deepholm_doomshrooms();
    new npc_deepholm_lorvarius_gorsik();
    new npc_deepholm_whirly_wind();
    new npc_deepholm_trogg_attackers();
    new npc_deepholm_giant_mushrom();
    new npc_deepholm_stonefather_oremantle();
    new npc_deepholm_flint_oremantle();
    new npc_deepholm_bouldergut();
    new npc_deepholm_maruut();
    new npc_deepholm_verlok_pillartumbler();
    new npc_deepholm_earthmender_norsala();
    new npc_deepholm_glop();
    new npc_deepholm_boombshroom();
    new npc_deepholm_therazane_mother();
    new npc_deepholm_torunskar_theazane();
    new npc_deepholm_rallying_shaman();
    new npc_deepholm_zoltrik_drakebane();
    new npc_deepholm_camera_bunny();
    new npc_deepholm_boom_crystalbunny();
    new npc_deepholm_daily_pebble();

    new go_deepholm_spool_of_rope();
    new go_deepholm_trogg_crate();
    new go_deepholm_sealing_the_way_rockslide();

    new at_deepholm_quicksilver();
    new at_deepholm_temple_of_earth();
    new at_deepholm_needlerock_slag();
    new at_deepholm_violent_gale();

    new spell_deepholm_gunship_down_announcing_trigger();
    new spell_deepholm_energy_capture();
    new spell_deepholm_despawn_event_creature();
    new spell_deepholm_mercurial_absorption();
    new spell_deepholm_mercury_rain();
    new spell_deepholm_carve_meat();
    new spell_deepholm_send_event();
    new spell_deepholm_disrupt_gate();
    new spell_deepholm_rush_of_flame();
    new spell_deepholm_explosive_bonding_compound();
    new spell_deepholm_the_axe_of_earthly_sundering();
    new spell_deepholm_stonefathers_boon();
    new spell_deepholm_stonefathers_banner();
    new spell_deepholm_rockslide_reagent();
    new spell_deepholm_earthen_catapult_fx_master();
    new spell_elementium_grapple_line_beam();
    new spell_consumption_ride_vehicle();
    new spell_deepholm_consuption_aura();
    new spell_deepholm_shale_flurry();
    new spell_deepholm_set_therazane_neutral();
    new spell_deepholm_jaspertip_acid();
    new spell_deepholm_summon_pebble();
    new spell_deepholm_petrifying_gaze();
    new spell_deepholm_81632_targets();
}

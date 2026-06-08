#include "ScriptMgr.h"
#include "Player.h"
#include "DatabaseEnv.h"
#include "ObjectMgr.h"

class HunterScript : public PlayerScript
{
    enum
    {
        PET_CREATE_SPELL_ID   = 13481,
        PET_START_LEVEL       = 1,
        PET_START_EXPERIENCE  = 0,
        PET_START_REACT_STATE = 0,
        PET_START_MANA        = 0
    };

    struct PetInfo
    {
        typedef std::pair<uint8, uint32> ActionBarItem;

        uint32 entry;
        uint32 model;
        std::string name;
        uint32 health;
        ActionBarItem actionBar[ACTION_BAR_INDEX_END];

        PetInfo(uint32 newEntry, uint32 newModel, char const *newName,
                uint32 newHealth, uint32 spellId)
            : entry(newEntry), model(newModel), name(newName), health(newHealth)
        {
            actionBar[0] = ActionBarItem(ACT_COMMAND, 2);
            actionBar[1] = ActionBarItem(ACT_COMMAND, 1);
            actionBar[2] = ActionBarItem(ACT_COMMAND, 0);
            actionBar[3] = ActionBarItem(ACT_DISABLED, 2649);
            actionBar[4] = ActionBarItem(ACT_DISABLED, spellId);
            actionBar[5] = ActionBarItem(ACT_PASSIVE, 0);
            actionBar[6] = ActionBarItem(ACT_PASSIVE, 0);
            actionBar[7] = ActionBarItem(ACT_REACTION, REACT_ASSIST);
            actionBar[8] = ActionBarItem(ACT_REACTION, 1);
            actionBar[9] = ActionBarItem(ACT_REACTION, 0);
        }
    };

    typedef std::unordered_map<uint8, PetInfo> PetInfoMap;

public:
    HunterScript()
        : PlayerScript("HunterScript")
    { }

    void OnCreate(Player* player)
    {
        if (player->getClass() != CLASS_HUNTER)
            return;

        PetInfoMap petInfoMap;

        petInfoMap.insert(PetInfoMap::value_type(RACE_HUMAN, PetInfo(42717, 903, "Wolf", 192, 17253)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_DWARF, PetInfo(42713, 822, "Bear", 212, 16827)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_ORC, PetInfo(42719, 744, "Boar", 212, 17253)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_NIGHTELF, PetInfo(42718, 17090, "Cat", 192, 16827)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_UNDEAD_PLAYER, PetInfo(51107, 368, "Spider", 202, 17253)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_TAUREN, PetInfo(42720, 29057, "Tallstrider", 192, 16827)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_TROLL, PetInfo(42721, 23518, "Raptor", 192, 16827)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_GOBLIN, PetInfo(42715, 27692, "Crab", 212, 16827)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_BLOODELF, PetInfo(42710, 23515, "Dragonhawk", 202, 17253)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_DRAENEI, PetInfo(42712, 29056, "Moth", 192, 49966)));
        petInfoMap.insert(PetInfoMap::value_type(RACE_WORGEN, PetInfo(42722, 30221, "Dog", 192, 17253)));

        PetInfoMap::const_iterator petInfoItr = petInfoMap.find(player->getRace());
        if (petInfoItr == petInfoMap.end())
            return;

        PetInfo const &petInfo = petInfoItr->second;
        uint32 petId = sObjectMgr->GeneratePetNumber();

        SQLTransaction trans = CharacterDatabase.BeginTransaction();

        PreparedStatement *stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_PET_INFO);
        stmt->setUInt32(0, petId);
        stmt->setUInt32(1, player->GetGUID().GetCounter());
        stmt->setUInt32(2, petInfo.entry);
        stmt->setUInt32(3, petInfo.model);
        stmt->setUInt32(4, PET_CREATE_SPELL_ID);
        stmt->setUInt8(5, HUNTER_PET);
        stmt->setUInt8(6, PET_START_LEVEL);
        stmt->setUInt32(7, PET_START_EXPERIENCE);
        stmt->setUInt8(8, PET_START_REACT_STATE);
        stmt->setString(9, petInfo.name);
        stmt->setBool(10, false);
        stmt->setUInt32(11, petInfo.health);
        stmt->setUInt32(12, PET_START_MANA);
        stmt->setUInt32(13, static_cast<uint32>(time(NULL)));

        trans->Append(stmt);

        for (uint8 i = ACTION_BAR_INDEX_START; i != ACTION_BAR_INDEX_END; ++i)
        {
            stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_PET_ACTION_BAR);
            stmt->setUInt32(0, petId);
            stmt->setUInt8(1, i);
            stmt->setUInt8(2, petInfo.actionBar[i].first);
            stmt->setUInt32(3, petInfo.actionBar[i].second);

            trans->Append(stmt);
        }

        stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_CURRENT_PET_ID);
        stmt->setUInt32(0, player->GetGUID().GetCounter());
        stmt->setUInt32(1, petId);

        trans->Append(stmt);

        stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_PET_SLOT);
        stmt->setUInt32(0, petId);
        stmt->setUInt8(1, PET_SLOT_ACTIVE_FIRST);

        trans->Append(stmt);

        CharacterDatabase.CommitTransaction(trans);
    }
};

void AddSC_player_scripts()
{
    new HunterScript();
}

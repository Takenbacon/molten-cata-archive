#include "ScriptPCH.h"
#include "Pet.h"
#include "Formulas.h"

static const uint32 TameablePetsSize = 18; // -1 when accessing array ;)

static const uint32 TameablePets[] = {
    32517,
    48440,
    35189,
    11671,
    47676,
    2233,
    50159,
    37090,
    18128,
    33776,
    4414,
    4825,
    43339,
    22123,
    50815,
    25489,
    49822,
    8301
};

static const char* TameablePetsNames[] = {
    "Spirit Beast - Leopard",
    "Monkey",
    "Spirit Beast - Wolf",
    "Core Hound",
    "Fox",
    "Crab",
    "Cat - Lion",
    "Raptor",
    "Sporebat",
    "Spirit Beast - Tiger",
    "Spider",
    "Turtle",
    "Basilisk",
    "Ravager",
    "Cat - Tiger",
    "Rhino",
    "Shale Spider",
    "Scorpion",
};

class npc_beastmaster : public CreatureScript
{
public:
    npc_beastmaster() : CreatureScript("npc_beastmaster") { }

    void CreatePet(Player* player, Creature* m_creature, uint32 entry) {

        if (player->GetPet())
        {
            player->GetSession()->SendNotification("You already control a summoned creature");
            player->PlayerTalkClass->SendCloseGossip();
            return;
        }

        int8 newPetSlot = player->GetSlotForNewPet();
        if (newPetSlot == -1)
        {
            player->GetSession()->SendNotification("You have too many pets");
            player->PlayerTalkClass->SendCloseGossip();
            return;
        }

        Creature* creatureTarget = m_creature->SummonCreature(entry, player->GetPositionX(), player->GetPositionY()+2, player->GetPositionZ(),
                                                              player->GetOrientation(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 500);
        if (!creatureTarget)
            return;

        Pet* pet = player->CreateTamedPetFrom(creatureTarget, 0);
        if (!pet)
            return;

        creatureTarget->setDeathState(JUST_DIED);
        creatureTarget->RemoveCorpse();
        creatureTarget->SetHealth(0);

        // place pet before player
        float x, y, z;
        player->GetClosePoint(x, y, z, creatureTarget->GetObjectSize(), CONTACT_DISTANCE);
        pet->Relocate(x, y, z, M_PI-player->GetOrientation());

        // set pet to defensive mode by default (some classes can't control controlled pets in fact).
        pet->SetReactState(REACT_DEFENSIVE);

        // calculate proper level
        uint8 level = (creatureTarget->getLevel() < (player->getLevel() - 5)) ? (player->getLevel() - 5) : creatureTarget->getLevel();

        // prepare visual effect for levelup
        pet->SetUInt32Value(UNIT_FIELD_LEVEL, level - 1);

        // add to world
        pet->GetMap()->AddToMap(pet->ToCreature());

        // visual effect for levelup
        pet->SetUInt32Value(UNIT_FIELD_LEVEL, level);

        // caster has pet now
        player->SetMinion(pet, true);

        SQLTransaction trans = CharacterDatabase.BeginTransaction();

        pet->SavePetToDB(true, trans);
        pet->AssignToSlot(static_cast<uint8>(newPetSlot), trans);

        // Direct commit as SetCurrentPetId requires pet being present in DB
        CharacterDatabase.DirectCommitTransaction(trans);

        player->PetSpellInitialize();
        player->SetCurrentPetId(pet->GetCharmInfo()->GetPetNumber());

        player->PlayerTalkClass->SendCloseGossip();
    }

    bool OnGossipHello(Player* player, Creature* _Creature)
    {
        if (player->getClass() != CLASS_HUNTER)
        {
            player->GetSession()->SendNotification("You are not a hunter!");
            return true;
        }

        player->ADD_GOSSIP_ITEM(4, "Get new pet", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->ADD_GOSSIP_ITEM(2, "I'd like to stable my pet here", GOSSIP_SENDER_MAIN, GOSSIP_OPTION_STABLEPET);
        player->SEND_GOSSIP_MENU(1, _Creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* _Creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();

        if (action == GOSSIP_ACTION_INFO_DEF + 100)
        {
            OnGossipHello(player, _Creature);
            return true;
        }
        else if (action == GOSSIP_OPTION_STABLEPET)
        {
            player->GetSession()->SendPetList(_Creature->GetGUID());
            return true;
        }
        else if (action >= GOSSIP_ACTION_INFO_DEF + 1 && action <= GOSSIP_ACTION_INFO_DEF + 39) // Limit to 4 pages atm (can't use 50 or above) 39 + 10 = 49
        {
            uint32 i = 0 + action - GOSSIP_ACTION_INFO_DEF - 1;
            uint32 count = 0;
            for (i; i < TameablePetsSize; i++)
            {
                if (count == action - GOSSIP_ACTION_INFO_DEF - 1 + 10)
                {
                    player->ADD_GOSSIP_ITEM(4, "Next page >>", GOSSIP_SENDER_MAIN, action + count);
                    break;
                }

                CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(TameablePets[i]);
                if (!cInfo)
                    continue;

                if (cInfo->IsExotic() && !player->CanTameExoticPets())
                    continue;

                std::stringstream creatureName;
                if (cInfo->IsExotic())
                    creatureName << "[Exotic] " << TameablePetsNames[i];
                else
                    creatureName << TameablePetsNames[i];

                player->ADD_GOSSIP_ITEM(6, creatureName.str().c_str(), GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 50 + i);
                ++count;
            }
            uint32 previousPage = std::max((uint32)GOSSIP_ACTION_INFO_DEF + 1, (uint32)action - count);
            if (action > GOSSIP_ACTION_INFO_DEF + 1)
                player->ADD_GOSSIP_ITEM(4, "<< Previous page", GOSSIP_SENDER_MAIN, previousPage);
            player->SEND_GOSSIP_MENU(1, _Creature->GetGUID());
        }
        else if (action >= GOSSIP_ACTION_INFO_DEF + 50 && action <= GOSSIP_ACTION_INFO_DEF + 50 + TameablePetsSize - 1) // Handle pets
        {
            uint32 petEntry = TameablePets[action - GOSSIP_ACTION_INFO_DEF - 50];
            CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(petEntry);
            if (!cInfo)
                return true;

            if (cInfo->IsExotic() && !player->CanTameExoticPets())
                return true; // Player tried to tame an exotic pet while unable to.

            CreatePet(player, _Creature, petEntry);
        }
        return true;
    }

};

void AddSC_npc_beastmaster()
{
    new npc_beastmaster();
}


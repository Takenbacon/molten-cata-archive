#include "npc_teleporter.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "Creature.h"
#include "Chat.h"
#include "ArraySize.h"

#include <algorithm>
#include <string>

namespace {
    // Teleport Location Structure
    struct TeleportLocation
    {
        uint32 map; // Map ID
        float posx; // Position X
        float posy; // Position Y
        float posz; // Position Z
        float poso; // Orientation
    };

    // Location Coords
    TeleportLocation travelCity[] =
    {   // Horde Cities
        { 1, 1581.00f, -4409.00f, 16.30f, 2.72f },        // 0 -> Orgrimmar

        // Alliance Cities
        { 0, -9000.0f, 483.0f, 97.0f, 0.67f },            // 1 -> Stormwind City
    };
    TeleportLocation travelPVP[] =
    {
        // PvP Travel Horde
        {0, -13539.644531f, 85.802834f, 28.728601f, 0.017654f},            // 0 -> Gurubashi [H]
        {1, -3644.058350f, 1092.957275f, 172.040924f, 3.134361f},        // 1 -> Dire Maul Arena [H]
        {0, -9298.084961f, 508.720795f, 80.465569f, 5.231081f},            // 2 -> Stormwind City Raid [H]
        {0, -5162.809082f, -872.166809f, 507.178802f, 0.872077f},        // 3 -> Ironforge Raid [H]
        {1, 9924.938477f, 2046.368774f, 1336.274414f, 1.091635f},        // 4 -> Darnassus Raid [H]
        {530, -3873.686035f, -11836.560547f, 5.010812f, 3.896366f},        // 5 -> The Exodar Raid [H]
        {530, 2991.105713f, 6015.670410f, -8.691416f, 2.754436f},        // 6 -> Circle Of Blood [H]
        {530, -2100.741455f, 6742.125977f, -2.800647f, 5.454737f},        // 7 -> The Ring Of Trials [H]
        {571, 5026.607422f, 3675.916016f, 362.643372f, 4.260478f},        // 8 -> Wintergrasp [H]

        // PvP Travel Alliance
        {0, -13248.459961f, -82.886223f, 19.811010f, 1.553115f},        // 9 -> Gurubashi [A]
        {1, -3858.127930f, 1094.487183f, 172.038940f, 6.279881f},        // 10 -> Dire Maul Arena [A]
        {1, 1262.646851f, -4111.083008f, 27.059034f, 4.932321f},        // 11 -> Ogrimmar Raid [A]
        {0, 1804.898193f, 194.912460f, 70.399727f, 1.570292f},            // 12 -> Undercity Raid [A]
        {1, -1452.919434f, 242.737000f, -0.669047f, 5.403522f},            // 13 -> Thunder Bluff Raid [A]
        {530, 9324.250000f, -7481.621094f, 28.800985f, 1.311335f},        // 14 -> Silvermoon City Raid [A]
        {530, 2891.425049f, 6057.363770f, -10.338313f, 5.907794f},        // 15 -> Circle Of Blood [A]
        {530, -1973.967285f, 6552.534180f, 11.581879f, 2.345335f},        // 16 -> The Ring Of Trials [A]
        {571, 5096.616211f, 2180.867432f, 365.603516f, 0.873054f},        // 17 -> Wintergrasp [A]
        {1, 6530.823242f, -4110.421387f, 662.711548f, 3.382828f},           // 18 -> Lake Kel'Theril
        {0, -6746.028320f, -4128.673828f, 263.893707f, 1.832530f},          // 19 -> Lethlor Ravine
        {0, -865.596375f, -951.985718f, 32.830257f, 3.815232f},             // 20 -> Nethander Stead
    };
/*
    // Profession IDs
    uint32 professionID[] =
    {
        SKILL_ALCHEMY,
        SKILL_BLACKSMITHING,
        SKILL_ENCHANTING,
        SKILL_ENGINEERING,
        SKILL_HERBALISM,
        SKILL_INSCRIPTION,
        SKILL_JEWELCRAFTING,
        SKILL_LEATHERWORKING,
        SKILL_MINING,
        SKILL_SKINNING,
        SKILL_TAILORING,
        SKILL_COOKING,
        SKILL_FIRST_AID,
        SKILL_FISHING
    };
*/
    struct itemEnhancement
    {
        //itemEnhancement() : Id(0), name(""), reqSkill(0) { }

        uint32 Id;
        std::string name;
        uint32 reqSkill;
    };

    //typedef std::vector<itemEnhancement> enhList;

    const itemEnhancement weapon1H[] =
    {
        {74195, "Mending", 0},
        {74197, "Avalanche", 0},
        {74211, "Elemental Slayer", 0},
        {74223, "Hurricane", 0},
        {74225, "Heartsong", 0},
        {74242, "Power Torrent", 0},
        {74244, "Windwalk", 0},
        {74246, "Landslide", 0}
    };

    const itemEnhancement weapon2H[] =
    {
        {95471, "Mighty Agility", 0}
    };

    const itemEnhancement bracers[] =
    {
        {74193, "Speed", 0},
        {74201, "Critical Strike", 0},
        {74229, "Superior Dodge", 0},
        {74232, "Precision", 0},
        {74237, "Exceptional Spirit", 0},
        {74239, "Greater Expertise", 0},
        {74248, "Greater Critical Strike", 0},
        {74256, "Greater Speed", 0},
        {96261, "Major Strength", 0},
        {96262, "Mighty Intellect", 0},
        {96264, "Agility", 0},
        {85008, "Draconic Embossment - Agility", SKILL_LEATHERWORKING},
        {85010, "Draconic Embossment - Intellect", SKILL_LEATHERWORKING},
        {85007, "Draconic Embossment - Stamina", SKILL_LEATHERWORKING},
        {85009, "Draconic Embossment - Strength", SKILL_LEATHERWORKING}
    };

    const itemEnhancement chest[] =
    {
        {74191, "Mighty Stats", 0},
        {74200, "Stamina", 0},
        {74214, "Mighty Resilience", 0},
        {74231, "Exceptional Spirit", 0},
        {74250, "Peerless Stats", 0},
        {74251, "Greater Stamina", 0}
    };

    const itemEnhancement cloak[] =
    {
        {74192, "Greater Spell Piercing", 0},
        {74202, "Intellect", 0},
        {74230, "Critical Strike", 0},
        {74234, "Protection", 0},
        {74240, "Greater Intellect", 0},
        {74247, "Greater Critical Strike", 0},
        {75178, "Swordguard Embroidery", SKILL_TAILORING},
        {75172, "Lightweave Embroidery", SKILL_TAILORING},
        {75175, "Darkglow Embroidery", SKILL_TAILORING},
        {55002, "Flexweave Underlay", SKILL_ENGINEERING},
    };

    const itemEnhancement feet[] =
    {
        {74189, "Earthen Vitality", 0},
        {74199, "Haste", 0},
        {74213, "Major Agility", 0},
        {74236, "Precision", 0},
        {74238, "Mastery", 0},
        {74252, "Assassin's Step", 0},
        {74253, "Lavawalker", 0}
    };

    const itemEnhancement gloves[] =
    {
        {74132, "Mastery", 0},
        {74198, "Haste", 0},
        {74212, "Exceptional Strength", 0},
        {74220, "Greater Expertise", 0},
        {74254, "Mighty Strength", 0},
        {74255, "Greater Mastery", 0},
        {82201, "Z50 Mana Gulper", SKILL_ENGINEERING},
        {82200, "Spinal Healing Injector", SKILL_ENGINEERING},
        {82175, "Synapse Springs", SKILL_ENGINEERING},
        {82180, "Tazik Shocker", SKILL_ENGINEERING},
        {82177, "Quickflip Deflection Plates", SKILL_ENGINEERING}
    };

    const itemEnhancement waist[] =
    {
        {76168, "Ebonsteel Belt Buckle", 0},
        {84425, "Cardboard Assassin", SKILL_ENGINEERING},
        {84427, "Grounded Plasma Shield", SKILL_ENGINEERING},
        {84424, "Invisibility Field", SKILL_ENGINEERING},
        {55016, "Nitro Boosts", SKILL_ENGINEERING}
    };

    const itemEnhancement head[] =
    {
        {96245, "Arcanum of Vicious Intellect", 0},
        {96246, "Arcanum of Vicious Agility", 0},
        {96247, "Arcanum of Vicious Strength", 0},
        {86931, "Arcanum of the Earthern Ring", 0},
        {86932, "Arcanum of Hyjal", 0},
        {86933, "Arcanum of the Highlands", 0},
        {86934, "Arcanum of Ramkahen", 0}
    };

    const itemEnhancement legs[] =
    {
        {78172, "Charscale Leg Armor", 0},
        {78171, "Dragonscale Leg Armor", 0},
        {75152, "Powerful Enchanted Spellthread", 0},
        {75150, "Powerful Ghostly Spellthread", 0}
    };

    const itemEnhancement offhand[] =
    {
        {74207, "Protection", 0},
        {74226, "Mastery", 0},
        {74235, "Superior Intellect", 0}
    };

    const itemEnhancement rings[] =
    {
        {74216, "Enchant Ring - Agility", 0},
        {74218, "Enchant Ring - Greater Stamina", 0},
        {74217, "Enchant Ring - Intellect", 0},
        {74215, "Enchant Ring - Strength", 0},
    };

    const itemEnhancement shoulders[] =
    {
        {86854, "Greater Inscription of Unbreakable Quartz", 0},
        {86899, "Greater Inscription of Charged Lodestone", 0},
        {86901, "Greater Inscription of Jagged Stone", 0},
        {86907, "Greater Inscription of Shattered Crystal", 0},
        {96249, "Greater Inscription of Vicious Intellect", 0},
        {96250, "Greater Inscription of Vicious Strength", 0},
        {96251, "Greater Inscription of Vicious Agility", 0},
        {86403, "Felfire Inscription", SKILL_INSCRIPTION},
        {86375, "Swiftsteel Inscription", SKILL_INSCRIPTION},
        {86401, "Lionsmane Inscription", SKILL_INSCRIPTION},
        {86402, "Inscription of the Earth Prince", SKILL_INSCRIPTION},
    };

    const itemEnhancement ranged[] =
    {
        //{99623, "Flintlocke's Woodchucker", 0},
        {81932, "Gnomish X-Ray Scope", 0},
        {81933, "R19 Threatfinder", 0}
    };

    struct SenderToItemEnchantment
    {
        PageSender sender;
        itemEnhancement const *enchants;
        size_t enchantsSize;
    };

    SenderToItemEnchantment const senderToItemEnchantmentMap[] =
    {
        { SEND_MAIN,    NULL,       0                       },
        { SEND_TRAVEL,  NULL,       0                       },
        { SEND_TE_CITY, NULL,       0                       },
        { SEND_TE_T_AZ, NULL,       0                       },
        { SEND_TE_T_OL, NULL,       0                       },
        { SEND_TE_T_NR, NULL,       0                       },
        { SEND_TE_D_AZ, NULL,       0                       },
        { SEND_TE_D_OL, NULL,       0                       },
        { SEND_TE_D_NR, NULL,       0                       },
        { SEND_TE_PVP,  NULL,       0                       },
        { SEND_TE_VEND, NULL,       0                       },
        { SEND_TRAIN,   NULL,       0                       },
        { SEND_PROF_PG, NULL,       0                       },
        { SEND_PROF,    NULL,       0                       },
        { SEND_ENCH_PG, NULL,       0                       },
        { SEND_ENCH_1H, weapon1H,   TC_ARRAY_SIZE(weapon1H) },
        { SEND_ENCH_2H, weapon2H,   TC_ARRAY_SIZE(weapon2H) },
        { SEND_ENCH_BR, bracers,    TC_ARRAY_SIZE(bracers)  },
        { SEND_ENCH_CH, chest,      TC_ARRAY_SIZE(chest)    },
        { SEND_ENCH_CL, cloak,      TC_ARRAY_SIZE(cloak)    },
        { SEND_ENCH_FT, feet,       TC_ARRAY_SIZE(feet)     },
        { SEND_ENCH_GL, gloves,     TC_ARRAY_SIZE(gloves)   },
        { SEND_ENCH_HE, head,       TC_ARRAY_SIZE(head)     },
        { SEND_ENCH_LG, legs,       TC_ARRAY_SIZE(legs)     },
        { SEND_ENCH_RN, rings,      TC_ARRAY_SIZE(rings)    },
        { SEND_ENCH_SH, offhand,    TC_ARRAY_SIZE(offhand)  },
        { SEND_ENCH_SO, shoulders,  TC_ARRAY_SIZE(shoulders)},
        { SEND_ENCH_WS, waist,      TC_ARRAY_SIZE(waist)    },
        { SEND_ENCH_RG, ranged,     TC_ARRAY_SIZE(ranged)   },
        { SEND_SUPPORT, NULL,       0                       }
    };

    void SendNotification(const char * text, Player * player)
    {
        WorldPacket data;
        ChatHandler::FillMessageData(&data, player->GetSession(), CHAT_MSG_RAID_BOSS_EMOTE, 0, "chan", player->GetGUID(), text, player);
        player->SendDirectMessage(&data);
    }

    char const * GetLinkColor(uint32 quality)
    {
        switch(quality)
        {
        case ITEM_QUALITY_UNCOMMON:
            return "|cff1eff00";
        case ITEM_QUALITY_RARE:
            return "|cff0070dd";
        case ITEM_QUALITY_EPIC:
            return "|cffa335ee";
        default:
            return "|cffffffff";
        }
    }

    void SendFakeTrainerList(Creature* trainer, const itemEnhancement * enchants, Player * player, uint32 size, uint32 menuId)
    {
        uint32 trainerType = 2;
        std::string name = "Greetings $N";

        WorldPacket data(SMSG_TRAINER_LIST, 8 + 4 + 4 + size * 38 + name.size() + 1);
        data << trainer->GetGUID();
        data << uint32(trainerType);
        data << menuId;

        data << uint32(size);

        for(uint32 i=0; i<size; ++i)
        {
            uint8 state = TRAINER_SPELL_GREEN;
            if(enchants[i].reqSkill && !player->HasSkill(enchants[i].reqSkill))
                state = TRAINER_SPELL_RED;

            data << enchants[i].Id;
            data << state;
            data << uint32(1);

            data << uint8(0);
            data << uint32(enchants[i].reqSkill);
            data << uint32(0);
            data << uint32(0); // Spell required 1
            data << uint32(0); // Spell required 2
            data << uint32(0); // Profession Dialog - always 0 on sniffs
            data << uint32(0); // Profession Button - always 0 on sniffs
        }

        data << name;

        player->SendDirectMessage(&data);
    }
} // namespace

class npc_teleporter_at : public CreatureScript
{
public:
    npc_teleporter_at() : CreatureScript("npc_teleporter_at") { }

    bool OnGossipHello(Player* player, Creature* _Creature)
    {
        if (player->IsInCombat())
        {
            player->CLOSE_GOSSIP_MENU();
            return false;
        }

        if (player->GetTeam() == HORDE)
            player->ADD_GOSSIP_ITEM(MI_WNG, "[Orgrimmar]",                              SEND_TE_CITY, 0);
        else if (player->GetTeam() == ALLIANCE)
            player->ADD_GOSSIP_ITEM(MI_WNG, "[Stormwind City]",                         SEND_TE_CITY, 1);

        player->ADD_GOSSIP_ITEM(MI_PVP, C_BLK"[PvP Areas]",                             SEND_MAIN, 2);
        player->ADD_GOSSIP_ITEM(MI_PVP, C_BLK"[Dueling Area]",                          SEND_TE_PVP, 18);
        player->ADD_GOSSIP_ITEM(MI_BOK, C_BLK"Make this place my home.",                SEND_MAIN, 3);
        player->ADD_GOSSIP_ITEM(MI_BOK, C_BLK"Maximize my skills.",                     SEND_MAIN, 4);
        player->ADD_GOSSIP_ITEM(MI_BOK, C_BLK"Reset my talents.",                       SEND_MAIN, 5);

        player->PlayerTalkClass->SendGossipMenu(1, _Creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* _Creature, uint32 sender, uint32 iAction)
    {
        player->PlayerTalkClass->ClearMenus();

        if (sender == SEND_TE_CITY || sender == SEND_TE_PVP)
        {
            const TeleportLocation *tele_to = (sender == SEND_TE_CITY) ? travelCity : travelPVP;
            player->PlayerTalkClass->SendCloseGossip();
            _Creature->CastSpell(player, SPELL_DISMOUNT, true);
            player->TeleportTo(tele_to[iAction].map, tele_to[iAction].posx, tele_to[iAction].posy, tele_to[iAction].posz, tele_to[iAction].poso);
            return true;
        }

        switch (iAction)
        {
        case 2:

            if (player->GetTeam() == HORDE)
            {
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Stormwind City Raid]",            SEND_TE_PVP, 2);
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Ironforge Raid]",                 SEND_TE_PVP, 3);
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Darnassus Raid]",                 SEND_TE_PVP, 4);
                player->ADD_GOSSIP_ITEM(MI_WNG, "[The Exodar Raid]",                SEND_TE_PVP, 5);
            }
            else if (player->GetTeam() == ALLIANCE)
            {
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Orgrimmar Raid]",                 SEND_TE_PVP, 11);
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Undercity Raid]",                 SEND_TE_PVP, 12);
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Thunder Bluff Raid]",             SEND_TE_PVP, 13);
                player->ADD_GOSSIP_ITEM(MI_WNG, "[Silvermoon City Raid]",           SEND_TE_PVP, 14);
            }

            player->ADD_GOSSIP_ITEM(MI_WNG, "[Gurubashi Arena]",                    SEND_TE_PVP, player->GetTeam() == HORDE ? 0 : 9);
            player->ADD_GOSSIP_ITEM(MI_WNG, "[Dire Maul Arena]",                    SEND_TE_PVP, player->GetTeam() == HORDE ? 1 : 10);
            player->ADD_GOSSIP_ITEM(MI_WNG, "[Circle Of Blood]",                    SEND_TE_PVP, player->GetTeam() == HORDE ? 6 : 15);
            player->ADD_GOSSIP_ITEM(MI_WNG, "[The Ring Of Trials]",                 SEND_TE_PVP, player->GetTeam() == HORDE ? 7 : 16);

            player->PlayerTalkClass->SendGossipMenu(1, _Creature->GetGUID());
            break;
        case 3:
            player->PlayerTalkClass->SendCloseGossip();
            player->SetBindPoint(_Creature->GetGUID());
            break;
        case 4:
            player->PlayerTalkClass->SendCloseGossip();
            player->UpdateSkillsToMaxSkillsForLevel();
            break;
        case 5:
            player->PlayerTalkClass->SendCloseGossip();
            player->ResetTalents(true);
            player->SendTalentsInfoData(false);
            break;
        }

        return true;
    }
};

class npc_paymaster : public CreatureScript
{
public:
    npc_paymaster() : CreatureScript("npc_paymaster") { }

    bool OnGossipHello(Player* player, Creature* _Creature)
    {
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'd like to receive some gold.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->PlayerTalkClass->SendGossipMenu(10811, _Creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*_Creature*/, uint32 /*sender*/, uint32 iAction)
    {
        if (iAction == GOSSIP_ACTION_INFO_DEF + 1)
            player->CastSpell(player, 46642, true);
        player->PlayerTalkClass->SendCloseGossip();

        return true;
    }
};

class npc_professions_at : public CreatureScript
{

    struct npc_professions_atAI : public ScriptedAI
    {
        npc_professions_atAI(Creature* creature) : ScriptedAI(creature)
        {
            buyerCheckTimer = 1000;
        }

        bool HasBuyCooldown(ObjectGuid guid)
        {
            return buyerMap.find(guid) != buyerMap.end();
        }

        void AddBuyer(ObjectGuid guid)
        {
            buyerMap[guid] = sWorld->GetGameTime() + 10;
        }

        void UpdateAI(uint32 diff)
        {
            if (buyerCheckTimer <= diff)
            {
                buyerCheckTimer = 1000;

                time_t curTime = sWorld->GetGameTime();

                for (auto itr = buyerMap.begin(); itr != buyerMap.end();)
                {
                    if (itr->second <= curTime)
                        itr = buyerMap.erase(itr);
                    else
                        ++itr;
                }

            } else buyerCheckTimer -= diff;
        }

    private:
        uint32 buyerCheckTimer;
        std::map<uint64, time_t> buyerMap;
    };

public:
    npc_professions_at() : CreatureScript("npc_professions_at") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_professions_atAI(creature);
    }

    void LearnProfessionHelper(Player* player, uint32 skillID)
    {
        uint32 classMask = player->getClassMask();

        for (uint32 i = 0; i < sSkillLineAbilityStore.GetNumRows(); ++i)
        {
            SkillLineAbilityEntry const* skillLine = sSkillLineAbilityStore.LookupEntry(i);
            if (!skillLine)
                continue;

            // Wrong skill
            if (skillLine->skillId != skillID)
                continue;

            // Not high rank
            if (skillLine->forward_spellid)
                continue;

            if(!skillLine->max_value || !skillLine->min_value)
                continue;

            // Skip racial skills
            if (skillLine->racemask != 0)
                continue;

            // Skip wrong class skills
            if (skillLine->classmask && (skillLine->classmask & classMask) == 0)
                continue;

            // All these skill line entries were added to DBC by mistake...
            if (i == 12416 || i == 12417 || i == 12419 || i == 12452 || i == 12453 ||
                i == 24065 || i == 24883)
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(skillLine->spellId);
            if (!spellInfo || !sSpellMgr->IsSpellValid(spellInfo, player, false))
                continue;

            player->learnSpell(skillLine->spellId, false, false);
        }
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->IsInCombat())
        {
            player->GetSession()->SendNotification("You are in combat.");
            player->PlayerTalkClass->SendCloseGossip();
            return true;
        }

        player->ADD_GOSSIP_ITEM(MI_WL1, C_BLK"[Learn Profession]",    SEND_PROF_PG, PG_PROF_L);
        player->ADD_GOSSIP_ITEM(MI_WL1, C_BLK"[Learn Secondary Profession]",                        SEND_PROF_PG, PG_SESK_L);

        player->PlayerTalkClass->SendGossipMenu(1, creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();

        if (sender == SEND_PROF_PG)
        {
            if (action == PG_PROF_L)
            {
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Alchemy]",        SEND_PROF, SKILL_ALCHEMY, "Are you sure you want to learn Alchemy?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Blacksmithing]",  SEND_PROF, SKILL_BLACKSMITHING, "Are you sure you want to learn Blacksmithing?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Enchanting]",     SEND_PROF, SKILL_ENCHANTING, "Are you sure you want to learn Enchanting?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Engineering]",    SEND_PROF, SKILL_ENGINEERING, "Are you sure you want to learn Engineering?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Herbalism]",      SEND_PROF, SKILL_HERBALISM, "Are you sure you want to learn Herbalism?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Inscription]",    SEND_PROF, SKILL_INSCRIPTION, "Are you sure you want to learn Inscription?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Jewelcrafting]",  SEND_PROF, SKILL_JEWELCRAFTING, "Are you sure you want to learn Jewelcrafting?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Leatherworking]", SEND_PROF, SKILL_LEATHERWORKING, "Are you sure you want to learn Leatherworking?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Mining]",         SEND_PROF, SKILL_MINING, "Are you sure you want to learn Mining?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Skinning]",       SEND_PROF, SKILL_SKINNING, "Are you sure you want to learn Skinning?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Tailoring]",      SEND_PROF, SKILL_TAILORING, "Are you sure you want to learn Tailoring?", 0);
            }

            if (action == PG_SESK_L)
            {
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Cooking]",        SEND_PROF, SKILL_COOKING, "Are you sure you want to learn Cooking?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn First Aid]",      SEND_PROF, SKILL_FIRST_AID, "Are you sure you want to learn First Aid?", 0);
                player->PlayerTalkClass->GetGossipMenu().AddMenuItem(-1, MI_BOK, "[Learn Fishing]",        SEND_PROF, SKILL_FISHING, "Are you sure you want to learn Fishing?", 0);
            }

            player->PlayerTalkClass->SendGossipMenu(66600, creature->GetGUID());
        }

        if (sender == SEND_PROF)
        {
            const SkillLineEntry * skill = sSkillLineStore.LookupEntry(action);
            if(!skill)
                return true;

            std::string name = skill->name;
            std::string errMsg = "|cFFFF9A20You already know " + name + "!";
            std::string succMsg = "You have learned |cFFFFFFFF" + name + "|r!";

            if (skill->categoryId == SKILL_CATEGORY_SECONDARY)
            {
                if(player->HasSkill(action))
                    player->SetSkill(action, 0, 0, 0);
            }
            else if(skill->categoryId == SKILL_CATEGORY_PROFESSION && player->HasSkill(action))
            {
                SendNotification(errMsg.c_str(), player);
                return true;
            }
            else if(!player->GetFreePrimaryProfessionPoints())
            {
                SendNotification("|cFFFF9A20You already know two professions!", player);
                return true;
            }

            npc_professions_atAI * AI = CAST_AI(npc_professions_atAI, creature->AI());

            if (AI->HasBuyCooldown(player->GetGUID()))
            {
                SendNotification("|cFFFF9A20You must wait before purchasing a new profession!", player);
                return true;
            }

            LearnProfessionHelper(player, action);

            AI->AddBuyer(player->GetGUID());

            uint32 add_spell = 0;

            switch(action)
            {
            case SKILL_ALCHEMY: add_spell = 80731; break;
            case SKILL_BLACKSMITHING: add_spell = 76666; break;
            case SKILL_ENCHANTING: add_spell = 74258; break;
            case SKILL_ENGINEERING: add_spell = 82774; break;
            case SKILL_HERBALISM: add_spell = 74519; break;
            case SKILL_INSCRIPTION: add_spell = 86008; break;
            case SKILL_JEWELCRAFTING: add_spell = 73318; break;
            case SKILL_LEATHERWORKING: add_spell = 81199; break;
            case SKILL_MINING: add_spell = 74517; break;
            case SKILL_SKINNING: add_spell = 74522; break;
            case SKILL_TAILORING: add_spell = 75156; break;
            case SKILL_COOKING: add_spell = 88053; break;
            case SKILL_FIRST_AID: add_spell = 74559; break;
            case SKILL_FISHING: add_spell = 88868; break;
            }
            player->learnSpell(add_spell, false, false);

            uint16 maxLevel = player->GetPureMaxSkillValue(action);
            player->SetSkill(action, player->GetSkillStep(action), maxLevel, maxLevel);
            SendNotification(succMsg.c_str(), player);
            player->PlayerTalkClass->SendCloseGossip();
        }
        return true;
    }
};

class npc_enchanter : public CreatureScript
{
    class ItemEnchantChecker
    {
    public:
        ItemEnchantChecker(uint32 id)
            : id_(id)
        { }

        bool operator()(itemEnhancement const &entry) const
        {
            return entry.Id == id_;
        }

    private:
        uint32 id_;
    };

public:
    npc_enchanter() : CreatureScript("npc_enchanter") { }

    void EnchantItem(Player * player, Item * item, uint32 spellId, EnchantmentSlot slot = PERM_ENCHANTMENT_SLOT)
    {
        const SpellInfo * spell = sSpellMgr->GetSpellInfo(spellId);
        if (!spell)
            return;

        uint32 enchant_id = spell->Effects[EFFECT_0].MiscValue;
        if (!enchant_id)
            return;

        SpellItemEnchantmentEntry const* pEnchant = sSpellItemEnchantmentStore.LookupEntry(enchant_id);
        if (!pEnchant)
            return;

        //EnchantmentSlot slot = PERM_ENCHANTMENT_SLOT;

        // Remove old enchant
        player->ApplyEnchantment(item, slot, false);
        // Add new enchant
        item->SetEnchantment(slot, enchant_id, 0, 0);
        player->ApplyEnchantment(item, slot, true);

        char linkStr[1024];
        const ItemTemplate * it = item->GetTemplate();

        sprintf(linkStr, "%s|Hitem:%u:0:0:0:0:0:0:0:0|h[%s]|h|r successfully enchanted!", GetLinkColor(it->Quality), it->ItemId, it->Name1.c_str());

        SendNotification(linkStr, player);
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->IsInCombat())
        {
            SendNotification("|cffff0000You are in combat!", player);
            player->PlayerTalkClass->SendCloseGossip();
            return true;
        }

        player->ADD_GOSSIP_ITEM(MI_PVP, C_BLK"[Enchant Weapon]",                                    SEND_ENCH_PG, PG_ENCH_1H);
        player->ADD_GOSSIP_ITEM(MI_PVP, C_BLK"[Enchant 2H Weapon]",                                 SEND_ENCH_PG, PG_ENCH_2H);
        player->ADD_GOSSIP_ITEM(MI_PVP, C_BLK"[Enchant Ranged Weapon]",                             SEND_ENCH_PG, PG_ENCH_RG);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Off-Hand / Shield]",                         SEND_ENCH_PG, PG_ENCH_SH);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Bracers]",                                   SEND_ENCH_PG, PG_ENCH_BR);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Chest]",                                     SEND_ENCH_PG, PG_ENCH_CH);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Cloak]",                                     SEND_ENCH_PG, PG_ENCH_CL);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Feet]",                                      SEND_ENCH_PG, PG_ENCH_FT);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Gloves]",                                    SEND_ENCH_PG, PG_ENCH_GL);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Head]",                                      SEND_ENCH_PG, PG_ENCH_HE);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Legs]",                                      SEND_ENCH_PG, PG_ENCH_LG);
        if (player->HasSkill(SKILL_ENCHANTING)) // Enchanting
            player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Rings]",                                 SEND_ENCH_PG, PG_ENCH_RN);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Shoulders]",                                 SEND_ENCH_PG, PG_ENCH_SO);
        player->ADD_GOSSIP_ITEM(MI_TBD, C_BLK"[Enchant Waist]",                                     SEND_ENCH_PG, PG_ENCH_WS);

        player->PlayerTalkClass->SendGossipMenu(66600, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();

        switch(action)
        {
        case PG_ENCH_1H: // One-Handed Weapons
            SendFakeTrainerList(creature, weapon1H, player, TC_ARRAY_SIZE(weapon1H), SEND_ENCH_1H);
            return false;
        case PG_ENCH_2H: // Two-Handed Weapons
            SendFakeTrainerList(creature, weapon2H, player, TC_ARRAY_SIZE(weapon2H), SEND_ENCH_2H);
            return false;
        case PG_ENCH_BR: // Bracers
            SendFakeTrainerList(creature, bracers, player, TC_ARRAY_SIZE(bracers), SEND_ENCH_BR);
            return false;
        case PG_ENCH_CH: // Chest
            SendFakeTrainerList(creature, chest, player, TC_ARRAY_SIZE(chest), SEND_ENCH_CH);
            return false;
        case PG_ENCH_CL: // Cloak
            SendFakeTrainerList(creature, cloak, player, TC_ARRAY_SIZE(cloak), SEND_ENCH_CL);
            return false;
        case PG_ENCH_FT: // Feet
            SendFakeTrainerList(creature, feet, player, TC_ARRAY_SIZE(feet), SEND_ENCH_FT);
            return false;
        case PG_ENCH_GL: // Gloves
            SendFakeTrainerList(creature, gloves, player, TC_ARRAY_SIZE(gloves), SEND_ENCH_GL);
            return false;
        case PG_ENCH_HE: // Head
            SendFakeTrainerList(creature, head, player, TC_ARRAY_SIZE(head), SEND_ENCH_HE);
            return false;
        case PG_ENCH_LG: // Legs
            SendFakeTrainerList(creature, legs, player, TC_ARRAY_SIZE(legs), SEND_ENCH_LG);
            return false;
        case PG_ENCH_RN: // Rings
            SendFakeTrainerList(creature, rings, player, TC_ARRAY_SIZE(rings), SEND_ENCH_RN);
            return false;
        case PG_ENCH_SH: // Offhand
            SendFakeTrainerList(creature, offhand, player, TC_ARRAY_SIZE(offhand), SEND_ENCH_SH);
            return false;
        case PG_ENCH_SO: // Shoulders
            SendFakeTrainerList(creature, shoulders, player, TC_ARRAY_SIZE(shoulders), SEND_ENCH_SO);
            return false;
        case PG_ENCH_WS: // Waist
            SendFakeTrainerList(creature, waist, player, TC_ARRAY_SIZE(waist), SEND_ENCH_WS);
            return false;
        case PG_ENCH_RG: // Ranged
            SendFakeTrainerList(creature, ranged, player, TC_ARRAY_SIZE(ranged), SEND_ENCH_RG);
            return false;
        }

        Item * targetItem = NULL;
        Item * targetItem2 = NULL;
        std::string errorMsg = "";

        switch(sender)
        {
        case SEND_ENCH_1H:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
            targetItem2 = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
            errorMsg = "You must equip your weapon!";

            if(targetItem)
                if (const ItemTemplate * it = targetItem->GetTemplate())
                    if (it->Class != ITEM_CLASS_WEAPON)
                        targetItem = NULL;
            if(targetItem2)
                if (const ItemTemplate * it = targetItem2->GetTemplate())
                    if (it->Class != ITEM_CLASS_WEAPON)
                        targetItem2 = NULL;
            break;
        case SEND_ENCH_2H:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
            if (targetItem && targetItem->GetTemplate()->InventoryType != INVTYPE_2HWEAPON)
                targetItem = NULL;
            errorMsg = "You must equip your two-handed weapon!";
            break;
        case SEND_ENCH_BR:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_WRISTS);
            errorMsg = "You must equip your bracers!";
            break;
        case SEND_ENCH_CH:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_CHEST);
            errorMsg = "You must equip your chest armor!";
            break;
        case SEND_ENCH_CL:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_BACK);
            errorMsg = "You must equip your cloak!";
            break;
        case SEND_ENCH_FT:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_FEET);
            errorMsg = "You must equip your boots!";
            break;
        case SEND_ENCH_GL:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_HANDS);
            errorMsg = "You must equip your gloves!";
            break;
        case SEND_ENCH_HE:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_HEAD);
            errorMsg = "You must equip your helmet!";
            break;
        case SEND_ENCH_LG:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_LEGS);
            errorMsg = "You must equip your leg armor!";
            break;
        case SEND_ENCH_RN:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_FINGER1);
            targetItem2 = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_FINGER2);
            errorMsg = "You must equip your rings!";
            break;
        case SEND_ENCH_SH:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
            if (targetItem && targetItem->GetTemplate()->Class != ITEM_CLASS_ARMOR)
                targetItem = NULL;
            errorMsg = "You must equip your shield / off-hand!";
            break;
        case SEND_ENCH_SO:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_SHOULDERS);
            errorMsg = "You must equip your shoulders!";
            break;
        case SEND_ENCH_WS:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_WAIST);
            errorMsg = "You must equip your belt!";
            break;
        case SEND_ENCH_RG:
            targetItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_RANGED);
            if(targetItem && targetItem->GetTemplate()->Class != ITEM_CLASS_WEAPON)
                targetItem = NULL;
            if (targetItem && targetItem->GetTemplate()->SubClass != ITEM_SUBCLASS_WEAPON_BOW &&
                targetItem->GetTemplate()->SubClass != ITEM_SUBCLASS_WEAPON_GUN &&
                targetItem->GetTemplate()->SubClass != ITEM_SUBCLASS_WEAPON_CROSSBOW)
                targetItem = NULL;
            errorMsg = "You must equip your ranged weapon!";
            break;
        default:
            SendNotification("Cheating is bad!", player);
            player->PlayerTalkClass->SendCloseGossip();
            return true;
        }

        SenderToItemEnchantment const &mapping = senderToItemEnchantmentMap[sender];

        itemEnhancement const *begin = mapping.enchants;
        itemEnhancement const *end = mapping.enchants + mapping.enchantsSize;

        if (std::find_if(begin, end, ItemEnchantChecker(action)) == end)
        {
            SendNotification("Cheating is bad!", player);
            player->PlayerTalkClass->SendCloseGossip();
            return true;
        }

        EnchantmentSlot slot = PERM_ENCHANTMENT_SLOT;

        if(action == 76168) // belt buckle
            slot = PRISMATIC_ENCHANTMENT_SLOT;

        if(targetItem)
            EnchantItem(player, targetItem, action, slot);
        if(targetItem2)
            EnchantItem(player, targetItem2, action, slot);

        if(!targetItem && !targetItem2)
            SendNotification(errorMsg.c_str(), player);
        else
        {
            player->SendPlaySpellVisualKit(362, 1);
        }

        player->PlayerTalkClass->SendCloseGossip();

        return true;
    }
};

void AddSC_npc_teleporter_at()
{
    new npc_teleporter_at();
    new npc_paymaster();
    new npc_enchanter();
    new npc_professions_at();
}

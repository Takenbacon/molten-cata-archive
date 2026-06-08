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

/* ScriptData
SDName: Sholazar_Basin
SD%Complete: 100
SDComment: Quest support: 12573, 12621, 12726
SDCategory: Sholazar_Basin
EndScriptData */

/* ContentData
npc_vekjik
avatar_of_freya
npc_haiphoon (Quest: "Song of Wind and Water")
EndContentData */

#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "Vehicle.h"
#include "CombatAI.h"

/*######
## npc_vekjik
######*/

#define GOSSIP_VEKJIK_ITEM1 "Shaman Vekjik, I have spoken with the big-tongues and they desire peace. I have brought this offering on their behalf."
#define GOSSIP_VEKJIK_ITEM2 "No no... I had no intentions of betraying your people. I was only defending myself. it was all a misunderstanding."

enum Vekjik
{
    GOSSIP_TEXTID_VEKJIK1       = 13137,
    GOSSIP_TEXTID_VEKJIK2       = 13138,

    SAY_TEXTID_VEKJIK1          = 0,

    SPELL_FREANZYHEARTS_FURY    = 51469,

    QUEST_MAKING_PEACE          = 12573
};

class npc_vekjik : public CreatureScript
{
public:
    npc_vekjik() : CreatureScript("npc_vekjik") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_MAKING_PEACE) == QUEST_STATUS_INCOMPLETE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_VEKJIK_ITEM1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);
            player->SEND_GOSSIP_MENU(GOSSIP_TEXTID_VEKJIK1, creature->GetGUID());
            return true;
        }

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF+1:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_VEKJIK_ITEM2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+2);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXTID_VEKJIK2, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF+2:
                player->CLOSE_GOSSIP_MENU();
                creature->AI()->Talk(SAY_TEXTID_VEKJIK1, player);
                player->AreaExploredOrEventHappens(QUEST_MAKING_PEACE);
                creature->CastSpell(player, SPELL_FREANZYHEARTS_FURY, false);
                break;
        }

        return true;
    }
};

/*######
## avatar_of_freya
######*/

#define GOSSIP_ITEM_AOF1 "I want to stop the Scourge as much as you do. How can I help?"
#define GOSSIP_ITEM_AOF2 "You can trust me. I am no friend of the Lich King."
#define GOSSIP_ITEM_AOF3 "I will not fail."

enum Freya
{
    QUEST_FREYA_PACT         = 12621,

    SPELL_FREYA_CONVERSATION = 52045,

    GOSSIP_TEXTID_AVATAR1    = 13303,
    GOSSIP_TEXTID_AVATAR2    = 13304,
    GOSSIP_TEXTID_AVATAR3    = 13305
};

class npc_avatar_of_freya : public CreatureScript
{
public:
    npc_avatar_of_freya() : CreatureScript("npc_avatar_of_freya") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_FREYA_PACT) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_AOF1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);

        player->PlayerTalkClass->SendGossipMenu(GOSSIP_TEXTID_AVATAR1, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
        case GOSSIP_ACTION_INFO_DEF+1:
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_AOF2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+2);
            player->PlayerTalkClass->SendGossipMenu(GOSSIP_TEXTID_AVATAR2, creature->GetGUID());
            break;
        case GOSSIP_ACTION_INFO_DEF+2:
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_AOF3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+3);
            player->PlayerTalkClass->SendGossipMenu(GOSSIP_TEXTID_AVATAR3, creature->GetGUID());
            break;
        case GOSSIP_ACTION_INFO_DEF+3:
            player->CastSpell(player, SPELL_FREYA_CONVERSATION, true);
            player->CLOSE_GOSSIP_MENU();
            break;
        }
        return true;
    }
};

/*######
## npc_bushwhacker
######*/

class npc_bushwhacker : public CreatureScript
{
public:
    npc_bushwhacker() : CreatureScript("npc_bushwhacker") { }

    struct npc_bushwhackerAI : public ScriptedAI
    {
        npc_bushwhackerAI(Creature* creature) : ScriptedAI(creature)
        {
        }

        void InitializeAI() override
        {
            if (me->isDead())
                return;

            if (TempSummon* summ = me->ToTempSummon())
                if (Unit* summoner = summ->GetSummoner())
                    me->GetMotionMaster()->MovePoint(0, summoner->GetPositionX(), summoner->GetPositionY(), summoner->GetPositionZ());

            Reset();
        }

        void UpdateAI(uint32 /*uiDiff*/) override
        {
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_bushwhackerAI(creature);
    }
};

/*######
## npc_engineer_helice
######*/

enum EngineerHelice
{
    // Spells
    SPELL_EXPLODE_CRYSTAL       = 62487,
    SPELL_FLAMES                = 64561,

    // Yells
    SAY_WP_1                    = 0,
    SAY_WP_2                    = 1,
    SAY_WP_3                    = 2,
    SAY_WP_4                    = 3,
    SAY_WP_5                    = 4,
    SAY_WP_6                    = 5,
    SAY_WP_7                    = 6,

    // Quests
    QUEST_DISASTER              = 12688
};

class npc_engineer_helice : public CreatureScript
{
public:
    npc_engineer_helice() : CreatureScript("npc_engineer_helice") { }

    struct npc_engineer_heliceAI : public npc_escortAI
    {
        npc_engineer_heliceAI(Creature* creature) : npc_escortAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            m_uiChatTimer = 4000;
        }

        uint32 m_uiChatTimer;

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();

            switch (waypointId)
            {
                case 0:
                    Talk(SAY_WP_2);
                    break;
                case 1:
                    Talk(SAY_WP_3);
                    me->CastSpell(5918.33f, 5372.91f, -98.770f, SPELL_EXPLODE_CRYSTAL, true);
                    me->SummonGameObject(184743, 5918.33f, 5372.91f, -98.770f, 0, 0, 0, 0, 0, TEMPSUMMON_MANUAL_DESPAWN);     //approx 3 to 4 seconds
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH);
                    break;
                case 2:
                    Talk(SAY_WP_4);
                    break;
                case 7:
                    Talk(SAY_WP_5);
                    break;
                case 8:
                    me->CastSpell(5887.37f, 5379.39f, -91.289f, SPELL_EXPLODE_CRYSTAL, true);
                    me->SummonGameObject(184743, 5887.37f, 5379.39f, -91.289f, 0, 0, 0, 0, 0, TEMPSUMMON_MANUAL_DESPAWN);      //approx 3 to 4 seconds
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH);
                    break;
                case 9:
                    Talk(SAY_WP_6);
                    break;
                case 13:
                    if (player)
                    {
                        player->GroupEventHappens(QUEST_DISASTER, me);
                        Talk(SAY_WP_7);
                    }
                    break;
            }
        }

        void Reset() override
        {
            Initialize();
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (HasEscortState(STATE_ESCORT_ESCORTING))
            {
                if (Player* player = GetPlayerForEscort())
                    player->FailQuest(QUEST_DISASTER);
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            npc_escortAI::UpdateAI(uiDiff);

            if (HasEscortState(STATE_ESCORT_ESCORTING))
            {
                if (m_uiChatTimer <= uiDiff)
                {
                    m_uiChatTimer = 12000;
                }
                else
                    m_uiChatTimer -= uiDiff;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_engineer_heliceAI(creature);
    }

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
    {
        if (quest->GetQuestId() == QUEST_DISASTER)
        {
            if (npc_engineer_heliceAI* pEscortAI = CAST_AI(npc_engineer_helice::npc_engineer_heliceAI, creature->AI()))
            {
                creature->GetMotionMaster()->MoveJumpTo(0, 0.4f, 0.4f);
                creature->setFaction(113);

                pEscortAI->Start(false, false, player->GetGUID());
                creature->AI()->Talk(SAY_WP_1);
            }
        }
        return true;
    }
};

/*#####
## npc_jungle_punch_target
#####*/

#define SAY_OFFER     "Care to try Grimbooze Thunderbrew's new jungle punch?"

enum JunglePunch
{
    SPELL_OFFER                         = 51962,
    QUEST_TASTE_TEST                    = 12645,

    SAY_HEMET_HADRIUS_TAMARA_1          = 0,
    SAY_HEMET_HADRIUS_TAMARA_2          = 1,
    SAY_HEMET_HADRIUS_TAMARA_3          = 2,

    SAY_HEMET_4                         = 3, // unused
    SAY_HEMET_5                         = 4  // unused
};

enum NesingwaryChildrensWeek
{
    SPELL_ORPHAN_OUT                    = 58818,

    QUEST_THE_MIGHTY_HEMET_NESINGWARY   = 13957,

    ORPHAN_WOLVAR                       = 33532,

    TEXT_NESINGWARY_1                   = 5,

    TEXT_WOLVAR_ORPHAN_6                = 6,
    TEXT_WOLVAR_ORPHAN_7                = 7,
    TEXT_WOLVAR_ORPHAN_8                = 8,
    TEXT_WOLVAR_ORPHAN_9                = 9
};

class npc_jungle_punch_target : public CreatureScript
{
public:
    npc_jungle_punch_target() : CreatureScript("npc_jungle_punch_target") { }

    struct npc_jungle_punch_targetAI : public ScriptedAI
    {
        npc_jungle_punch_targetAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            sayTimer = 3500;
            sayStep = 0;
            timer = 0;
            phase = 0;
            playerGUID.Clear();
            orphanGUID.Clear();
        }

        void Reset() override
        {
            Initialize();
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!phase && who && who->GetDistance2d(me) < 10.0f)
                if (Player* player = who->ToPlayer())
                    if (player->GetQuestStatus(QUEST_THE_MIGHTY_HEMET_NESINGWARY) == QUEST_STATUS_INCOMPLETE)
                    {
                        playerGUID = player->GetGUID();
                        if (Aura* orphanOut = player->GetAura(SPELL_ORPHAN_OUT))
                            if (orphanOut->GetCaster() && orphanOut->GetCaster()->GetEntry() == ORPHAN_WOLVAR)
                            {
                                orphanGUID = orphanOut->GetCaster()->GetGUID();
                                phase = 1;
                            }
                    }
        }

        void proceedCwEvent(const uint32 diff)
        {
            if (timer <= diff)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, playerGUID);
                Creature* orphan = ObjectAccessor::GetCreature(*me, orphanGUID);

                if (!orphan || !player)
                {
                    Reset();
                    return;
                }

                switch (phase)
                {
                    case 1:
                        orphan->GetMotionMaster()->MovePoint(0, me->GetPositionX() + std::cos(me->GetOrientation()) * 5, me->GetPositionY() + std::sin(me->GetOrientation()) * 5, me->GetPositionZ());
                        orphan->AI()->Talk(TEXT_WOLVAR_ORPHAN_6);
                        timer = 5000;
                        break;
                    case 2:
                        orphan->SetFacingToObject(me);
                        orphan->AI()->Talk(TEXT_WOLVAR_ORPHAN_7);
                        timer = 5000;
                        break;
                    case 3:
                        Talk(TEXT_NESINGWARY_1);
                        timer = 5000;
                        break;
                    case 4:
                        orphan->AI()->Talk(TEXT_WOLVAR_ORPHAN_8);
                        timer = 5000;
                        break;
                    case 5:
                        orphan->AI()->Talk(TEXT_WOLVAR_ORPHAN_9);
                        timer = 5000;
                        break;
                    case 6:
                        orphan->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
                        player->GroupEventHappens(QUEST_THE_MIGHTY_HEMET_NESINGWARY, me);
                        Reset();
                        return;
                }
                ++phase;
            }
            else
                timer -= diff;
        }

        void UpdateAI(uint32 diff) override
        {
            if (phase)
                proceedCwEvent(diff);

            if (!sayStep)
                return;

            if (sayTimer < diff)
            {
                Talk(SAY_HEMET_HADRIUS_TAMARA_1 + sayStep - 1);
                sayTimer = 3000;
                sayStep++;

                if (sayStep > 3) // end
                    sayStep = 0;
            }
            else
                sayTimer -= diff;
        }

        void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id != SPELL_OFFER)
                return;

            Player* player = caster->ToPlayer();
            if (!player)
                return;

            Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_TASTE_TEST);
            if (!quest)
                return;

            QuestStatusMap::const_iterator itr = player->getQuestStatusMap().find(QUEST_TASTE_TEST);
            if (itr->second.Status != QUEST_STATUS_INCOMPLETE)
                return;

            for (uint8 i = 0; i < 3; ++i)
            {
                if (uint32(quest->RequiredNpcOrGo[i]) != me->GetEntry())
                    continue;

                if (itr->second.CreatureOrGOCount[i] != 0)
                    continue;

                player->KilledMonsterCredit(me->GetEntry());
                player->Say(SAY_OFFER, LANG_UNIVERSAL);
                sayStep = 1;
                break;
            }
        }

        private:
            uint16 sayTimer;
            uint8 sayStep;
            uint32 timer;
            int8 phase;
            ObjectGuid playerGUID;
            ObjectGuid orphanGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_jungle_punch_targetAI(creature);
    }
};

/*######
## npc_adventurous_dwarf
######*/

#define GOSSIP_OPTION_ORANGE    "Can you spare an orange?"
#define GOSSIP_OPTION_BANANAS   "Have a spare bunch of bananas?"
#define GOSSIP_OPTION_PAPAYA    "I could really use a papaya."

enum AdventurousDwarf
{
    QUEST_12634         = 12634,

    ITEM_BANANAS        = 38653,
    ITEM_PAPAYA         = 38655,
    ITEM_ORANGE         = 38656,

    SPELL_ADD_ORANGE    = 52073,
    SPELL_ADD_BANANAS   = 52074,
    SPELL_ADD_PAPAYA    = 52076,

    GOSSIP_MENU_DWARF   = 13307,

    SAY_DWARF_OUCH      = 0,
    SAY_DWARF_HELP      = 1
};

class npc_adventurous_dwarf : public CreatureScript
{
public:
    npc_adventurous_dwarf() : CreatureScript("npc_adventurous_dwarf") { }

    struct npc_adventurous_dwarfAI : public ScriptedAI
    {
        npc_adventurous_dwarfAI(Creature* creature) : ScriptedAI(creature)
        {
            Talk(SAY_DWARF_OUCH);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_adventurous_dwarfAI(creature);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (player->GetQuestStatus(QUEST_12634) != QUEST_STATUS_INCOMPLETE)
            return false;

        if (player->GetItemCount(ITEM_ORANGE) < 1)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_OPTION_ORANGE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        if (player->GetItemCount(ITEM_BANANAS) < 2)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_OPTION_BANANAS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);

        if (player->GetItemCount(ITEM_PAPAYA) < 1)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_OPTION_PAPAYA, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);

        player->PlayerTalkClass->SendGossipMenu(GOSSIP_MENU_DWARF, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        uint32 spellId = 0;

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                spellId = SPELL_ADD_ORANGE;
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                spellId = SPELL_ADD_BANANAS;
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                spellId = SPELL_ADD_PAPAYA;
                break;
        }

        if (spellId)
            player->CastSpell(player, spellId, true);

        creature->AI()->Talk(SAY_DWARF_HELP);
        creature->DespawnOrUnsummon();
        return true;
    }
};

/*######
## Quest The Lifewarden's Wrath
######*/

enum MiscLifewarden
{
    NPC_PRESENCE = 28563, // Freya's Presence
    NPC_SABOTEUR = 28538, // Cultist Saboteur
    NPC_SERVANT = 28320, // Servant of Freya

    WHISPER_ACTIVATE = 0,

    SPELL_FREYA_DUMMY = 51318,
    SPELL_LIFEFORCE = 51395,
    SPELL_FREYA_DUMMY_TRIGGER = 51335,
    SPELL_LASHER_EMERGE = 48195,
    SPELL_WILD_GROWTH = 52948,
};

class spell_q12620_the_lifewarden_wrath : public SpellScriptLoader
{
public:
    spell_q12620_the_lifewarden_wrath() : SpellScriptLoader("spell_q12620_the_lifewarden_wrath") { }

    class spell_q12620_the_lifewarden_wrath_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_q12620_the_lifewarden_wrath_SpellScript);

        void HandleSendEvent(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Unit* caster = GetCaster())
            {
                if (Creature* presence = caster->FindNearestCreature(NPC_PRESENCE, 50.0f))
                {
                    presence->AI()->Talk(WHISPER_ACTIVATE, caster);
                    presence->CastSpell(presence, SPELL_FREYA_DUMMY, true); // will target plants
                    // Freya Dummy could be scripted with the following code

                    // Revive plants
                    std::list<Creature*> servants;
                    GetCaster()->GetCreatureListWithEntryInGrid(servants, NPC_SERVANT, 200.0f);
                    for (std::list<Creature*>::iterator itr = servants.begin(); itr != servants.end(); ++itr)
                    {
                        // Couldn't find a spell that does this
                        if ((*itr)->isDead())
                            (*itr)->Respawn(true);

                        (*itr)->CastSpell(*itr, SPELL_FREYA_DUMMY_TRIGGER, true);
                        (*itr)->CastSpell(*itr, SPELL_LASHER_EMERGE, false);
                        (*itr)->CastSpell(*itr, SPELL_WILD_GROWTH, false);

                        if (Unit* target = (*itr)->SelectNearestTarget(150.0f))
                            (*itr)->AI()->AttackStart(target);
                    }

                    // Kill nearby enemies
                    std::list<Creature*> saboteurs;
                    caster->GetCreatureListWithEntryInGrid(saboteurs, NPC_SABOTEUR, 200.0f);
                    for (std::list<Creature*>::iterator itr = saboteurs.begin(); itr != saboteurs.end(); ++itr)
                        if ((*itr)->IsAlive())
                            // Lifeforce has a cast duration, it should be cast at all saboteurs one by one
                            presence->CastSpell((*itr), SPELL_LIFEFORCE, false);
                }
            }
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_q12620_the_lifewarden_wrath_SpellScript::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_q12620_the_lifewarden_wrath_SpellScript();
    }
};

/*######
## Quest Kick, What Kick? (12589)
######*/

enum KickWhatKick
{
    NPC_LUCKY_WILHELM = 28054,
    NPC_APPLE = 28053,
    NPC_DROSTAN = 28328,
    NPC_CRUNCHY = 28346,
    NPC_THICKBIRD = 28093,

    SPELL_HIT_APPLE = 51331,
    SPELL_MISS_APPLE = 51332,
    SPELL_MISS_BIRD_APPLE = 51366,
    SPELL_APPLE_FALL = 51371,
    SPELL_BIRD_FALL = 51369,

    EVENT_MISS = 0,
    EVENT_HIT = 1,
    EVENT_MISS_BIRD = 2,

    SAY_WILHELM_MISS = 0,
    SAY_WILHELM_HIT = 1,
    SAY_DROSTAN_REPLY_MISS = 0,
};

class spell_q12589_shoot_rjr : public SpellScriptLoader
{
public:
    spell_q12589_shoot_rjr() : SpellScriptLoader("spell_q12589_shoot_rjr") { }

    class spell_q12589_shoot_rjr_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_q12589_shoot_rjr_SpellScript);

        SpellCastResult CheckCast()
        {
            if (Unit* target = GetExplTargetUnit())
                if (target->GetEntry() == NPC_LUCKY_WILHELM)
                    return SPELL_CAST_OK;

            SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_MUST_TARGET_WILHELM);
            return SPELL_FAILED_CUSTOM_ERROR;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            uint32 roll = urand(1, 100);

            uint8 ev;
            if (roll <= 50)
                ev = EVENT_MISS;
            else if (roll <= 83)
                ev = EVENT_HIT;
            else
                ev = EVENT_MISS_BIRD;

            Unit* shooter = GetCaster();
            Creature* wilhelm = GetHitUnit()->ToCreature();
            Creature* apple = shooter->FindNearestCreature(NPC_APPLE, 30);
            Creature* drostan = shooter->FindNearestCreature(NPC_DROSTAN, 30);

            if (!wilhelm || !apple || !drostan)
                return;

            switch (ev)
            {
                case EVENT_MISS_BIRD:
                {
                    Creature* crunchy = shooter->FindNearestCreature(NPC_CRUNCHY, 30);
                    Creature* bird = shooter->FindNearestCreature(NPC_THICKBIRD, 30);

                    if (!bird || !crunchy)
                        ; // fall to EVENT_MISS
                    else
                    {
                        shooter->CastSpell(bird, SPELL_MISS_BIRD_APPLE);
                        bird->CastSpell(bird, SPELL_BIRD_FALL);
                        wilhelm->AI()->Talk(SAY_WILHELM_MISS);
                        drostan->AI()->Talk(SAY_DROSTAN_REPLY_MISS);

                        bird->Kill(bird);
                        crunchy->GetMotionMaster()->MovePoint(0, bird->GetPositionX(), bird->GetPositionY(),
                            bird->GetMap()->GetWaterOrGroundLevel(bird->GetPositionX(), bird->GetPositionY(), bird->GetPositionZ()));
                        /// @todo Make crunchy perform emote eat when he reaches the bird

                        break;
                    }
                }
                case EVENT_MISS:
                {
                    shooter->CastSpell(wilhelm, SPELL_MISS_APPLE);
                    wilhelm->AI()->Talk(SAY_WILHELM_MISS);
                    drostan->AI()->Talk(SAY_DROSTAN_REPLY_MISS);
                    break;
                }
                case EVENT_HIT:
                {
                    shooter->CastSpell(apple, SPELL_HIT_APPLE);
                    apple->CastSpell(apple, SPELL_APPLE_FALL);
                    wilhelm->AI()->Talk(SAY_WILHELM_HIT);
                    if (Player* player = shooter->ToPlayer())
                        player->KilledMonsterCredit(NPC_APPLE);
                    apple->DespawnOrUnsummon();

                    break;
                }
            }
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_q12589_shoot_rjr_SpellScript::CheckCast);
            OnEffectHitTarget += SpellEffectFn(spell_q12589_shoot_rjr_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_q12589_shoot_rjr_SpellScript();
    }
};

/*######
## Quest: Song of Wind and Water ID: 12726
######*/
/*This quest precisly needs core script since battle vehicles are not well integrated with SAI,
may be easily converted to SAI when they get.*/
enum SongOfWindAndWater
{
    // Spells
    SPELL_DEVOUR_WIND = 52862,
    SPELL_DEVOUR_WATER = 52864,
    // NPCs
    NPC_HAIPHOON_WATER = 28999,
    NPC_HAIPHOON_AIR = 28985
};

class npc_haiphoon : public CreatureScript
{
public:
    npc_haiphoon() : CreatureScript("npc_haiphoon") { }

    struct npc_haiphoonAI : public VehicleAI
    {
        npc_haiphoonAI(Creature* creature) : VehicleAI(creature) { }

        void SpellHitTarget(Unit* target, SpellInfo const* spell) override
        {
            if (target == me)
                return;

            if (spell->Id == SPELL_DEVOUR_WIND && me->GetCharmerOrOwnerPlayerOrPlayerItself())
            {
                me->UpdateEntry(NPC_HAIPHOON_AIR);
            }
            else if (spell->Id == SPELL_DEVOUR_WATER && me->GetCharmerOrOwnerPlayerOrPlayerItself())
            {
                me->UpdateEntry(NPC_HAIPHOON_WATER);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_haiphoonAI(creature);
    }
};

/*######
## Quest: Reconnaissance Flight (12671)
######*/
enum ReconnaissanceFlight
{
    NPC_PLANE        = 28710, // Vic's Flying Machine
    NPC_PILOT        = 28646,

    ACTION_VIC_SAY_0 = 0,
    ACTION_VIC_SAY_1 = 1,
    ACTION_VIC_SAY_2 = 2,
    ACTION_VIC_SAY_3 = 3,
    ACTION_VIC_SAY_4 = 4,
    ACTION_VIC_SAY_5 = 5,
    ACTION_VIC_SAY_6 = 6,
    ACTION_ENGINE    = 7,

    PLANE_EMOTE      = 0,

    SPELL_ENGINE     = 52255, // Engine on Fire

    SPELL_LAND       = 52226, // Land Flying Machine
    SPELL_CREDIT     = 53328 // Land Flying Machine Credit
};

class npc_vics_flying_machine : public CreatureScript
{
public:
    npc_vics_flying_machine() : CreatureScript("npc_vics_flying_machine") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_vics_flying_machineAI(creature);
    }

    struct npc_vics_flying_machineAI : public VehicleAI
    {
        npc_vics_flying_machineAI(Creature* creature) : VehicleAI(creature) { }

        void InitializeAI() override
        {
            me->SetCanFly(true);
            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);

            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VIC_SAY_0), me->m_Events.CalculateTime(8 * IN_MILLISECONDS));
        }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
        {
            if (apply && passenger->GetTypeId() == TYPEID_PLAYER && seatId == 0)
            {
                /// @workaround - Because accessory gets unmounted when using vehicle_template_accessory.
                /// When vehicle spawns accessory is mounted to seat 0,but when player mounts
                /// he uses the same seat (instead of mounting to seat 1) kicking the accessory out.
                passenger->ChangeSeat(1, false);
            }

            if (apply && passenger->GetTypeId() == TYPEID_PLAYER && seatId == 1)
            {
                me->GetVehicleKit()->InstallAccessory(NPC_PILOT, 0, true, TEMPSUMMON_DEAD_DESPAWN, 0);

                me->GetMotionMaster()->MoveSplinePath(1, true, false, 17.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGINE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            }
        }

        void DoAction(int32 actionId) override
        {
            if (auto vehicle = me->GetVehicleKit())
                if (auto pilot = vehicle->GetPassenger(0)->ToCreature())
                {
                    if (!pilot->IsAIEnabled())
                        return;

                    auto const player = vehicle->GetPassenger(1)->ToPlayer();
                    if (!player)
                        return;

                    switch (actionId)
                    {
                        case ACTION_VIC_SAY_0:
                            pilot->AI()->Talk(ACTION_VIC_SAY_0, player->GetGUID(), true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VIC_SAY_1), me->m_Events.CalculateTime(33 * IN_MILLISECONDS));
                            break;
                        case ACTION_VIC_SAY_1:
                            pilot->AI()->Talk(ACTION_VIC_SAY_1, player->GetGUID(), true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VIC_SAY_2), me->m_Events.CalculateTime(8 * IN_MILLISECONDS));
                            break;
                        case ACTION_VIC_SAY_2:
                            pilot->AI()->Talk(ACTION_VIC_SAY_2, player->GetGUID(), true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VIC_SAY_3), me->m_Events.CalculateTime(5 * IN_MILLISECONDS));
                            break;
                        case ACTION_VIC_SAY_3:
                            pilot->AI()->Talk(ACTION_VIC_SAY_3, player->GetGUID(), true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VIC_SAY_4), me->m_Events.CalculateTime(15 * IN_MILLISECONDS));
                            break;
                        case ACTION_VIC_SAY_4:
                            pilot->AI()->Talk(ACTION_VIC_SAY_4, player->GetGUID(), true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VIC_SAY_5), me->m_Events.CalculateTime(10 * IN_MILLISECONDS));
                            break;
                        case ACTION_VIC_SAY_5:
                            pilot->AI()->Talk(ACTION_VIC_SAY_5, player->GetGUID(), true);
                            break;
                        case ACTION_ENGINE:
                            pilot->AI()->Talk(ACTION_VIC_SAY_6, player->GetGUID(), true);
                            Talk(PLANE_EMOTE, player->GetGUID(), true);
                            me->CastSpell(me, SPELL_ENGINE, false);
                            break;
                    }
                }
        }

        void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_LAND)
            {
                auto passenger = me->GetVehicleKit()->GetPassenger(1); // player should be on seat 1
                if (passenger && passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    passenger->CastSpell(passenger, SPELL_CREDIT, true);
                    passenger->ExitVehicle();
                    passenger->ClearInCombat();
                }
            }
        }
    };
};

class npc_archmange_flying_machine_qwitwihn : public CreatureScript
{
    public:
        npc_archmange_flying_machine_qwitwihn() : CreatureScript("npc_archmange_flying_machine_qwitwihn") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_archmange_flying_machine_qwitwihnAI(creature);
        }

        struct npc_archmange_flying_machine_qwitwihnAI : public VehicleAI
        {
            npc_archmange_flying_machine_qwitwihnAI(Creature* creature) : VehicleAI(creature) {}

            enum
            {
                EVENT_TELEPORT          = 1,
                EVENT_CONTINUE_FLIGHT   = 2,
                EVENT_WARNING           = 3,
                EVENT_EXIT              = 4,

                SPELL_PARACHUTE         = 45472,
                SPELL_TELEPORT_VISUAL   = 51347,
            };

            EventMap events;

            void PassengerBoarded(Unit* who, int8 seatId, bool apply) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER && apply)
                {
                    me->GetMotionMaster()->MoveSplinePoint(5832.654f, 436.569f, 672.195f, 15.f, false, true);
                    events.ScheduleEvent(EVENT_TELEPORT, me->GetSplineDuration());
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TELEPORT:
                            me->SetHomePosition(5482.284f, 4621.883f, 24.693f, 1.62f);
                            me->NearTeleportTo(5482.284f, 4621.883f, 24.693f, 1.62f);
                            events.ScheduleEvent(EVENT_CONTINUE_FLIGHT, 1000);
                            break;
                        case EVENT_CONTINUE_FLIGHT:
                            DoCast(SPELL_TELEPORT_VISUAL);
                            me->GetMotionMaster()->MoveSplinePath(1, true, false, 20.f);
                            events.ScheduleEvent(EVENT_WARNING, me->GetSplineDuration() - 10000);
                            break;
                        case EVENT_WARNING:
                            {
                                if (auto vehicle = me->GetVehicleKit())
                                {
                                    if (Unit* passenger = vehicle->GetPassenger(0))
                                        Talk(1, passenger->GetGUID(), true);

                                    events.ScheduleEvent(EVENT_EXIT, 5000);
                                }
                            }
                            break;
                        case EVENT_EXIT:
                            {
                                if (auto vehicle = me->GetVehicleKit())
                                {
                                    if (Unit* passenger = vehicle->GetPassenger(0))
                                    {
                                        passenger->ExitVehicle();
                                        passenger->CastSpell(passenger, SPELL_PARACHUTE, false);
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

/*######
## Quest Dreadsaber Mastery: Stalking the Prey (12550)
######*/

enum ShangoTracks
{
    SPELL_CORRECT_TRACKS   = 52160,
    SPELL_INCORRECT_TRACKS = 52163,
    SAY_CORRECT_TRACKS     = 28634,
    SAY_INCORRECT_TRACKS   = 28635
};

class spell_shango_tracks : public SpellScriptLoader
{
public:
   spell_shango_tracks() : SpellScriptLoader("spell_shango_tracks") { }

    class spell_shango_tracks_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_shango_tracks_SpellScript);

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            if (Unit* target = GetHitUnit())
            {
                switch (GetSpellInfo()->Id)
                {
                    case SPELL_CORRECT_TRACKS:
                        target->MonsterSay(SAY_CORRECT_TRACKS, LANG_UNIVERSAL, target->GetGUID());
                        break;
                    case SPELL_INCORRECT_TRACKS:
                        target->MonsterSay(SAY_INCORRECT_TRACKS, LANG_UNIVERSAL, target->GetGUID());
                        break;
                    default:
                        break;
                }
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_shango_tracks_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_shango_tracks_SpellScript();
    }
};

class npc_lafoo : public CreatureScript
{
public:
    npc_lafoo() : CreatureScript("npc_lafoo") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), isRevealingDirt(false) { }

        enum
        {
            QUEST_GODS_LIKE_SHINY_THINGS        = 12572,
            QUEST_APPEASING_THE_RAIN_STONE      = 12704,

            EVENT_RANDOM_SAY                    = 1,
            EVENT_START_DIGGING,
            EVENT_REVEAL,
            EVENT_EVADE,

            EVENT_TOXIC_SPIT,
            EVENT_SLEEPY_TIME_CD,

            SPELL_SHOLAZAR_GUARDIAN_HEARTBEAT   = 51623,
            SPELL_GORLOC_LOCATION_PERIODIC      = 51793,
            SPELL_RAINSPEAKER_CANOPY_AURA       = 51639,
            SPELL_DESSAWN_RETAINER              = 53163,
            SPELL_SEE_INVISIBILITY              = 52214,
            SPELL_DIGGING_FOR_TREASURE_AURA     = 51407,
            SPELL_DIGGING_FOR_TREASURE_PING     = 51420,
            SPELL_DIGGING_FOR_TREASURE          = 51405,

            SPELL_DIG_UP_SHINING_CRYSTAL        = 51397,
            SPELL_DIG_UP_GLINTING_ARMOR         = 51398,
            SPELL_DIG_UP_GLOWING_GEM            = 51400,
            SPELL_DIG_UP_POLISHED_PLATTER       = 51401,
            SPELL_DIG_UP_SPARKLING_TEASURE      = 51402,
            SPELL_DIG_UP_SPARKLING_HARE         = 51441,
            SPELL_DIG_UP_GLINTING_BUG           = 51443,
            SPELL_DIG_UP_DISGRUNTLED_BUG        = 52917,
            SPELL_DIG_UP_DISGRUNTLED_BUG_COVER  = 52928,

            SPELL_TOXIC_SPIT                    = 52931,
            SPELL_SLEEPY_TIME                   = 52940,

            ENTRY_GLINTING_DIRT                 = 28362
        };

        void InitializeAI() override
        {
            DoCast(me, SPELL_SHOLAZAR_GUARDIAN_HEARTBEAT, true);
            DoCast(me, SPELL_GORLOC_LOCATION_PERIODIC, true);

            if (GetMaster() &&
                (GetMaster()->GetQuestStatus(QUEST_GODS_LIKE_SHINY_THINGS) == QUEST_STATUS_INCOMPLETE ||
                 GetMaster()->GetQuestStatus(QUEST_APPEASING_THE_RAIN_STONE) == QUEST_STATUS_INCOMPLETE))
            {
                GetMaster()->CastSpell(GetMaster(), SPELL_SEE_INVISIBILITY, true);
            }

            me->SetReactState(REACT_DEFENSIVE);
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_GODS_LIKE_SHINY_THINGS || quest->GetQuestId() == QUEST_APPEASING_THE_RAIN_STONE)
                player->CastSpell(player, SPELL_SEE_INVISIBILITY, true);
        }

        void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
        {
            if (quest->GetQuestId() == QUEST_GODS_LIKE_SHINY_THINGS || quest->GetQuestId() == QUEST_APPEASING_THE_RAIN_STONE)
            {
                player->RemoveAurasDueToSpell(SPELL_SEE_INVISIBILITY);
                player->RemoveAurasDueToSpell(SPELL_DIGGING_FOR_TREASURE_AURA);
            }
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_DIGGING_FOR_TREASURE_PING && target && !me->GetVictim() && !isRevealingDirt && GetMaster() &&
                (GetMaster()->GetQuestStatus(QUEST_GODS_LIKE_SHINY_THINGS) == QUEST_STATUS_INCOMPLETE ||
                 GetMaster()->GetQuestStatus(QUEST_APPEASING_THE_RAIN_STONE) == QUEST_STATUS_INCOMPLETE))
            {
                Talk(0);
                isRevealingDirt = true;
                me->StopMoving();
                me->GetMotionMaster()->MoveSplinePoint(target->GetNearPosition(1.5f, target->GetRelativeAngle(me)), 0.0f, false);
                events.ScheduleEvent(EVENT_START_DIGGING, me->GetSplineDuration() + 200);
            }
        }

        void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
        {
            switch (spellInfo->Id)
            {
                case SPELL_DESSAWN_RETAINER:
                    me->DespawnOrUnsummon();
                    break;
                case SPELL_RAINSPEAKER_CANOPY_AURA:
                    Talk(3);
                    break;
            }
        }

        void Reset()
        {
            events.Reset();
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_RANDOM_SAY:
                    Talk(2);
                    break;
                case EVENT_START_DIGGING:
                    DoCast(SPELL_DIGGING_FOR_TREASURE);
                    events.ScheduleEvent(EVENT_REVEAL, 2000);
                    break;
                case EVENT_REVEAL:
                    if (Creature* dirt = me->FindNearestCreature(ENTRY_GLINTING_DIRT, 10.0f))
                    {
                        std::list<uint32> spellIds = { SPELL_DIG_UP_SHINING_CRYSTAL, SPELL_DIG_UP_GLINTING_ARMOR,
                            SPELL_DIG_UP_GLOWING_GEM, SPELL_DIG_UP_POLISHED_PLATTER, SPELL_DIG_UP_SPARKLING_TEASURE,
                            SPELL_DIG_UP_SPARKLING_HARE, SPELL_DIG_UP_GLINTING_BUG, SPELL_DIG_UP_DISGRUNTLED_BUG,
                            SPELL_DIG_UP_DISGRUNTLED_BUG_COVER };

                        uint32 spellId = Trinity::Containers::SelectRandomContainerElement(spellIds);
                        dirt->CastSpell(dirt, spellId, true);
                        dirt->DespawnOrUnsummon();
                        
                        events.ScheduleEvent(EVENT_EVADE, 2000);
                    }
                    break;
                case EVENT_EVADE:
                    isRevealingDirt = false;
                    EnterEvadeMode();
                    break;
                case EVENT_TOXIC_SPIT:
                    DoCastVictim(SPELL_TOXIC_SPIT);
                    events.Repeat(10000, 12000);
                    break;
                case EVENT_SLEEPY_TIME_CD:
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            if (isRevealingDirt)
                return;

            ScriptedAI::UpdateAI(diff);
        }

        Player* GetMaster()
        {
            if (me->IsSummon())
                if (Unit* owner = me->ToTempSummon()->GetOwner())
                    return owner->ToPlayer();

            return nullptr;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == 1 && data == 1)
                Talk(4);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_TOXIC_SPIT, urand(5000, 7000));
        }

        void KilledUnit(Unit* who) override
        {
            if (urand(0, 1))
                Talk(1);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPctDamaged(50, damage) && !events.GetTimeUntilEvent(EVENT_SLEEPY_TIME_CD))
            {
                DoCast(me, SPELL_SLEEPY_TIME, true);
                events.ScheduleEvent(EVENT_SLEEPY_TIME_CD, 60000);
            }
        }

    private:
        EventMap events;
        bool isRevealingDirt;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class spell_apply_harness : public SpellScriptLoader
{
public:
    spell_apply_harness() : SpellScriptLoader("spell_apply_harness") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleEffect(SpellEffIndex /*effIndex*/)
        {
            if (Player* caster = GetPlayerCaster())
                if (Creature* mammoth = GetHitCreature())
                    caster->CastSpell(mammoth, 51658, true);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_hand_over_mammoth : public SpellScriptLoader
{
public:
    spell_hand_over_mammoth() : SpellScriptLoader("spell_hand_over_mammoth") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleAfterCast()
        {
            if (Creature* mammoth = GetCreatureCaster())
                mammoth->DespawnOrUnsummon();
        }

        void Register() override
        {
            AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_sholazar_basin()
{
    new npc_vekjik();
    new npc_avatar_of_freya();
    new npc_bushwhacker();
    new npc_engineer_helice();
    new npc_adventurous_dwarf();
    new npc_jungle_punch_target();
    new spell_q12620_the_lifewarden_wrath();
    new spell_q12589_shoot_rjr();
    new npc_haiphoon();
    new npc_vics_flying_machine();
    new npc_archmange_flying_machine_qwitwihn();
    new spell_shango_tracks();
    new npc_lafoo();
    new spell_apply_harness();
    new spell_hand_over_mammoth();
}

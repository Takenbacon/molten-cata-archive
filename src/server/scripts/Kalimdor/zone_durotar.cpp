/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "Util.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"

/*######
## Quest 25134: Lazy Peons
## npc_lazy_peon
######*/

enum LazyPeonYells
{
    SAY_SPELL_HIT                                 = 0
};

enum LazyPeon
{
    QUEST_LAZY_PEONS    = 25134,
    GO_LUMBERPILE       = 175784,
    SPELL_BUFF_SLEEP    = 17743,
    SPELL_AWAKEN_PEON   = 19938
};

class npc_lazy_peon : public CreatureScript
{
public:
    npc_lazy_peon() : CreatureScript("npc_lazy_peon") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_lazy_peonAI(creature);
    }

    struct npc_lazy_peonAI : public ScriptedAI
    {
        npc_lazy_peonAI(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid PlayerGUID;

        uint32 RebuffTimer;
        bool work;

        void Reset()
        {
            PlayerGUID.Clear();
            RebuffTimer = 0;
            work = false;
        }

        void MovementInform(uint32 /*type*/, uint32 id)
        {
            if (id == 1)
                work = true;
        }

        void SpellHit(Unit* caster, const SpellInfo* spell)
        {
            if (spell->Id != SPELL_AWAKEN_PEON)
                return;

            Player* player = caster->ToPlayer();
            if (player && player->GetQuestStatus(QUEST_LAZY_PEONS) == QUEST_STATUS_INCOMPLETE)
            {
                player->KilledMonsterCredit(me->GetEntry(), me->GetGUID());
                Talk(SAY_SPELL_HIT, caster->GetGUID());
                me->RemoveAllAuras();
                if (GameObject* Lumberpile = me->FindNearestGameObject(GO_LUMBERPILE, 20))
                    me->GetMotionMaster()->MovePoint(1, Lumberpile->GetPositionX()-1, Lumberpile->GetPositionY(), Lumberpile->GetPositionZ());
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (work == true)
                me->HandleEmoteCommand(EMOTE_ONESHOT_WORK_CHOPWOOD);
            if (RebuffTimer <= diff)
            {
                DoCast(me, SPELL_BUFF_SLEEP);
                RebuffTimer = 300000; //Rebuff agian in 5 minutes
            }
            else
                RebuffTimer -= diff;
            if (!UpdateVictim())
                return;
            DoMeleeAttackIfReady();
        }
    };
};

enum VoodooSpells
{
    SPELL_BREW      = 16712, // Special Brew
    SPELL_GHOSTLY   = 16713, // Ghostly
    SPELL_HEX1      = 16707, // Hex
    SPELL_HEX2      = 16708, // Hex
    SPELL_HEX3      = 16709, // Hex
    SPELL_GROW      = 16711, // Grow
    SPELL_LAUNCH    = 16716, // Launch (Whee!)
};

// 17009
class spell_voodoo : public SpellScriptLoader
{
    public:
        spell_voodoo() : SpellScriptLoader("spell_voodoo") { }

        class spell_voodoo_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_voodoo_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_BREW) || !sSpellMgr->GetSpellInfo(SPELL_GHOSTLY) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HEX1) || !sSpellMgr->GetSpellInfo(SPELL_HEX2) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HEX3) || !sSpellMgr->GetSpellInfo(SPELL_GROW) ||
                    !sSpellMgr->GetSpellInfo(SPELL_LAUNCH))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                uint32 spellid = RAND(SPELL_BREW, SPELL_GHOSTLY, RAND(SPELL_HEX1, SPELL_HEX2, SPELL_HEX3), SPELL_GROW, SPELL_LAUNCH);
                if (Unit* target = GetHitUnit())
                    GetCaster()->CastSpell(target, spellid, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_voodoo_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_voodoo_SpellScript();
        }
};

enum
{
    QUEST_THUNDER_DOWN_UNDER            = 25236,
    NPC_HULKING_ORCISH_LABORER          = 39465,
    SPELL_LIFT_DROWNED_THUNDER_LIZARD   = 73951
};

const Position LaborerSPs[14] =
{
    { 933.515f, -4132.649f, 24.371f, 5.283f },
    { 941.807f, -4120.430f, 24.226f, 4.792f },
    { 945.366f, -4077.949f, 26.612f, 0.666f },
    { 928.452f, -4021.511f, 19.367f, 4.086f },
    { 846.906f, -4015.684f, 19.490f, 5.182f },
    { 912.580f, -4026.557f, 35.125f, 2.205f },
    { 812.053f, -4057.316f, 24.238f, 0.564f },
    { 770.596f, -4038.412f, 29.535f, 2.339f },
    { 696.540f, -4045.657f, 30.950f, 0.701f },
    { 972.671f, -4127.814f, 18.955f, 3.678f },
    { 936.588f, -4274.505f, 18.719f, 1.125f },
    { 976.340f, -4268.820f, 21.513f, 3.309f },
    { 968.210f, -4182.615f, 21.779f, 2.803f },
    { 967.473f, -4211.138f, 22.370f, 3.419f }
};

class spell_attach_tether : public SpellScriptLoader
{
public:
    spell_attach_tether() : SpellScriptLoader("spell_attach_tether") { }

    class spell_voodoo_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_voodoo_SpellScript);

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            if (!GetHitCreature() || !GetPlayerCaster() || GetPlayerCaster()->GetQuestStatus(QUEST_THUNDER_DOWN_UNDER) != QUEST_STATUS_INCOMPLETE)
                return;

            uint8 nearest = 0;
            float leastDist = 100000.0f;
            for (uint8 i = 0; i < 14; i++)
            {
                float dist = GetHitCreature()->GetDistance(LaborerSPs[i]);
                if (dist < leastDist)
                {
                    nearest = i;
                    leastDist = dist;
                }
            }

            if (Creature* laborer = GetHitCreature()->SummonCreature(NPC_HULKING_ORCISH_LABORER, LaborerSPs[nearest], TEMPSUMMON_TIMED_DESPAWN, 12000))
            {
                laborer->CastSpell(GetHitCreature(), SPELL_LIFT_DROWNED_THUNDER_LIZARD, true);
                GetHitCreature()->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                GetHitCreature()->DespawnOrUnsummon(12000);
                GetHitCreature()->GetMotionMaster()->MoveSplinePoint(laborer->GetPosition(), 0.8f);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_voodoo_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_voodoo_SpellScript();
    }
};

enum
{
    QUEST_LOST_IN_THE_FLOODS                = 25187,

    QUEST_CREDIT_1                          = 39357,
    QUEST_CREDIT_2                          = 39358,
    QUEST_CREDIT_3                          = 39359,
    QUEST_CREDIT_4                          = 39360,

    SPELL_SUMMON_TELESCOPE_RAGGARAN         = 73741,
    SPELL_SUMMON_TELESCOPE_TEKLA            = 73763,
    SPELL_SUMMON_TELESCOPE_MISHA            = 73764,
    SPELL_SUMMON_TELESCOPE_ZENTAJI          = 73765,

    NPC_TELESCOPE_RAGGARAN                  = 39320,
    NPC_TELESCOPE_TEKLA                     = 39345,
    NPC_TELESCOPE_MISHA                     = 39346,
    NPC_TELESCOPE_ZENTAJI                   = 39347,

    ACTION_TELESCOPE_END
};

const Position PlayerTeleportPos = { 390.782f, -4580.381f, 76.603f, 1.004775f };

class npc_lost_in_the_floods_telescope : public CreatureScript
{
public:
    npc_lost_in_the_floods_telescope() : CreatureScript("npc_lost_in_the_floods_telescope") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply)
        {
            if (apply)
            {
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 40.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TELESCOPE_END), me->m_Events.CalculateTime(me->GetSplineDuration() + 12000));
            }
            else
                passenger->NearTeleportTo(PlayerTeleportPos);
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_TELESCOPE_END)
            {
                if (Vehicle* veh = me->GetVehicleKit())
                {
                    if (Unit* passenger = veh->GetPassenger(0))
                    {
                        if (Player* player = passenger->ToPlayer())
                        {
                            uint32 creditId = 0;

                            switch (me->GetEntry())
                            {
                                case NPC_TELESCOPE_RAGGARAN:
                                    creditId = QUEST_CREDIT_1;
                                    break;
                                case NPC_TELESCOPE_TEKLA:
                                    creditId = QUEST_CREDIT_2;
                                    break;
                                case NPC_TELESCOPE_MISHA:
                                    creditId = QUEST_CREDIT_3;
                                    break;
                                case NPC_TELESCOPE_ZENTAJI:
                                    creditId = QUEST_CREDIT_4;
                                    break;
                                default:
                                    return;
                            }

                            player->KilledMonsterCredit(creditId);
                            player->ExitVehicle();
                            me->DespawnOrUnsummon(5000);
                        }
                    }
                }
            }
        }

        void UpdateAI(uint32 diff) override { }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_thonks_spyglass : public SpellScriptLoader
{
public:
    spell_thonks_spyglass() : SpellScriptLoader("spell_thonks_spyglass") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScriptEffect(SpellEffIndex effIndex)
        {
            if (Player* player = GetHitPlayer())
            {
                auto questMap = player->getQuestStatusMap();

                auto const itr = questMap.find(QUEST_LOST_IN_THE_FLOODS);
                if (itr == questMap.end())
                    return;

                QuestStatusData const &q_status = itr->second;
                if (q_status.Status != QUEST_STATUS_INCOMPLETE)
                    return;

                if (q_status.CreatureOrGOCount[0] == 0)
                    player->CastSpell(player, SPELL_SUMMON_TELESCOPE_RAGGARAN, true);
                else if (q_status.CreatureOrGOCount[1] == 0)
                    player->CastSpell(player, SPELL_SUMMON_TELESCOPE_TEKLA, true);
                else if (q_status.CreatureOrGOCount[2] == 0)
                    player->CastSpell(player, SPELL_SUMMON_TELESCOPE_MISHA, true);
                else if (q_status.CreatureOrGOCount[3] == 0)
                    player->CastSpell(player, SPELL_SUMMON_TELESCOPE_ZENTAJI, true);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript *GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

enum
{
    QUEST_WATERSHED_KC_1_TEKLA          = 39331, // Help Grandmatron Tekla
    QUEST_WATERSHED_KC_2_RAGGARAN       = 39332, // Help Raggaran
    QUEST_WATERSHED_KC_3_MISHA          = 39333, // Help Misha Tor'kren
    QUEST_WATERSHED_KC_4_ZENTAJI        = 39334, // Help Zen'Taji

    QUEST_RAGGARANS_FURY                = 25192, // Raggaran
    QUEST_THATS_THE_END_OF_THAT_RAPTOR  = 25195, // Zen'Taji
    QUEST_LOST_BUT_NOT_FORGOTTEN        = 25193, // Misha
    QUEST_SPIRITS_BE_PRAISED            = 25189, // Tekla
};

class npc_watershed_patrol_questgivers : public CreatureScript
{
public:
    npc_watershed_patrol_questgivers() : CreatureScript("npc_watershed_patrol_questgivers") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
        {
            switch (quest->GetQuestId())
            {
                case QUEST_RAGGARANS_FURY:
                    player->KilledMonsterCredit(QUEST_WATERSHED_KC_2_RAGGARAN);
                    break;
                case QUEST_THATS_THE_END_OF_THAT_RAPTOR:
                    player->KilledMonsterCredit(QUEST_WATERSHED_KC_4_ZENTAJI);
                    break;
                case QUEST_LOST_BUT_NOT_FORGOTTEN:
                    player->KilledMonsterCredit(QUEST_WATERSHED_KC_3_MISHA);
                    break;
                case QUEST_SPIRITS_BE_PRAISED:
                    player->KilledMonsterCredit(QUEST_WATERSHED_KC_1_TEKLA);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

#define CHALLENGE_TEXT "I'm here to challenge you in combat."

const Position GriswoldTriggerPositions[2] =
{
    { 1024.771f, -5089.016f, 5.107974f, 3.036873f },
    { 1026.149f, -5081.378f, 5.773726f, 3.036873f }
};

const Position GaurTriggerPositions[3] =
{
    { 981.693f, -5108.209f, 2.295f, 2.217000f },
    { 975.669f, -5104.640f, 3.395f, 2.217000f },
    { 982.033f, -5099.669f, 4.299f, 2.217000f }
};

const Position GhislaniaTriggerPosition = { 1017.789f, -5127.080f, 5.406f, 2.321000f };

class npc_griswold_hanniston : public CreatureScript
{
public:
    npc_griswold_hanniston() : CreatureScript("npc_griswold_hanniston") { }

    enum
    {
        NPC_COSMETIC_TRIGGER            = 39519,

        QUEST_GRISWOLD_HANNISTON        = 25258,

        SPELL_COSMETIC_CHAINS           = 73964,

        SPELL_FLURRY_OF_CLAWS           = 76490,

        EVENT_FLURRY_OF_CLAWS           = 1,
        EVENT_CHECK
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                creature->AI()->SetGUID(player->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_GRISWOLD_HANNISTON) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, CHALLENGE_TEXT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            for (uint8 i = 0; i < 2; i++)
            {
                if (Creature* trigger = me->SummonCreature(NPC_COSMETIC_TRIGGER, GriswoldTriggerPositions[i]))
                    trigger->CastSpell(me, SPELL_COSMETIC_CHAINS);
            }

            Reset();
        }

        void Reset()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            events.Reset();
        }

        void SetGUID(ObjectGuid guid, int32 i = 0) override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                playerGUID = guid;
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                AttackStart(player);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FLURRY_OF_CLAWS, 8000);
            events.ScheduleEvent(EVENT_CHECK, 1000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    player->RewardPlayerAndGroupAtEvent(me->GetEntry(), player);

                damage = me->GetHealth() - 1;
                EnterEvadeMode();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_FLURRY_OF_CLAWS:
                        DoCastVictim(SPELL_FLURRY_OF_CLAWS);
                        events.ScheduleEvent(EVENT_FLURRY_OF_CLAWS, urand(15000, 20000));
                        break;
                    case EVENT_CHECK:
                        if (me->GetDistance(me->GetHomePosition()) > 10.0f)
                            EnterEvadeMode();
                        else
                            events.ScheduleEvent(EVENT_CHECK, 1000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_gaur_icehorn : public CreatureScript
{
public:
    npc_gaur_icehorn() : CreatureScript("npc_gaur_icehorn") { }

    enum
    {
        NPC_COSMETIC_TRIGGER            = 39519,

        QUEST_GAUR_ICEHORN              = 25259,

        SPELL_COSMETIC_CHAINS           = 73964,

        SPELL_TAUNKA_RAGE               = 76423,

        EVENT_TAUNKA_RAGE               = 1,
        EVENT_CHECK
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                creature->AI()->SetGUID(player->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_GAUR_ICEHORN) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, CHALLENGE_TEXT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            for (uint8 i = 0; i < 3; i++)
            {
                if (Creature* trigger = me->SummonCreature(NPC_COSMETIC_TRIGGER, GaurTriggerPositions[i]))
                    trigger->CastSpell(me, SPELL_COSMETIC_CHAINS);
            }

            Reset();
        }

        void Reset()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            events.Reset();
        }

        void SetGUID(ObjectGuid guid, int32 i = 0) override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                playerGUID = guid;
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                AttackStart(player);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_TAUNKA_RAGE, 8000);
            events.ScheduleEvent(EVENT_CHECK, 1000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    player->RewardPlayerAndGroupAtEvent(me->GetEntry(), player);

                damage = me->GetHealth() - 1;
                EnterEvadeMode();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_TAUNKA_RAGE:
                        DoCastVictim(SPELL_TAUNKA_RAGE);
                        events.ScheduleEvent(EVENT_TAUNKA_RAGE, urand(20000, 25000));
                        break;
                    case EVENT_CHECK:
                        if (me->GetDistance(me->GetHomePosition()) > 10.0f)
                            EnterEvadeMode();
                        else
                            events.ScheduleEvent(EVENT_CHECK, 1000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_ghislania : public CreatureScript
{
public:
    npc_ghislania() : CreatureScript("npc_ghislania") { }

    enum
    {
        NPC_COSMETIC_TRIGGER            = 39519,

        QUEST_GHISLANIA                 = 25257,

        SPELL_COSMETIC_CHAINS           = 73964,

        SPELL_CHAIN_LIGHTNING           = 79913,
        SPELL_STATIC_BURST              = 76429,

        EVENT_CHAIN_LIGHTNING           = 1,
        EVENT_STATIC_BURST,
        EVENT_CHECK
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                creature->AI()->SetGUID(player->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_GHISLANIA) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, CHALLENGE_TEXT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            if (Creature* trigger = me->SummonCreature(NPC_COSMETIC_TRIGGER, GhislaniaTriggerPosition))
                trigger->CastSpell(me, SPELL_COSMETIC_CHAINS);

            Reset();
        }

        void Reset()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            events.Reset();
        }

        void SetGUID(ObjectGuid guid, int32 i = 0) override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                playerGUID = guid;
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                AttackStart(player);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 6000);
            events.ScheduleEvent(EVENT_STATIC_BURST, 15000);
            events.ScheduleEvent(EVENT_CHECK, 1000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    player->RewardPlayerAndGroupAtEvent(me->GetEntry(), player);

                damage = me->GetHealth() - 1;
                EnterEvadeMode();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CHAIN_LIGHTNING:
                        DoCastVictim(SPELL_CHAIN_LIGHTNING);
                        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(6000, 12000));
                        break;
                    case EVENT_STATIC_BURST:
                        DoCastVictim(SPELL_STATIC_BURST);
                        events.ScheduleEvent(EVENT_STATIC_BURST, urand(15000, 20000));
                        break;
                    case EVENT_CHECK:
                        if (me->GetDistance(me->GetHomePosition()) > 10.0f)
                            EnterEvadeMode();
                        else
                            events.ScheduleEvent(EVENT_CHECK, 1000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_injured_razor_hill_grunt : public CreatureScript
{
public:
    npc_injured_razor_hill_grunt() : CreatureScript("npc_injured_razor_hill_grunt") { }

    enum
    {
        QUEST_LOSS_REDUCTION            = 25179,
        NPC_INJURED_RAZOR_HILL_GRUNT    = 39270
    };

    void FollowPlayer(Creature* creature, Player* player)
    {
        creature->SetStandState(UNIT_STAND_STATE_STAND);
        creature->AI()->Talk(2, player);
        creature->GetMotionMaster()->Clear();
        creature->GetMotionMaster()->MoveFollow(player, frand(1.0f, 5.0f), frand(PET_FOLLOW_ANGLE, 2 * PET_FOLLOW_ANGLE));
        creature->m_Events.AddEvent(new DelayEventTalkTo(creature, 3, player->GetGUID(), false), creature->m_Events.CalculateTime(9000));
        creature->DespawnOrUnsummon(10000);
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        switch (player->GetQuestStatus(QUEST_LOSS_REDUCTION))
        {
            case QUEST_STATUS_INCOMPLETE:
                player->RewardPlayerAndGroupAtEvent(NPC_INJURED_RAZOR_HILL_GRUNT, player);
                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                FollowPlayer(creature, player);
                break;
            case QUEST_STATUS_NONE:
                if (Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_LOSS_REDUCTION))
                {
                    if (player->CanTakeQuest(quest, false))
                    {
                        creature->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                        player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, creature->GetGUID(), true);
                        FollowPlayer(creature, player);
                    }
                }
                break;
            default:
                break;
        }

        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), canTalk(true) { }

        void MoveInLineOfSight(Unit* who) override
        {
            if (canTalk && who->GetTypeId() == TYPEID_PLAYER && who->IsWithinDist(me, 10.0f) && me->getStandState() == UNIT_STAND_STATE_DEAD)
            {
                auto status = who->ToPlayer()->GetQuestStatus(QUEST_LOSS_REDUCTION);
                if (status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_NONE)
                {
                    Talk(me->getGender() == GENDER_FEMALE ? 1 : 0);
                    canTalk = false;
                    events.ScheduleEvent(1, 30000);
                }
            }
        }

        void Reset() override
        {
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent())
                canTalk = true;
        }

    private:
        EventMap events;
        bool canTalk;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_wayward_plainstrider : public CreatureScript
{
public:
    npc_wayward_plainstrider() : CreatureScript("npc_wayward_plainstrider") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), escaping(false) { }

        enum
        {
            SPELL_RUSHING_CHARGE            = 6268,
            SPELL_WATER_WALK                = 73757,

            NPC_SCARED_WAYWARD_KC           = 39336
        };

        void InitializeAI() override
        {
            escapePos = me->GetHomePosition();
            escapePos.m_positionX += 40.0f * cos(escapePos.GetOrientation());
            escapePos.m_positionY += 40.0f * sin(escapePos.GetOrientation());
            escapePos.m_positionZ = 17.882f;
        }

        void Reset()
        {
            escaping = false;
            me->RestoreFaction();
        }

        void EnterCombat(Unit* who) override
        {
            DoCast(who, SPELL_RUSHING_CHARGE);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!escaping && me->HealthBelowPctDamaged(40, damage))
            {
                damage = (me->GetMaxHealth() * 0.4) - 1;
                escaping = true;
                if (Player* player = me->GetLootRecipient())
                    player->RewardPlayerAndGroupAtEvent(NPC_SCARED_WAYWARD_KC, player);
                me->setFaction(35);
                me->CombatStop();
                me->StopMovingAndDisableMovementGenerators();
                me->CastSpell(me, SPELL_WATER_WALK, true);
                me->GetMotionMaster()->MoveSplinePoint(escapePos, 0.0f, false);
                me->DespawnOrUnsummon(me->GetSplineDuration());
            }
        }

        void EnterEvadeMode() override
        {
            if (escaping)
                return;

            ScriptedAI::EnterEvadeMode();
        }

    private:
        bool escaping;
        Position escapePos;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_raider_jhash : public CreatureScript
{
public:
    npc_raider_jhash() : CreatureScript("npc_raider_jhash") { }

    enum
    {
        QUEST_RIDING_ON                         = 25171,
        SPELL_SUMMON_DUROTAR_RIDING_WOLF        = 73678,
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
            player->CastSpell(player, SPELL_SUMMON_DUROTAR_RIDING_WOLF, true);
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_RIDING_ON) == QUEST_STATUS_COMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Can I catch a ride to Razor Hill?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }
};

class DelayEventMove : public BasicEvent
{
public:
    DelayEventMove(Creature* creature, uint32 eventId, ObjectGuid kerrGUID) : me(creature), m_event(eventId), m_kerrGUID(kerrGUID) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        switch (m_event)
        {
            case 0:
                if (Creature* kerr = ObjectAccessor::GetCreature(*me, m_kerrGUID))
                        kerr->GetMotionMaster()->MoveFollow(me, 1.5f, (float)M_PI);
                me->GetMotionMaster()->MoveSplinePath(1, false, false, 20.0f);
                me->m_Events.AddEvent(new DelayEventMove(me, 1, m_kerrGUID), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                break;
            case 1:
                me->PlayDirectSound(6319);
                me->m_Events.AddEvent(new DelayEventMove(me, 2, m_kerrGUID), me->m_Events.CalculateTime(4000));
                break;
            case 2:
                me->GetMotionMaster()->MoveSplinePath(2, false, false, 20.0f);
                me->DespawnOrUnsummon(me->GetSplineDuration());
                if (Creature* kerr = ObjectAccessor::GetCreature(*me, m_kerrGUID))
                    kerr->DespawnOrUnsummon(me->GetSplineDuration());
                break;
            default:
                break;
        }

        return true;
    }

private:
    Creature* me;
    uint32 m_event;
    ObjectGuid m_kerrGUID;
};

class npc_durotar_riding_wolf : public CreatureScript
{
public:
    npc_durotar_riding_wolf() : CreatureScript("npc_durotar_riding_wolf") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_SUMMON_RADIER_KERR        = 76496
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->CastSpell(me, SPELL_SUMMON_RADIER_KERR, true);
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->SetFacingToObject(me);
            summoned->SetSpeed(MOVE_RUN, 2.7f, true);
            me->m_Events.AddEvent(new DelayEventMove(me, 0, summoned->GetGUID()), me->m_Events.CalculateTime(2000));
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position KudoPositions[2] =
{
    { 1321.635f, -4770.257f, 24.10884f, 5.777040f },
    { 1327.740f, -4772.847f, 24.85069f, 2.583087f }
};

class npc_shin_stonepillar : public CreatureScript
{
public:
    npc_shin_stonepillar() : CreatureScript("npc_shin_stonepillar") { }

    enum
    {
        QUEST_THE_WOLF_AND_THE_KODO         = 25205,
        SPELL_SUMMON_THE_WOLF               = 73840,
        SPELL_QUEST_INVIS                   = 73919
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
            player->CastSpell(player, SPELL_SUMMON_THE_WOLF, true);
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_THE_WOLF_AND_THE_KODO) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Can you tell me your fable, Shin?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }
};

class npc_the_wolf : public CreatureScript
{
public:
    npc_the_wolf() : CreatureScript("npc_the_wolf") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_QUEST_INVIS       = 73919,
            SPELL_HURTING           = 73841,
            NPC_KUDO                = 39365
        };

        void IsSummonedBy(Unit* summoner) override
        {
            ObjectGuid kudoGUID;

            for (uint8 i = 0; i < 2; i++)
            {
                if (Creature* kudo = me->SummonCreature(NPC_KUDO, KudoPositions[i], TEMPSUMMON_TIMED_DESPAWN, 600000))
                {
                    if (i == 0)
                        kudoGUID = kudo->GetGUID();

                    if (i == 1 && kudo->IsAIEnabled())
                    {
                        kudo->AI()->SetGUID(kudoGUID, 0);
                        kudo->AI()->SetGUID(me->GetGUID(), 1);
                        kudo->AI()->SetGUID(summoner->GetGUID(), 2);
                    }

                    kudo->setActive(true);
                    kudo->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
                }
            }

            Talk(0, summoner->GetGUID(), true);
            me->CastSpell(me, SPELL_QUEST_INVIS, true);
            summoner->CastSpell(summoner, SPELL_QUEST_INVIS, true);
            me->CastSpell(me, SPELL_HURTING, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_twatk_kudo : public CreatureScript
{
public:
    npc_twatk_kudo() : CreatureScript("npc_twatk_kudo") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_QUEST_INVIS       = 73919,
            SPELL_RUMBLING_HOOVES   = 73868,

            EVENT_KILL_KUDO         = 1,
            EVENT_KILL_WOLF,
            EVENT_PERIODIC_CHECK
        };

        void InitializeAI() override
        {
            DoCast(me, SPELL_QUEST_INVIS);
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_SPELL_CAST);
        }

        void SetGUID(ObjectGuid guid, int32 i = 0) override
        {
            switch (i)
            {
                case 0:
                    otherKudoGUID = guid;
                    break;
                case 1:
                    wolfGUID = guid;
                    break;
                case 2:
                    playerGUID = guid;
                    events.ScheduleEvent(EVENT_PERIODIC_CHECK, 1000);
                    break;
            }
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetGUID() == wolfGUID && who->IsWithinDist(me, 15.0f))
            {
                if (Vehicle* veh = who->GetVehicleKit())
                {
                    if (Unit* passenger = veh->GetPassenger(0))
                    {
                        passenger->EnterVehicle(who, 1);
                        sCreatureTextMgr->SendChat(who->ToCreature(), 1, passenger->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, true, 0.0f);
                        events.ScheduleEvent(EVENT_KILL_KUDO, 5000);
                    }
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_KILL_KUDO:
                        if (Creature* otherKudo = ObjectAccessor::GetCreature(*me, otherKudoGUID))
                            otherKudo->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                        if (Creature* wolf = ObjectAccessor::GetCreature(*me, wolfGUID))
                        {
                            if (Vehicle* veh = wolf->GetVehicleKit())
                            {
                                if (Unit* passenger = veh->GetPassenger(1))
                                {
                                    sCreatureTextMgr->SendChat(wolf, 2, passenger->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, true, 0.0f);
                                    me->PlayDirectSound(775, passenger->ToPlayer());
                                }
                            }

                            Position pos = me->GetNearPosition(2.0f, me->GetRelativeAngle(wolf));
                            wolf->GetMotionMaster()->MoveSplinePoint(pos);
                        }
                        
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        me->SetStandState(UNIT_STAND_STATE_DEAD);
                        events.ScheduleEvent(EVENT_KILL_WOLF, 6000);
                        break;
                    case EVENT_KILL_WOLF:
                        if (Creature* otherKudo = ObjectAccessor::GetCreature(*me, otherKudoGUID))
                        {
                            if (Creature* wolf = ObjectAccessor::GetCreature(*me, wolfGUID))
                            {
                                if (Vehicle* veh = wolf->GetVehicleKit())
                                {
                                    if (Unit* passenger = veh->GetPassenger(1))
                                    {
                                        if (Player* player = passenger->ToPlayer())
                                            player->KilledMonsterCredit(me->GetEntry());
                                        sCreatureTextMgr->SendChat(wolf, 3, passenger->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, true, 0.0f);
                                        otherKudo->CastSpell(wolf, SPELL_RUMBLING_HOOVES);
                                    }
                                }
                                wolf->DespawnOrUnsummon(8000);
                            }
                        }
                        break;
                    case EVENT_PERIODIC_CHECK:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            if (player->GetVehicle() && player->GetVehicle()->GetCreatureEntry() == 39364)
                            {
                                events.ScheduleEvent(EVENT_PERIODIC_CHECK, 1000);
                                break;
                            }

                            player->RemoveAurasDueToSpell(SPELL_QUEST_INVIS);
                            player->NearTeleportTo(1288.550f, -4336.676f, 34.033f, 3.109643f);
                            DespawnCreature(otherKudoGUID);
                            me->DespawnOrUnsummon();
                        }
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid otherKudoGUID;
        ObjectGuid wolfGUID;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class spell_the_wolf_dash : public SpellScriptLoader
{
public:
    spell_the_wolf_dash() : SpellScriptLoader("spell_the_wolf_dash") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScriptEffect(SpellEffIndex effIndex)
        {
            if (Player* target = GetHitPlayer())
                if (Creature* caster = GetCreatureCaster())
                    sCreatureTextMgr->SendChat(caster, 4, target->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, true, 0.0f);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript *GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class npc_fizzle_darkclaw : public CreatureScript
{
public:
    npc_fizzle_darkclaw() : CreatureScript("npc_fizzle_darkclaw") { }

    enum
    {
        QUEST_FIZZLED                   = 25260,
        SPELL_REMOVE_FIZZLES_HAND       = 74024,
        GOSSIP_TEXT_1                   = 15661,
        GOSSIP_TEXT_2                   = 15662
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->PlayerTalkClass->ClearMenus();
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Attempt to remove Fizzle's Hand, then.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Give up.  This is too scary.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_2, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->PlayerTalkClass->SendCloseGossip();
                creature->CastSpell(player, SPELL_REMOVE_FIZZLES_HAND);
                break;
            default:
                player->PlayerTalkClass->SendCloseGossip();
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_FIZZLED) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Attempt to remove the orb.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(GOSSIP_TEXT_1, creature->GetGUID());
        return true;
    }
};

void AddSC_durotar()
{
    new npc_lazy_peon();
    new npc_lost_in_the_floods_telescope();
    new npc_watershed_patrol_questgivers();
    new npc_griswold_hanniston();
    new npc_gaur_icehorn();
    new npc_ghislania();
    new npc_injured_razor_hill_grunt();
    new npc_wayward_plainstrider();
    new npc_raider_jhash();
    new npc_durotar_riding_wolf();
    new npc_shin_stonepillar();
    new npc_the_wolf();
    new npc_twatk_kudo();
    new npc_fizzle_darkclaw();

    new spell_voodoo();
    new spell_attach_tether();
    new spell_thonks_spyglass();
    new spell_the_wolf_dash();
}

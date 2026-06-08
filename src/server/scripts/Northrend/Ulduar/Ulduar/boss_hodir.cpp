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

#include "ScriptMgr.h"
#include "ulduar.h"
#include "ObjectVisitors.hpp"

enum
{
    ACTION_I_HAVE_THE_COOLEST_FRIENDS   = -1,
    ACTION_CHEESE_THE_FREEZE            = -2,
    ACTION_ICE_BLOCK_REMOVED            = -3,
    ACTION_GETTING_COLD_IN_HERE_FAILED  = -4,
    ACTION_SHATTER_CHEST                = -5,

    DATA_GETTING_COLD_IN_HERE           = 29672968, // 2967, 2968 are achievement IDs
};

#define EXPEDITION_SIZE RAID_MODE<uint8>(4, 8)

enum
{
    NPC_TOR_GREYCLOUD                   = 32941,
    NPC_KAR_GREYCLOUD                   = 33333,
    NPC_EIVI_NIGHTFEATHER               = 33325,
    NPC_ELLIE_NIGHTFEATHER              = 32901,
    NPC_SPIRITWALKER_TARA               = 33332,
    NPC_SPIRITWALKER_YONA               = 32950,
    NPC_ELEMENTALIST_MAHFUUN            = 33328,
    NPC_ELEMENTALIST_AVUUN              = 32900,
    NPC_AMIRA_BLAZEWEAVER               = 33331,
    NPC_VEESHA_BLAZEWEAVER              = 32946,
    NPC_MISSY_FLAMECUFFS                = 32893,
    NPC_SISSY_FLAMECUFFS                = 33327,
    NPC_BATTLE_PRIEST_ELIZA             = 32948,
    NPC_BATTLE_PRIEST_GINA              = 33330,
    NPC_FIELD_MEDIC_PENNY               = 32897,
    NPC_FIELD_MEDIC_JESSI               = 33326,
};

struct ExpeditionEntry
{
    uint32 allianceEntry;
    uint32 hordeEntry;

    ExpeditionEntry(uint32 allianceEntry_, uint32 hordeEntry_)
        : allianceEntry(allianceEntry_)
        , hordeEntry(hordeEntry_)
    { }
};

ExpeditionEntry const ExpeditionCreatures[8] =
{
    { NPC_FIELD_MEDIC_PENNY, NPC_BATTLE_PRIEST_ELIZA },
    { NPC_EIVI_NIGHTFEATHER, NPC_TOR_GREYCLOUD },
    { NPC_ELEMENTALIST_MAHFUUN, NPC_SPIRITWALKER_TARA },
    { NPC_MISSY_FLAMECUFFS, NPC_AMIRA_BLAZEWEAVER },
    { NPC_FIELD_MEDIC_JESSI, NPC_BATTLE_PRIEST_GINA },
    { NPC_ELLIE_NIGHTFEATHER, NPC_KAR_GREYCLOUD },
    { NPC_ELEMENTALIST_AVUUN, NPC_SPIRITWALKER_YONA },
    { NPC_SISSY_FLAMECUFFS, NPC_VEESHA_BLAZEWEAVER },
};

Position const ExpeditionSP[8] =
{
    { 1983.75f, -243.36f, 432.767f, 1.57f }, // Field Medic Penny    &&  Battle-Priest Eliza
    { 1999.90f, -230.49f, 432.767f, 1.57f }, // Eivi Nightfeather    &&  Tor Greycloud
    { 2010.06f, -243.45f, 432.767f, 1.57f }, // Elementalist Mahfuun &&  Spiritwalker Tara
    { 2021.12f, -236.65f, 432.767f, 1.57f }, // Missy Flamecuffs     &&  Amira Blazeweaver
    { 2028.10f, -244.66f, 432.767f, 1.57f }, // Field Medic Jessi    &&  Battle-Priest Gina
    { 2014.18f, -232.80f, 432.767f, 1.57f }, // Ellie Nightfeather   &&  Kar Greycloud
    { 1992.90f, -237.54f, 432.767f, 1.57f }, // Elementalist Avuun   &&  Spiritwalker Yona
    { 1976.60f, -233.53f, 432.767f, 1.57f }, // Sissy Flamecuffs     &&  Veesha Blazeweaver
};

const Position StalkerSP = { 2000.780029f, -232.255005f, 432.760986f, 0.017453f };

class boss_hodir : public CreatureScript
{
    public:
        boss_hodir() : CreatureScript("boss_hodir") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HODIR) { }

            enum
            {
                EVENT_FREEZE                = 1,
                EVENT_FLASH_FREEZE          = 2,
                EVENT_ICICLE                = 4,
                EVENT_BLOWS                 = 5,
                EVENT_BERSERK               = 6,

                SPELL_FROZEN_BLOWS          = 62478,
                SPELL_FLASH_FREEZE          = 61968,
                SPELL_FLASH_FREEZE_VISUAL   = 62148,
                SPELL_BITING_COLD           = 62038,
                SPELL_FREEZE                = 62469,
                SPELL_ICICLE                = 62227,
                SPELL_ICICLE_SNOWDRIFT      = 62476,
                SPELL_BERSERK               = 47008,
                SPELL_KILL_CREDIT           = 64899,
                SPELL_BIRTH_VISUAL          = 40031,
                SPELL_BLOCK_OF_ICE          = 61969,
                SPELL_BITING_COLD_TRIGGERED = 62039,

                NPC_SNOWPACKED_ICICLE       = 33174,
                NPC_STALKER                 = 30298,

                ACTION_OUNTRO_TELEPORT      = 1,

                SAY_AGGRO                   = 0,
                SAY_SLAY                    = 1,
                SAY_FLASH_FREEZE            = 2,
                SAY_STALACTITE              = 3,
                SAY_DEATH                   = 4,
                SAY_BERSERK                 = 5,
                SAY_HARD_MODE_FAILED        = 6,
                EMOTE_FREEZE                = 7,
                EMOTE_BLOWS                 = 8,
            };

            GuidList expedition;
            ObjectGuid stalkerGUID;

            bool gettingColdInHere;
            bool cheeseTheFreeze;
            bool iHaveTheCoolestFriends;
            bool iCouldSayThatThisCacheWasRare;

            void InitializeAI() override
            {
                me->SetReactState(REACT_DEFENSIVE);

                if (Creature* stalker = me->SummonCreature(30298, StalkerSP))
                    stalkerGUID = stalker->GetGUID();

                Reset();
            }

            void Reset() override
            {
                _Reset();
                gettingColdInHere = true;
                cheeseTheFreeze = true;
                iHaveTheCoolestFriends = true;
                iCouldSayThatThisCacheWasRare = true;
                DespawnCreatureContainer(expedition);
                instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOCK_OF_ICE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BITING_COLD_TRIGGERED);

                if (instance->GetOwnerTeam() == ALLIANCE)
                {
                    for (uint8 i = 0; i < EXPEDITION_SIZE; ++i)
                        if (Creature* member = me->SummonCreature(ExpeditionCreatures[i].allianceEntry, ExpeditionSP[i]))
                            expedition.push_back(member->GetGUID());
                }
                else
                {
                    for (uint8 i = 0; i < EXPEDITION_SIZE; ++i)
                        if (Creature* member = me->SummonCreature(ExpeditionCreatures[i].hordeEntry, ExpeditionSP[i]))
                            expedition.push_back(member->GetGUID());
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_FIELD_MEDIC_PENNY:
                    case NPC_BATTLE_PRIEST_ELIZA:
                    case NPC_EIVI_NIGHTFEATHER:
                    case NPC_TOR_GREYCLOUD:
                    case NPC_ELEMENTALIST_MAHFUUN:
                    case NPC_SPIRITWALKER_TARA:
                    case NPC_MISSY_FLAMECUFFS:
                    case NPC_AMIRA_BLAZEWEAVER:
                    case NPC_FIELD_MEDIC_JESSI:
                    case NPC_BATTLE_PRIEST_GINA:
                    case NPC_ELLIE_NIGHTFEATHER:
                    case NPC_KAR_GREYCLOUD:
                    case NPC_ELEMENTALIST_AVUUN:
                    case NPC_SPIRITWALKER_YONA:
                    case NPC_SISSY_FLAMECUFFS:
                    case NPC_VEESHA_BLAZEWEAVER:
                    case NPC_STALKER:
                        return;
                    case NPC_SNOWPACKED_ICICLE:
                        summoned->CastSpell(summoned, SPELL_BIRTH_VISUAL, false);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_I_HAVE_THE_COOLEST_FRIENDS:
                        iHaveTheCoolestFriends = false;
                        break;
                    case ACTION_CHEESE_THE_FREEZE:
                        cheeseTheFreeze = false;
                        break;
                    case ACTION_START_ENCOUNTER:
                        {
                            if (!me->IsInCombat())
                                me->SetInCombatWithZone();
                        }
                        break;
                    case ACTION_HODIR_FLASH_FREEZE:
                        {
                            if (Creature* stalker = ObjectAccessor::GetCreature(*me, stalkerGUID))
                                stalker->CastSpell(stalker, SPELL_FLASH_FREEZE_VISUAL, false);

                            events.ScheduleEvent(EVENT_FLASH_FREEZE, urand(25000, 35000));
                        }
                        break;
                    case ACTION_GETTING_COLD_IN_HERE_FAILED:
                        gettingColdInHere = false;
                        break;
                    case ACTION_SHATTER_CHEST:
                        Talk(SAY_HARD_MODE_FAILED);
                        iCouldSayThatThisCacheWasRare = false;
                        instance->SetData(DATA_HODIR_RARE_CACHE, 0);
                        break;
                    case ACTION_OUNTRO_TELEPORT:
                        me->CastSpell(me, 62940, false);
                        me->DespawnOrUnsummon(1500);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                me->CastSpell(me, SPELL_BITING_COLD, false);
                me->CastSpell(me, SPELL_ICICLE, false);
                events.ScheduleEvent(EVENT_FREEZE, 25000);
                events.ScheduleEvent(EVENT_BLOWS, urand(60000, 65000));
                events.ScheduleEvent(EVENT_FLASH_FREEZE, 45000);
                events.ScheduleEvent(EVENT_BERSERK, 480000);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (instance->GetBossState(BOSS_HODIR) != DONE)
                    {
                        _JustDied();
                        Talk(SAY_DEATH);
                        DoCastAOE(SPELL_KILL_CREDIT);
                        me->SetReactState(REACT_PASSIVE);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->CastStop();
                        me->StopMoving();
                        me->DeleteThreatList();
                        me->CombatStop();
                        me->setFaction(35);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_TELEPORT), me->m_Events.CalculateTime(8500));
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BITING_COLD_TRIGGERED);
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOCK_OF_ICE);
                        instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());

                        if (Player* player = instance->GetValidLootRecipient())
                            player->RewardPlayerAndGroupAtKill(me, false);

                        for (auto guid : expedition)
                            if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                                if (member->IsAIEnabled())
                                    member->AI()->DoAction(ACTION_DONE_ENCOUNTER);

                        expedition.clear();

                        if (iCouldSayThatThisCacheWasRare)
                            instance->SetData(DATA_HODIR_RARE_CACHE, 1);
                    }
                }
            }

            bool AnyPlayerAlive()
            {
                auto const& threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                        if (target->GetTypeId() == TYPEID_PLAYER && target->IsAlive())
                            return true;

                EnterEvadeMode();
                return false;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !AnyPlayerAlive())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FREEZE:
                            DoCastAOE(SPELL_FREEZE);
                            events.ScheduleEvent(EVENT_FREEZE, urand(30000, 45000));
                            break;
                        case EVENT_FLASH_FREEZE:
                            Talk(SAY_FLASH_FREEZE);
                            Talk(EMOTE_FREEZE);
                            me->CastSpell((Unit*)NULL, SPELL_ICICLE_SNOWDRIFT, false);
                            me->CastSpell(me, SPELL_FLASH_FREEZE, false);
                            break;
                        case EVENT_BLOWS:
                            Talk(SAY_STALACTITE);
                            Talk(EMOTE_BLOWS);
                            DoCast(me, SPELL_FROZEN_BLOWS);
                            events.ScheduleEvent(EVENT_BLOWS, urand(60000, 65000));
                            break;
                        case EVENT_BERSERK:
                            Talk(SAY_BERSERK);
                            DoCast(me, SPELL_BERSERK, true);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct hodir_expedition_ai : public ScriptedAI
{
    hodir_expedition_ai(Creature* creature)
        : ScriptedAI(creature)
        , summons(creature)
    { }

    enum
    {
        SPELL_SUMMON_FLASH_FREEZE_HELPER    = 61989,
        SPELL_FLASH_FREEZE_HELPER           = 61990,

        NPC_ICE_BLOCK                       = 32938,
        NPC_FLASH_FREEZE                    = 32926,
    };

    SummonList summons;
    EventMap events;

    void InitializeAI() override
    {
        ASSERT(me->IsSummon());
        SetCombatMovement(false);
        Reset();
    }

    void Reset() override
    {
        events.Reset();
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->CastSpell((Unit*)NULL, SPELL_SUMMON_FLASH_FREEZE_HELPER, false);
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_DONE_ENCOUNTER)
        {
            static const Emote emotes[3] =
            {
                EMOTE_ONESHOT_CHEER_NO_SHEATHE,
                EMOTE_ONESHOT_DANCE,
                EMOTE_ONESHOT_SALUTE_NO_SHEATH,
            };

            me->HandleEmoteCommand(emotes[urand(0, 2)]);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->RemoveAllAurasOnEvade();
            me->setFaction(35);
            me->DeleteThreatList();
            me->CombatStop(true);
            events.Reset();
        }
    }

    void JustSummoned(Creature* summoned) override
    {
        switch (summoned->GetEntry())
        {
            case NPC_ICE_BLOCK:
                summoned->SetReactState(REACT_PASSIVE);
                summoned->CastSpell(summoned, 62878, true);
            case NPC_FLASH_FREEZE:
                summoned->CastSpell(me, SPELL_FLASH_FREEZE_HELPER, true);
                break;
        }

        summons.Summon(summoned);
    }

    void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
    {
        switch (summoned->GetEntry())
        {
            case NPC_ICE_BLOCK:
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            case NPC_FLASH_FREEZE:
                {
                    me->SetReactState(REACT_AGGRESSIVE);

                    if (InstanceScript* instance = me->GetInstanceScript())
                        if (Creature* hodir = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_HODIR)))
                            AttackStart(hodir);
                }
                break;
        }
    }

    void OnDespawn() override
    {
        summons.DespawnAll();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->DoAction(ACTION_I_HAVE_THE_COOLEST_FRIENDS);

        events.Reset();
    }
};

class npc_hodir_priest : public CreatureScript
{
    public:
        npc_hodir_priest() : CreatureScript("npc_hodir_priest") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        };

        struct creature_script_impl : public hodir_expedition_ai
        {
            creature_script_impl(Creature* creature) : hodir_expedition_ai(creature) { }

            enum
            {
                EVENT_HEAL          = 1,
                EVENT_DISPEL_MAGIC  = 2,
                EVENT_SMITE         = 3,

                SPELL_SMITE         = 61923,
                SPELL_GREAT_HEAL    = 62809,
                SPELL_DISPEL_MAGIC  = 63499,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SMITE, 0);
                events.ScheduleEvent(EVENT_HEAL, urand(4000, 8000));
                events.ScheduleEvent(EVENT_DISPEL_MAGIC, urand(10000, 20000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_HEAL:
                            DoCastAOE(SPELL_GREAT_HEAL);
                            events.ScheduleEvent(EVENT_HEAL, urand(4000, 8000));
                            break;
                        case EVENT_SMITE:
                            me->CastSpell(me->GetVictim(), SPELL_SMITE, false);
                            events.ScheduleEvent(EVENT_SMITE, 2000);
                            break;
                        case EVENT_DISPEL_MAGIC:
                            me->CastSpell((Unit*)NULL, SPELL_DISPEL_MAGIC, false);
                            events.ScheduleEvent(EVENT_DISPEL_MAGIC, urand(10000, 20000));
                            break;
                    }
                }
            }
        };
};

class npc_hodir_shaman : public CreatureScript
{
    public:
        npc_hodir_shaman() : CreatureScript("npc_hodir_shaman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        };

        struct creature_script_impl : public hodir_expedition_ai
        {
            creature_script_impl(Creature* creature) : hodir_expedition_ai(creature) { }

            enum
            {
                EVENT_LAVA_BURST        = 1,
                EVENT_STORM_CLOUD       = 2,

                SPELL_LAVA_BURST        = 61924,
                SPELL_STORM_CLOUD       = 65123,
                SPELL_STORM_CLOUD_25    = 65133,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_LAVA_BURST, 0);
                events.ScheduleEvent(EVENT_STORM_CLOUD, urand(10000, 12500));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_LAVA_BURST:
                            DoCastVictim(SPELL_LAVA_BURST);
                            events.ScheduleEvent(EVENT_LAVA_BURST, 2500);
                            break;
                        case EVENT_STORM_CLOUD:
                            {
                                std::list<Unit*> m_targets;
                                Trinity::AnyFriendlyUnitInObjectRangeCheck checker(me, me, 100.f, true);
                                Trinity::UnitListSearcher<Trinity::AnyFriendlyUnitInObjectRangeCheck> searcher(me, m_targets, checker);
                                Trinity::VisitAllNearbyObjects(me, 100.0f, searcher);

                                if (!m_targets.empty())
                                {
                                    if (Unit* target = Trinity::Containers::SelectRandomContainerElement(m_targets))
                                        me->CastCustomSpell(RAID_MODE(SPELL_STORM_CLOUD, SPELL_STORM_CLOUD_25), SPELLVALUE_AURA_STACK, RAID_MODE(4, 6), target, false);
                                }

                                events.ScheduleEvent(EVENT_STORM_CLOUD, urand(30000, 40000));
                            }
                            break;
                    }
                }
            }
        };
};

class npc_hodir_druid : public CreatureScript
{
    public:
        npc_hodir_druid() : CreatureScript("npc_hodir_druid") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        };

        struct creature_script_impl : public hodir_expedition_ai
        {
            creature_script_impl(Creature* creature) : hodir_expedition_ai(creature) { }

            enum
            {
                EVENT_WRATH     = 1,
                EVENT_STARLIGHT = 2,

                SPELL_WRATH     = 62793,
                SPELL_STARLIGHT = 62807,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_WRATH, 0);
                events.ScheduleEvent(EVENT_STARLIGHT, urand(15000, 17500));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_WRATH:
                            me->CastSpell(me->GetVictim(), SPELL_WRATH, false);
                            events.ScheduleEvent(EVENT_WRATH, 1500);
                            break;
                        case EVENT_STARLIGHT:
                            DoCast(me, SPELL_STARLIGHT, false);
                            events.ScheduleEvent(EVENT_STARLIGHT, urand(25000, 35000));
                            break;
                    }
                }
            }
        };
};

class npc_hodir_mage : public CreatureScript
{
    public:
        npc_hodir_mage() : CreatureScript("npc_hodir_mage") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        };

        struct creature_script_impl : public hodir_expedition_ai
        {
            creature_script_impl(Creature* creature)
                : hodir_expedition_ai(creature)
                , fireCount(0)
            { }

            enum
            {
                EVENT_FIREBALL      = 1,
                EVENT_CONJURE_FIRE  = 2,
                EVENT_MELT_ICE      = 3,

                SPELL_FIREBALL      = 61909,
                SPELL_CONJURE_FIRE  = 62823,
                SPELL_MELT_ICE      = 64528,
                SPELL_TOASTY_FIRE   = 62821,

                GO_TOASTY_FIRE      = 194300,

                NPC_TOASTY_FIRE     = 33342,
            };

            uint8 fireCount;

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_FIREBALL, 0);
                events.ScheduleEvent(EVENT_MELT_ICE, 5000);
                events.ScheduleEvent(EVENT_CONJURE_FIRE, urand(10000, 12500));
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_TOASTY_FIRE)
                    summoned->CastSpell((Unit*)NULL, SPELL_TOASTY_FIRE, false);

                hodir_expedition_ai::JustSummoned(summoned);
            }

            void SummonedCreatureDespawn(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_TOASTY_FIRE)
                {
                    if (fireCount)
                        --fireCount;

                    if (GameObject* toastyFire = summoned->FindNearestGameObject(GO_TOASTY_FIRE, 10.f))
                        toastyFire->Delete();

                    summons.Despawn(summoned);
                }
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_FIREBALL:
                            me->CastSpell(me->GetVictim(), SPELL_FIREBALL, false);
                            events.ScheduleEvent(EVENT_FIREBALL, 3000);
                            break;
                        case EVENT_CONJURE_FIRE:
                            {
                                if (fireCount < RAID_MODE(2, 4))
                                {
                                    ++fireCount;
                                    me->CastSpell(me, SPELL_CONJURE_FIRE, false);
                                }

                                events.ScheduleEvent(EVENT_CONJURE_FIRE, urand(15000, 30000));
                            }
                            break;
                        case EVENT_MELT_ICE:
                            {
                                if (Creature* ice = me->FindNearestCreature(NPC_ICE_BLOCK, 50.f))
                                {
                                    me->CombatStart(ice);
                                    me->AddThreat(ice, 0.f);
                                    ice->AddThreat(me, 0.f);

                                    me->CastSpell(ice, SPELL_MELT_ICE, false);
                                    events.ScheduleEvent(EVENT_MELT_ICE, 11000);
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_hodir_flash_freeze : public CreatureScript
{
    public:
        npc_hodir_flash_freeze() : CreatureScript("npc_hodir_flash_freeze") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_BLOCK_OF_ICE  = 61969,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                if (summoner->GetTypeId() == TYPEID_PLAYER)
                {
                    AttackStart(summoner);
                    DoCast(summoner, SPELL_BLOCK_OF_ICE, false);

                    if (InstanceScript* instance = me->GetInstanceScript())
                        if (Creature* Hodir = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_HODIR)))
                            Hodir->AI()->DoAction(ACTION_CHEESE_THE_FREEZE);
                }
            }

            void UpdateAI(uint32 diff) override { }
        };
};

enum
{
    SPELL_ICICLE_DAMAGE     = 62236,
    SPELL_SNOWDRIFT_DAMAGE  = 62460,
};

class npc_hodir_icicle : public CreatureScript
{
    public:
        npc_hodir_icicle(const char* scriptName, uint32 icecleDamageSpell)
            : CreatureScript(scriptName)
            , m_icecleDamageSpell(icecleDamageSpell)
        { }

    private:
        uint32 m_icecleDamageSpell;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature, m_icecleDamageSpell);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 icecleDamageSpell)
                : ScriptedAI(creature)
                , m_icecleDamageSpell(icecleDamageSpell)
            { }

            enum
            {
                ACTION_ICICLE               = 1,

                SPELL_ICICLE_FALL_VISUAL    = 69428,
            };

            uint32 m_icecleDamageSpell;

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ICICLE), me->m_Events.CalculateTime(3000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ICICLE)
                {
                    me->CastSpell(me, m_icecleDamageSpell, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    me->CastSpell(me, SPELL_ICICLE_FALL_VISUAL, false);
                }
            }
        };
};

class spell_hodir_biting_cold : public SpellScriptLoader
{
    public:
        spell_hodir_biting_cold() : SpellScriptLoader("spell_hodir_biting_cold") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : ticksWithNoMovement(0)
            { }

        private:
            uint8 ticksWithNoMovement;
            Position oldTargetPos;

            enum
            {
                SPELL_BITING_COLD_TRIGGERED = 62039,
            };

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    oldTargetPos.Relocate(target);
            }

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    if ((oldTargetPos != *target) || target->IsFalling() || target->HasUnitState(UNIT_STATE_JUMPING))
                    {
                        ticksWithNoMovement = 0;
                        oldTargetPos.Relocate(target);
                    }
                    else
                    {
                        ++ticksWithNoMovement;

                        if (ticksWithNoMovement >= 4)
                        {
                            ticksWithNoMovement = 0;
                            target->CastSpell(target, SPELL_BITING_COLD_TRIGGERED, true, NULL, NULL, caster->GetGUID());
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_hodir_biting_cold_dot : public SpellScriptLoader
{
    public:
        spell_hodir_biting_cold_dot() : SpellScriptLoader("spell_hodir_biting_cold_dot") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_BITING_COLD_TRIGGERED = 62039,
                SPELL_BITING_COLD_DAMAGE    = 62188,
            };

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    uint8 stackAmount = GetStackAmount();
                    int32 damage = int32(200 * std::pow(2.f, GetStackAmount()));
                    target->CastCustomSpell(target, SPELL_BITING_COLD_DAMAGE, &damage, NULL, NULL, true, NULL, aurEff, caster->GetGUID());

                    if (stackAmount > 2 && caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_GETTING_COLD_IN_HERE_FAILED);

                    if (target->isMoving())
                        if (Aura* aura = GetAura())
                            aura->ModStackAmount(-1);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_hodir_dispel_magic : public SpellScriptLoader
{
    public:
        spell_hodir_dispel_magic() : SpellScriptLoader("spell_hodir_dispel_magic") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_hodir_storm_power : public SpellScriptLoader
{
    public:
        spell_hodir_storm_power() : SpellScriptLoader("spell_hodir_storm_power") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect()
            {
                if (Unit* caster = GetCaster())
                    if (SpellInfo const* spellInfo = GetTriggeringSpell())
                        if (Aura* aura = caster->GetAura(spellInfo->Id))
                            aura->ModStackAmount(-1);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::ExtraEffect);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_hodir_icicle_targeting : public SpellScriptLoader
{
    public:
        spell_hodir_icicle_targeting() : SpellScriptLoader("spell_hodir_icicle_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(Trinity::UnitAuraCheck(true, 62234));

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].CalcValue(), true);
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

class spell_hodir_flash_freeze : public SpellScriptLoader
{
    public:
        spell_hodir_flash_freeze() : SpellScriptLoader("spell_hodir_flash_freeze") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_FLASH_FREEZE_KILL     = 62226,
                SPELL_BLOCK_OF_ICE          = 61969,
                SPELL_FLASH_FREEZE_HELPER   = 61990,
                SPELL_SUMMON_BLOCK_OF_ICE   = 61970,
            };

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->HasAura(SPELL_FLASH_FREEZE_HELPER) || target->HasAura(SPELL_BLOCK_OF_ICE))
                        if (Unit* caster = GetCaster())
                            caster->CastSpell(target, SPELL_FLASH_FREEZE_KILL, true);
            }

            void OnPeriodic(AuraEffect const* aurEff)
            {
                if (aurEff->GetTickNumber() == 1)
                    if (Unit* target = GetTarget())
                        target->CastSpell(target, SPELL_SUMMON_BLOCK_OF_ICE, true);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_hodir_flash_freeze_stun : public SpellScriptLoader
{
    public:
        spell_hodir_flash_freeze_stun() : SpellScriptLoader("spell_hodir_flash_freeze_stun") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (Creature* freeze = caster->ToCreature())
                        if (freeze->IsAlive())
                            freeze->DespawnOrUnsummon(500);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_hodir_shatter_chest : public SpellScriptLoader
{
    public:
        spell_hodir_shatter_chest() :  SpellScriptLoader("spell_hodir_shatter_chest") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    if (Unit* caster = GetCaster())
                        if (caster->IsAIEnabled())
                            caster->GetAI()->DoAction(ACTION_SHATTER_CHEST);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_hodir_hit_by_ice : public SpellScriptLoader
{
    public:
        spell_hodir_hit_by_ice() : SpellScriptLoader("spell_hodir_hit_by_ice") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->DespawnOrUnsummon();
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

void AddSC_boss_hodir()
{
    new boss_hodir();
    new npc_hodir_priest();
    new npc_hodir_shaman();
    new npc_hodir_druid();
    new npc_hodir_mage();
    new npc_hodir_icicle("npc_hodir_icicle", SPELL_ICICLE_DAMAGE);
    new npc_hodir_icicle("npc_hodir_snowpacked_icicle", SPELL_SNOWDRIFT_DAMAGE);
    new npc_hodir_flash_freeze();

    new spell_hodir_biting_cold();
    new spell_hodir_biting_cold_dot();
    new spell_hodir_dispel_magic();
    new spell_hodir_storm_power();
    new spell_hodir_icicle_targeting();
    new spell_hodir_flash_freeze();
    new spell_hodir_flash_freeze_stun();
    new spell_hodir_shatter_chest();
    new spell_hodir_hit_by_ice();
}

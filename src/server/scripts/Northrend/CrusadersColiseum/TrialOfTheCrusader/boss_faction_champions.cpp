/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "trial_of_the_crusader.h"

enum AIs
{
    AI_MELEE                            = 0,
    AI_RANGED                           = 1,
    AI_HEALER                           = 2,
    AI_PET                              = 3,
};

enum
{
    TYPE_ATTACKER                       = 100,
};

enum Yells
{
    SAY_KILL_PLAYER                     = 6,
};

const uint32 HordeHealerEntry[4]=
{
    NPC_HORDE_DRUID_RESTORATION,
    NPC_HORDE_PALADIN_HOLY,
    NPC_HORDE_PRIEST_DISCIPLINE,
    NPC_HORDE_SHAMAN_RESTORATION,
};

const uint32 AllianceHealerEntry[4] =
{
    NPC_ALLIANCE_DRUID_RESTORATION,
    NPC_ALLIANCE_PALADIN_HOLY,
    NPC_ALLIANCE_PRIEST_DISCIPLINE,
    NPC_ALLIANCE_SHAMAN_RESTORATION,
};

const uint32 HordeDamagerEntry[6] =
{
    NPC_HORDE_DEATH_KNIGHT,
    NPC_HORDE_HUNTER,
    NPC_HORDE_MAGE,
    NPC_HORDE_ROGUE,
    NPC_HORDE_WARLOCK,
    NPC_HORDE_WARRIOR,
};

const uint32 AllianceDamagerEntry[6] =
{
    NPC_ALLIANCE_DEATH_KNIGHT,
    NPC_ALLIANCE_HUNTER,
    NPC_ALLIANCE_MAGE,
    NPC_ALLIANCE_ROGUE,
    NPC_ALLIANCE_WARLOCK,
    NPC_ALLIANCE_WARRIOR,
};

const Position ChampionsHordeSP[10] =
{
    { 621.2587f, 117.7257f, 418.3172f, 2.7925f },
    { 622.3611f, 111.6910f, 419.7859f, 2.7052f },
    { 629.0052f, 124.1684f, 421.6274f, 2.9147f },
    { 615.6493f, 108.3715f, 418.3178f, 2.6179f },
    { 619.1042f, 101.3316f, 421.6216f, 2.5481f },
    { 622.1754f, 123.8108f, 418.3155f, 2.8797f },
    { 628.1614f, 117.3698f, 421.6072f, 2.8099f },
    { 618.1389f, 105.3819f, 419.7860f, 2.6005f },
    { 615.3229f, 95.75000f, 421.6233f, 2.4609f },
    { 622.9566f, 107.0000f, 421.6193f, 2.6529f },
};

const Position ChampionsHordeJumpPos[10] =
{
    { 601.7170f, 115.5764f, 395.2878f, 2.583242f },
    { 596.1893f, 123.8628f, 394.7105f, 2.696199f },
    { 592.4132f, 112.4774f, 394.6845f, 2.391677f },
    { 597.9983f, 130.1163f, 394.7290f, 2.876138f },
    { 594.3698f, 118.0330f, 394.6773f, 2.535275f },
    { 607.0208f, 134.5417f, 394.8365f, 3.027785f },
    { 599.9219f, 135.9340f, 394.7423f, 3.043500f },
    { 605.4236f, 128.2292f, 395.2884f, 2.879054f },
    { 599.4618f, 109.5885f, 395.2884f, 2.449073f },
    { 603.8403f, 122.1007f, 394.8322f, 2.734921f },
};

const Position ChampionsAllianceSP[10] =
{
    { 505.691f, 124.5938f, 418.315f, 0.279252f },
    { 508.244f, 98.03993f, 421.546f, 0.645771f },
    { 500.809f, 108.5556f, 421.531f, 0.471238f },
    { 501.770f, 121.9618f, 419.778f, 0.296706f },
    { 497.338f, 124.7743f, 421.595f, 0.244346f },
    { 511.052f, 94.81077f, 421.569f, 0.715585f },
    { 500.809f, 108.5556f, 421.531f, 0.471238f },
    { 510.069f, 111.7847f, 418.317f, 0.488692f },
    { 504.713f, 112.7118f, 419.797f, 0.436332f },
    { 510.208f, 103.7917f, 419.787f, 0.593411f },
};

const Position ChampionsAllianceJumpPos[10] =
{
    { 531.399f, 125.6302f, 394.708f, 0.410169f },
    { 535.468f, 113.0122f, 394.660f, 0.760040f },
    { 528.958f, 131.4705f, 394.729f, 0.230108f },
    { 519.920f, 134.2847f, 395.289f, 0.120172f },
    { 526.416f, 137.4653f, 394.749f, 0.055852f },
    { 526.309f, 116.6667f, 394.833f, 0.552809f },
    { 521.901f, 128.4879f, 394.832f, 0.260276f },
    { 528.107f, 111.0573f, 395.288f, 0.679318f },
    { 524.237f, 122.4115f, 394.819f, 0.412417f },
    { 533.647f, 119.1476f, 394.646f, 0.601163f },
};

class boss_toc_champion_controller : public CreatureScript
{
    public:
        boss_toc_champion_controller() : CreatureScript("boss_toc_champion_controller") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        class DelayEventSetFacing : public BasicEvent
        {
            public:
                DelayEventSetFacing(Unit* me, float facing)
                    : m_me(me)
                    , m_facing(facing)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    m_me->SetFacingTo(m_facing);
                    return true;
                }

            private:
                Unit* m_me;
                float m_facing;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_CRUSADERS) { }

            uint8 championsKilled;

            void Reset() override
            {
                _Reset();
                championsKilled = 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        {
                            std::vector<uint32> healersEntry;
                            std::vector<uint32> damagersEntry;

                            if (instance->GetOwnerTeam() == ALLIANCE)
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                    healersEntry.push_back(HordeHealerEntry[i]);

                                for (uint8 i = 0; i < 6; ++i)
                                    damagersEntry.push_back(HordeDamagerEntry[i]);
                            }
                            else
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                    healersEntry.push_back(AllianceHealerEntry[i]);

                                for (uint8 i = 0; i < 6; ++i)
                                    damagersEntry.push_back(AllianceDamagerEntry[i]);
                            }

                            uint8 healersSubtracted = 2;

                            if (Is25ManRaid())
                                healersSubtracted = 1;

                            for (uint8 i = 0; i < healersSubtracted; ++i)
                            {
                                uint8 pos = urand(0, healersEntry.size() - 1);

                                switch (healersEntry[pos])
                                {
                                    case NPC_ALLIANCE_DRUID_RESTORATION:
                                        damagersEntry.push_back(NPC_ALLIANCE_DRUID_BALANCE);
                                        break;
                                    case NPC_HORDE_DRUID_RESTORATION:
                                        damagersEntry.push_back(NPC_HORDE_DRUID_BALANCE);
                                        break;
                                    case NPC_ALLIANCE_PALADIN_HOLY:
                                        damagersEntry.push_back(NPC_ALLIANCE_PALADIN_RETRIBUTION);
                                        break;
                                    case NPC_HORDE_PALADIN_HOLY:
                                        damagersEntry.push_back(NPC_HORDE_PALADIN_RETRIBUTION);
                                        break;
                                    case NPC_ALLIANCE_PRIEST_DISCIPLINE:
                                        damagersEntry.push_back(NPC_ALLIANCE_PRIEST_SHADOW);
                                        break;
                                    case NPC_HORDE_PRIEST_DISCIPLINE:
                                        damagersEntry.push_back(NPC_HORDE_PRIEST_SHADOW);
                                        break;
                                    case NPC_ALLIANCE_SHAMAN_RESTORATION:
                                        damagersEntry.push_back(NPC_ALLIANCE_SHAMAN_ENHANCEMENT);
                                        break;
                                    case NPC_HORDE_SHAMAN_RESTORATION:
                                        damagersEntry.push_back(NPC_HORDE_SHAMAN_ENHANCEMENT);
                                        break;
                                }

                                healersEntry.erase(healersEntry.begin() + pos);
                            }

                            if (!Is25ManRaid())
                                for (uint8 i = 0; i < 4; ++i)
                                    damagersEntry.erase(damagersEntry.begin() + urand(0, damagersEntry.size() - 1));

                            std::vector<uint32> championsEntry;

                            for (uint8 i = 0; i < healersEntry.size(); ++i)
                                championsEntry.push_back(healersEntry[i]);

                            for (uint8 i = 0; i < damagersEntry.size(); ++i)
                                championsEntry.push_back(damagersEntry[i]);

                            uint32 readyToFightTime = 0;

                            if (instance->GetOwnerTeam() == ALLIANCE)
                            {
                                for (uint8 i = 0; i < championsEntry.size(); ++i)
                                {
                                    if (Creature* champion = me->SummonCreature(championsEntry[i], ChampionsAllianceSP[i], TEMPSUMMON_MANUAL_DESPAWN))
                                    {
                                        champion->SetReactState(REACT_PASSIVE);
                                        champion->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);

                                        float x, y, z, o;
                                        ChampionsAllianceJumpPos[i].GetPosition(x, y, z, o);

                                        champion->SetHomePosition(x, y, z, o);
                                        champion->CastSpell(x, y, z, 67382, false);
                                        champion->m_Events.AddEvent(new DelayEventSetFacing(champion, o), champion->m_Events.CalculateTime(champion->GetSplineDuration() + 1000));

                                        if (uint32(champion->GetSplineDuration()) > readyToFightTime)
                                            readyToFightTime = champion->GetSplineDuration();
                                    }
                                }
                            }
                            else
                            {
                                for (uint8 i = 0; i < championsEntry.size(); ++i)
                                {
                                    if (Creature* champion = me->SummonCreature(championsEntry[i], ChampionsHordeSP[i], TEMPSUMMON_MANUAL_DESPAWN))
                                    {
                                        champion->SetReactState(REACT_PASSIVE);
                                        champion->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);

                                        float x, y, z, o;
                                        ChampionsHordeJumpPos[i].GetPosition(x, y, z, o);

                                        champion->SetHomePosition(x, y, z, o);
                                        champion->CastSpell(x, y, z, 67382, false);
                                        champion->m_Events.AddEvent(new DelayEventSetFacing(champion, o), champion->m_Events.CalculateTime(champion->GetSplineDuration() + 1000));

                                        if (uint32(champion->GetSplineDuration()) > readyToFightTime)
                                            readyToFightTime = champion->GetSplineDuration();
                                    }
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_READY_TO_FIGHT), me->m_Events.CalculateTime(readyToFightTime + 1000));
                        }
                        break;
                    case ACTION_READY_TO_FIGHT:
                        {
                            for (auto guid : summons)
                            {
                                if (Creature* champion = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    champion->SetReactState(REACT_AGGRESSIVE);
                                    champion->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                                }
                            }
                        }
                        break;
                    case ACTION_FAIL_ENCOUNTER:
                        {
                            instance->SetBossState(BOSS_CRUSADERS, FAIL);
                            summons.DespawnAll();
                            me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_ATTACKER)
                {
                    if (me->IsInCombat())
                        return;

                    me->SetInCombatWithZone();

                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        for (auto guid : summons)
                        {
                            if (Creature* champion = ObjectAccessor::GetCreature(*me, guid))
                            {
                                champion->CombatStart(target);
                                champion->AddThreat(target, 0.f);
                            }
                        }
                    }
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                championsKilled++;

                if (championsKilled == 1)
                    instance->DoAction(ACTION_CHAMPIONS_ACHIEVEMENT);

                else if (championsKilled >= summons.size())
                {
                    instance->SetBossState(BOSS_CRUSADERS, DONE);
                    summons.DespawnAll();
                    me->DespawnOrUnsummon();
                }
            }
        };
};

struct ChampionAI : public ScriptedAI
{
    ChampionAI(Creature* creature, uint32 aitype)
        : ScriptedAI(creature)
        , aiType(aitype)
    { }

    enum
    {
        EVENT_UPDATE_THREAT = 1000,
        EVENT_UPDATE_POWER  = 2000,
        EVENT_REMOVE_CC     = 3000,

        SPELL_ANTI_AOE      = 68595,
        SPELL_PVP_TRINKET   = 65547,
    };

    EventMap events;
    uint32 aiType;

    void Reset() override
    {
        events.Reset();
    }

    void EnterEvadeMode() override
    {
        if (me->IsSummon())
            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                if (summoner->IsAIEnabled())
                    summoner->GetAI()->DoAction(ACTION_FAIL_ENCOUNTER);
    }

    bool HasEnoughEnemiesInRangeForCast(float distance, uint32 requiredEnemiesCount)
    {
        uint32 enemiesCount = 0;

        auto const& threatlist = me->getThreatManager().getThreatList();

        for (auto itr = threatlist.begin(); itr != threatlist.end(); ++itr)
        {
            Unit* target = ObjectAccessor::GetUnit(*me, (*itr)->getUnitGuid());

            if (target && me->GetDistance2d(target) < distance)
                ++enemiesCount;
        }

        if (enemiesCount && (enemiesCount >= requiredEnemiesCount || enemiesCount >= (threatlist.size() - 1)))
            return true;

        return false;
    }

    void EnterCombat(Unit* who) override
    {
        if (me->IsSummon())
            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                if (summoner->IsAIEnabled())
                    summoner->GetAI()->SetGUID(who->GetGUID(), TYPE_ATTACKER);

        DoCast(me, SPELL_ANTI_AOE, true);
        events.ScheduleEvent(EVENT_UPDATE_POWER, 1000);
        events.ScheduleEvent(EVENT_UPDATE_THREAT, 1000);

        if (IsHeroic() && (aiType != AI_PET))
            events.ScheduleEvent(EVENT_REMOVE_CC, 5000);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
        {
            if (InstanceScript* instance = me->GetInstanceScript())
            {
                if (instance->GetOwnerTeam() == ALLIANCE)
                {
                    if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_VARIAN)))
                        temp->AI()->Talk(SAY_KILL_PLAYER);
                }
                else if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_GARROSH)))
                    temp->AI()->Talk(SAY_KILL_PLAYER);
            }
        }
    }

    void AttackStart(Unit* who) override
    {
        if (!who)
            return;

        if (me->Attack(who, aiType != AI_RANGED))
        {
            if (aiType == AI_MELEE || aiType == AI_PET)
                DoStartMovement(who);
            else
                DoStartMovement(who, 20.f);
        }
    }

    void ExecuteEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_UPDATE_THREAT:
                {
                    auto const& threatlist = me->getThreatManager().getThreatList();

                    for (auto itr = threatlist.begin(); itr != threatlist.end(); ++itr)
                    {
                        Unit* unit = ObjectAccessor::GetUnit(*me, (*itr)->getUnitGuid());

                        if (unit && me->getThreatManager().getThreat(unit))
                        {
                            if (unit->GetTypeId() == TYPEID_PLAYER)
                            {
                                float distance = me->GetDistance2d(unit);
                                float armor = unit->GetArmor();
                                float health = unit->GetHealth();

                                float dist_mod = (aiType == AI_MELEE || aiType == AI_PET) ? 15.f / (15.f + distance) : 1.f;
                                float armor_mod = (aiType == AI_MELEE || aiType == AI_PET) ? armor / 16635.f : 0.f;
                                float eh = (health + 1) * (1.f + armor_mod);

                                float threat = dist_mod * 30000.f / eh;
                                me->getThreatManager().modifyThreatPercent(unit, -100);
                                me->AddThreat(unit, 1000000.f * threat);
                            }
                        }
                    }

                    events.ScheduleEvent(EVENT_UPDATE_THREAT, 4000);
                }
                return;
            case EVENT_UPDATE_POWER:
                {
                    if (me->getPowerType() == POWER_MANA)
                    {
                        me->ModifyPower(POWER_MANA, me->GetMaxPower(POWER_MANA) / 3);
                        events.ScheduleEvent(EVENT_UPDATE_POWER, 4000);
                    }
                    else if (me->getPowerType() == POWER_ENERGY)
                    {
                        me->ModifyPower(POWER_ENERGY, me->GetMaxPower(POWER_ENERGY) / 3);
                        events.ScheduleEvent(EVENT_UPDATE_POWER, 1000);
                    }
                }
                break;
            case EVENT_REMOVE_CC:
                {
                    if (me->HasBreakableByDamageCrowdControlAura())
                    {
                        me->RemoveAurasByType(SPELL_AURA_MOD_STUN);
                        me->RemoveAurasByType(SPELL_AURA_MOD_FEAR);
                        me->RemoveAurasByType(SPELL_AURA_MOD_ROOT);
                        me->RemoveAurasByType(SPELL_AURA_MOD_PACIFY);
                        me->RemoveAurasByType(SPELL_AURA_MOD_CONFUSE);
                        events.RescheduleEvent(EVENT_REMOVE_CC, 120000);
                    }
                    else
                        events.RescheduleEvent(EVENT_REMOVE_CC, 3000);
                }
                return;
        }
    }
};

class npc_toc_champion_druid : public CreatureScript
{
    public:
        npc_toc_champion_druid() : CreatureScript("npc_toc_champion_druid") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_HEALER) { }

            enum
            {
                EVENT_LIFEBLOOM     = 1,
                EVENT_NOURISH       = 2,
                EVENT_REGROWTH      = 3,
                EVENT_REJUVENATION  = 4,
                EVENT_TRANQUILITY   = 5,
                EVENT_HEAL_BARKSKIN = 6,
                EVENT_THORNS        = 7,
                EVENT_NATURE_GRASP  = 8,

                SPELL_LIFEBLOOM     = 66093,
                SPELL_NOURISH       = 66066,
                SPELL_REGROWTH      = 66067,
                SPELL_REJUVENATION  = 66065,
                SPELL_TRANQUILITY   = 66086,
                SPELL_BARKSKIN      = 65860,
                SPELL_THORNS        = 66068,
                SPELL_NATURE_GRASP  = 66071,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 51799, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_THORNS, urand(2500, 5000));
                events.ScheduleEvent(EVENT_HEAL_BARKSKIN, urand(5000, 10000));
                events.ScheduleEvent(EVENT_LIFEBLOOM, urand(5000, 15000));
                events.ScheduleEvent(EVENT_NOURISH, urand(5000, 15000));
                events.ScheduleEvent(EVENT_REGROWTH, urand(5000, 15000));
                events.ScheduleEvent(EVENT_REJUVENATION, urand(5000, 15000));
                events.ScheduleEvent(EVENT_NATURE_GRASP, urand(3000, 20000));
                events.ScheduleEvent(EVENT_TRANQUILITY, urand(25000, 40000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_LIFEBLOOM:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_LIFEBLOOM))
                                    DoCast(target, SPELL_LIFEBLOOM);

                                events.ScheduleEvent(EVENT_LIFEBLOOM, urand(5000, 15000));
                            }
                            break;
                        case EVENT_NOURISH:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_NOURISH))
                                    DoCast(target, SPELL_NOURISH);

                                events.ScheduleEvent(EVENT_NOURISH, urand(5000, 15000));
                            }
                            break;
                        case EVENT_REGROWTH:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_REGROWTH))
                                    DoCast(target, SPELL_REGROWTH);

                                events.ScheduleEvent(EVENT_REGROWTH, urand(5000, 15000));
                            }
                            break;
                        case EVENT_REJUVENATION:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_REJUVENATION))
                                    DoCast(target, SPELL_REJUVENATION);

                                events.ScheduleEvent(EVENT_REJUVENATION, urand(5000, 15000));
                            }
                            break;
                        case EVENT_THORNS:
                            {
                                std::list<Creature*> friends = DoFindFriendlyMissingBuff(30.f, SPELL_THORNS);

                                if (!friends.empty())
                                {
                                    Unit* target = Trinity::Containers::SelectRandomContainerElement(friends);
                                    DoCast(target, SPELL_THORNS);
                                }

                                events.ScheduleEvent(EVENT_THORNS, urand(25000, 40000));
                            }
                            break;
                        case EVENT_TRANQUILITY:
                            DoCastAOE(SPELL_TRANQUILITY);
                            events.ScheduleEvent(EVENT_TRANQUILITY, urand(40000, 80000));
                            break;
                        case EVENT_HEAL_BARKSKIN:
                            {
                                if (HealthBelowPct(50))
                                {
                                    DoCast(me, SPELL_BARKSKIN);
                                    events.RescheduleEvent(EVENT_HEAL_BARKSKIN, 60000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_HEAL_BARKSKIN, 3000);
                            }
                            break;
                        case EVENT_NATURE_GRASP:
                            DoCast(me, SPELL_NATURE_GRASP);
                            events.ScheduleEvent(EVENT_NATURE_GRASP, 60000);
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_shaman : public CreatureScript
{
    public:
        npc_toc_champion_shaman() : CreatureScript("npc_toc_champion_shaman") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_HEALER) { }

            enum
            {
                EVENT_HEALING_WAVE              = 1,
                EVENT_RIPTIDE                   = 2,
                EVENT_SPIRIT_CLEANSE            = 3,
                EVENT_HEAL_BLOODLUST_HEROISM    = 4,
                EVENT_HEX                       = 5,
                EVENT_EARTH_SHIELD              = 6,
                EVENT_HEAL_EARTH_SHOCK          = 7,

                SPELL_HEALING_WAVE              = 66055,
                SPELL_RIPTIDE                   = 66053,
                SPELL_SPIRIT_CLEANSE            = 66056, //friendly only
                SPELL_HEROISM                   = 65983,
                SPELL_BLOODLUST                 = 65980,
                SPELL_HEX                       = 66054,
                SPELL_EARTH_SHIELD              = 66063,
                SPELL_EARTH_SHOCK               = 65973,
                AURA_EXHAUSTION                 = 57723,
                AURA_SATED                      = 57724,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 49992, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_HEX, urand(3000, 10000));
                events.ScheduleEvent(EVENT_RIPTIDE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_HEALING_WAVE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_HEAL_EARTH_SHOCK, urand(5000, 10000));
                events.ScheduleEvent(EVENT_SPIRIT_CLEANSE, urand(10000, 15000));
                events.ScheduleEvent(EVENT_EARTH_SHIELD, urand(15000, 25000));
                events.ScheduleEvent(EVENT_HEAL_BLOODLUST_HEROISM, urand(25000, 40000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_HEALING_WAVE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_HEALING_WAVE);

                                events.ScheduleEvent(EVENT_HEALING_WAVE, urand(5000, 10000));
                            }
                            break;
                        case EVENT_RIPTIDE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_RIPTIDE))
                                    DoCast(target, SPELL_RIPTIDE);

                                events.ScheduleEvent(EVENT_RIPTIDE, urand(10000, 15000));
                            }
                            break;
                        case EVENT_SPIRIT_CLEANSE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_SPIRIT_CLEANSE);

                                events.ScheduleEvent(EVENT_SPIRIT_CLEANSE, urand(10000, 15000));
                            }
                            break;
                        case EVENT_HEAL_BLOODLUST_HEROISM:
                            {
                                if (InstanceScript* instance = me->GetInstanceScript())
                                {
                                    if (instance->GetOwnerTeam() == ALLIANCE)
                                    {
                                        if (!me->HasAura(AURA_EXHAUSTION))
                                            DoCastAOE(SPELL_HEROISM);
                                    }
                                    else
                                    {
                                        if (!me->HasAura(AURA_SATED))
                                            DoCastAOE(SPELL_BLOODLUST);
                                    }
                                }

                                events.ScheduleEvent(EVENT_HEAL_BLOODLUST_HEROISM, 300000);
                            }
                            break;
                        case EVENT_HEX:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                    DoCast(target, SPELL_HEX);

                                events.ScheduleEvent(EVENT_HEX, 45000);
                            }
                            break;
                        case EVENT_EARTH_SHIELD:
                            {
                                std::list<Creature*> friends = DoFindFriendlyMissingBuff(40.f, SPELL_EARTH_SHIELD);

                                if (!friends.empty())
                                {
                                    Unit* target = Trinity::Containers::SelectRandomContainerElement(friends);
                                    DoCast(target, SPELL_EARTH_SHIELD);
                                }

                                events.ScheduleEvent(EVENT_EARTH_SHIELD, urand(10000, 15000));
                            }
                            break;
                        case EVENT_HEAL_EARTH_SHOCK:
                            {
                                typedef DoublePredicateSelector<PowersSelector, DefaultTargetSelector> ManaUserCheck;
                                typedef DoublePredicateSelector<ManaUserCheck, UnitStateSelector> CastingManaUserChecker;

                                PowersSelector powerChecker = PowersSelector(POWER_MANA);
                                DefaultTargetSelector defaultChecker = DefaultTargetSelector(me, 25.f, 0.f, true);
                                UnitStateSelector stateChecker = UnitStateSelector(UNIT_STATE_CASTING);

                                ManaUserCheck manaUserCheck(powerChecker, defaultChecker);
                                CastingManaUserChecker checker(manaUserCheck, stateChecker);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_EARTH_SHOCK);
                                    events.ScheduleEvent(EVENT_HEAL_EARTH_SHOCK, 1000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_HEAL_EARTH_SHOCK, urand(10000, 15000));
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_paladin : public CreatureScript
{
    public:
        npc_toc_champion_paladin() : CreatureScript("npc_toc_champion_paladin") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_HEALER) { }

            enum
            {
                EVENT_HAND_OF_FREEDOM           = 1,
                EVENT_HEAL_DIVINE_SHIELD        = 2,
                EVENT_CLEANSE                   = 3,
                EVENT_FLASH_OF_LIGHT            = 4,
                EVENT_HOLY_LIGHT                = 5,
                EVENT_HOLY_SHOCK                = 6,
                EVENT_HEAL_HAND_OF_PROTECTION   = 7,
                EVENT_HAMMER_OF_JUSTICE         = 8,

                SPELL_HAND_OF_FREEDOM           = 68757,
                SPELL_DIVINE_SHIELD             = 66010,
                SPELL_CLEANSE                   = 66116,
                SPELL_FLASH_OF_LIGHT            = 66113,
                SPELL_HOLY_LIGHT                = 66112,
                SPELL_HOLY_SHOCK                = 66114,
                SPELL_HAND_OF_PROTECTION        = 66009,
                SPELL_HAMMER_OF_JUSTICE         = 66613,
                SPELL_FORBEARANCE               = 25771,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 50771, 47079, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_FLASH_OF_LIGHT, urand(3000, 10000));
                events.ScheduleEvent(EVENT_HOLY_SHOCK, urand(3000, 10000));
                events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(5000, 15000));
                events.ScheduleEvent(EVENT_CLEANSE, urand(10000, 15000));
                events.ScheduleEvent(EVENT_HAND_OF_FREEDOM, urand(10000, 15000));
                events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_HEAL_DIVINE_SHIELD, 20000);
                events.ScheduleEvent(EVENT_HEAL_HAND_OF_PROTECTION, urand(20000, 35000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_HAND_OF_FREEDOM:
                            {
                                std::list<Creature*> friends = DoFindFriendlyMissingBuff(30.f, SPELL_HAND_OF_FREEDOM);

                                if (!friends.empty())
                                {
                                    Unit* target = Trinity::Containers::SelectRandomContainerElement(friends);
                                    DoCast(target, SPELL_HAND_OF_FREEDOM);
                                }

                                events.ScheduleEvent(EVENT_HAND_OF_FREEDOM, urand(15000, 35000));
                            }
                            break;
                        case EVENT_HEAL_DIVINE_SHIELD:
                            {
                                if (HealthBelowPct(25) && !me->HasAura(SPELL_FORBEARANCE))
                                {
                                    DoCast(me, SPELL_DIVINE_SHIELD);
                                    events.RescheduleEvent(EVENT_HEAL_DIVINE_SHIELD, 300000);
                                    break;
                                }

                                events.RescheduleEvent(EVENT_HEAL_DIVINE_SHIELD, 5000);
                            }
                            break;
                        case EVENT_CLEANSE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_CLEANSE);

                                events.ScheduleEvent(EVENT_CLEANSE, urand(10000, 30000));
                            }
                            break;
                        case EVENT_FLASH_OF_LIGHT:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_FLASH_OF_LIGHT);

                                events.ScheduleEvent(EVENT_FLASH_OF_LIGHT, urand(3000, 5000));
                            }
                            break;
                        case EVENT_HOLY_LIGHT:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_HOLY_LIGHT);

                                events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(5000, 10000));
                            }
                            break;
                        case EVENT_HOLY_SHOCK:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_HOLY_SHOCK);

                                events.ScheduleEvent(EVENT_HOLY_SHOCK, urand(10000, 15000));
                            }
                            break;
                        case EVENT_HEAL_HAND_OF_PROTECTION:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(30.f, 1, -SPELL_FORBEARANCE))
                                {
                                    DoCast(target, SPELL_HAND_OF_PROTECTION);
                                    events.RescheduleEvent(EVENT_HEAL_HAND_OF_PROTECTION, 300000);
                                    break;
                                        
                                }

                                events.RescheduleEvent(EVENT_HEAL_HAND_OF_PROTECTION, 3000);
                            }
                            break;
                        case EVENT_HAMMER_OF_JUSTICE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 15.f, true))
                                    DoCast(target, SPELL_HAMMER_OF_JUSTICE);

                                events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 40000);
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_priest : public CreatureScript
{
    public:
        npc_toc_champion_priest() : CreatureScript("npc_toc_champion_priest") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_HEALER) { }

            enum
            {
                EVENT_RENEW                 = 1,
                EVENT_SHIELD                = 2,
                EVENT_FLASH_HEAL            = 3,
                EVENT_HEAL_DISPEL           = 4,
                EVENT_HEAL_PSYCHIC_SCREAM   = 5,
                EVENT_MANA_BURN             = 6,
                EVENT_PENANCE               = 7,

                SPELL_RENEW                 = 66177,
                SPELL_SHIELD                = 66099,
                SPELL_FLASH_HEAL            = 66104,
                SPELL_DISPEL                = 65546,
                SPELL_PSYCHIC_SCREAM        = 65543,
                SPELL_MANA_BURN             = 66100,
                SPELL_PENANCE               = 66097,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 49992, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_RENEW, urand(3000, 10000));
                events.ScheduleEvent(EVENT_SHIELD, urand(3000, 10000));
                events.ScheduleEvent(EVENT_FLASH_HEAL, urand(3000, 10000));
                events.ScheduleEvent(EVENT_HEAL_DISPEL, urand(3000, 10000));
                events.ScheduleEvent(EVENT_HEAL_PSYCHIC_SCREAM, urand(10000, 15000));
                events.ScheduleEvent(EVENT_MANA_BURN, urand(15000, 20000));
                events.ScheduleEvent(EVENT_PENANCE, urand(10000, 20000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_RENEW:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -EVENT_RENEW))
                                    DoCast(target, SPELL_RENEW);

                                events.ScheduleEvent(EVENT_RENEW, urand(10000, 15000));
                            }
                            break;
                        case EVENT_SHIELD:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_SHIELD))
                                    DoCast(target, SPELL_SHIELD);

                                events.ScheduleEvent(EVENT_SHIELD, urand(10000, 15000));
                            }
                            break;
                        case EVENT_FLASH_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_FLASH_HEAL);

                                events.ScheduleEvent(EVENT_FLASH_HEAL, urand(3000, 5000));
                            }
                            break;
                        case EVENT_HEAL_DISPEL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_DISPEL);

                                events.ScheduleEvent(EVENT_HEAL_DISPEL, urand(10000, 15000));
                            }
                            break;
                        case EVENT_HEAL_PSYCHIC_SCREAM:
                            {
                                if (HasEnoughEnemiesInRangeForCast(10.f, 3))
                                {
                                    DoCastAOE(SPELL_PSYCHIC_SCREAM);
                                    events.ScheduleEvent(EVENT_HEAL_PSYCHIC_SCREAM, 30000);
                                    break;
                                }

                                events.ScheduleEvent(EVENT_HEAL_PSYCHIC_SCREAM, 3500);
                            }
                            break;
                        case EVENT_MANA_BURN:
                            {
                                typedef DoublePredicateSelector<PowersSelector, DefaultTargetSelector> ManaUserCheck;

                                PowersSelector powerChecker = PowersSelector(POWER_MANA);
                                DefaultTargetSelector defaultChecker = DefaultTargetSelector(me, 30.f, 0.f, true);

                                ManaUserCheck checker(powerChecker, defaultChecker);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                    DoCast(target, SPELL_MANA_BURN);

                                events.ScheduleEvent(EVENT_MANA_BURN, urand(10000, 15000));
                            }
                            break;
                        case EVENT_PENANCE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_PENANCE);

                                events.ScheduleEvent(EVENT_PENANCE, urand(10000, 20000));
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_shadow_priest : public CreatureScript
{
    public:
        npc_toc_champion_shadow_priest() : CreatureScript("npc_toc_champion_shadow_priest") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_RANGED) { }

            enum
            {
                EVENT_SILENCE               = 1,
                EVENT_VAMPIRIC_TOUCH        = 2,
                EVENT_SW_PAIN               = 3,
                EVENT_MIND_BLAST            = 4,
                EVENT_HORROR                = 5,
                EVENT_DISPERSION            = 6,
                EVENT_DPS_DISPEL            = 7,
                EVENT_DPS_PSYCHIC_SCREAM    = 8,

                SPELL_SILENCE               = 65542,
                SPELL_VAMPIRIC_TOUCH        = 65490,
                SPELL_SW_PAIN               = 65541,
                SPELL_MIND_FLAY             = 65488,
                SPELL_MIND_BLAST            = 65492,
                SPELL_HORROR                = 65545,
                SPELL_DISPERSION            = 65544,
                SPELL_SHADOWFORM            = 16592,
                SPELL_DISPEL                = 65546,
                SPELL_PSYCHIC_SCREAM        = 65543,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 50040, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
                DoCast(me, SPELL_SHADOWFORM);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SW_PAIN, urand(3000, 10000));
                events.ScheduleEvent(EVENT_SILENCE, urand(3000, 10000));
                events.ScheduleEvent(EVENT_MIND_BLAST, urand(3000, 10000));
                events.ScheduleEvent(EVENT_VAMPIRIC_TOUCH, urand(5000, 15000));
                events.ScheduleEvent(EVENT_DPS_DISPEL, urand(5000, 15000));
                events.ScheduleEvent(EVENT_HORROR, urand(5000, 15000));
                events.ScheduleEvent(EVENT_DISPERSION, urand(15000, 20000));
                events.ScheduleEvent(EVENT_DPS_PSYCHIC_SCREAM, urand(15000, 20000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_SILENCE:
                            {
                                typedef DoublePredicateSelector<PowersSelector, DefaultTargetSelector> ManaUserCheck;
                                typedef DoublePredicateSelector<ManaUserCheck, UnitStateSelector> CastingManaUserChecker;

                                PowersSelector powerChecker = PowersSelector(POWER_MANA);
                                DefaultTargetSelector defaultChecker = DefaultTargetSelector(me, 30.f, 0.f, true);
                                UnitStateSelector stateChecker = UnitStateSelector(UNIT_STATE_CASTING);

                                ManaUserCheck manaUserCheck(powerChecker, defaultChecker);
                                CastingManaUserChecker checker(manaUserCheck, stateChecker);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_SILENCE);
                                    events.ScheduleEvent(EVENT_SILENCE, urand(30000, 35000));
                                }
                                else
                                    events.ScheduleEvent(EVENT_SILENCE, 1000);
                            }
                            break;
                        case EVENT_VAMPIRIC_TOUCH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.f, true, -SPELL_VAMPIRIC_TOUCH))
                                    DoCast(target, SPELL_VAMPIRIC_TOUCH);

                                events.ScheduleEvent(EVENT_VAMPIRIC_TOUCH, urand(10000, 15000));
                            }
                            break;
                        case EVENT_SW_PAIN:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true, -SPELL_SW_PAIN))
                                    DoCast(target, SPELL_SW_PAIN);

                                events.ScheduleEvent(EVENT_SW_PAIN, urand(10000, 15000));
                            }
                            break;
                        case EVENT_MIND_BLAST:
                            DoCastVictim(SPELL_MIND_BLAST);
                            events.ScheduleEvent(EVENT_MIND_BLAST, urand(10000, 15000));
                            break;
                        case EVENT_HORROR:
                            DoCastVictim(SPELL_HORROR);
                            events.ScheduleEvent(EVENT_HORROR, urand(35000, 45000));
                            break;
                        case EVENT_DISPERSION:
                            {
                                if (HealthBelowPct(40))
                                {
                                    DoCast(me, SPELL_DISPERSION);
                                    events.RescheduleEvent(EVENT_DISPERSION, 180000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_DISPERSION, 5000);
                            }
                            break;
                        case EVENT_DPS_DISPEL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_DISPEL);

                                events.ScheduleEvent(EVENT_DPS_DISPEL, urand(10000, 20000));
                            }
                            break;
                        case EVENT_DPS_PSYCHIC_SCREAM:
                            {
                                if (HasEnoughEnemiesInRangeForCast(10.f, 3))
                                {
                                    DoCastAOE(SPELL_PSYCHIC_SCREAM);
                                    events.ScheduleEvent(EVENT_DPS_PSYCHIC_SCREAM, urand(15000, 25000));
                                }
                                else
                                    events.ScheduleEvent(EVENT_DPS_PSYCHIC_SCREAM, 3500);
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();

                DoSpellAttackIfReady(SPELL_MIND_FLAY);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_warlock : public CreatureScript
{
    public:
        npc_toc_champion_warlock() : CreatureScript("npc_toc_champion_warlock") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_RANGED) { }

            enum
            {
                EVENT_HELLFIRE                      = 1,
                EVENT_CORRUPTION                    = 2,
                EVENT_CURSE_OF_AGONY                = 3,
                EVENT_CURSE_OF_EXHAUSTION           = 4,
                EVENT_FEAR                          = 5,
                EVENT_SEARING_PAIN                  = 6,
                EVENT_UNSTABLE_AFFLICTION           = 7,

                SPELL_HELLFIRE                      = 65816,
                SPELL_CORRUPTION                    = 65810,
                SPELL_CURSE_OF_AGONY                = 65814,
                SPELL_CURSE_OF_EXHAUSTION           = 65815,
                SPELL_FEAR                          = 65809,
                SPELL_SEARING_PAIN                  = 65819,
                SPELL_SHADOW_BOLT                   = 65821,
                SPELL_UNSTABLE_AFFLICTION           = 65812,
                SPELL_SUMMON_FELHUNTER              = 67514,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 49992, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            Unit* SelectTargetForCurse()
            {
                typedef DoublePredicateSelector<AuraPresenceSelector, AuraPresenceSelector> CurseAuraChecker;
                typedef DoublePredicateSelector<DefaultTargetSelector, CurseAuraChecker> CurseFinalChecker;

                AuraPresenceSelector curseAChecker(AuraPresenceSelector(-SPELL_CURSE_OF_AGONY));
                AuraPresenceSelector curseEChecker(AuraPresenceSelector(-SPELL_CURSE_OF_EXHAUSTION));
                DefaultTargetSelector defaultCheker(DefaultTargetSelector(me, 30.f, 0.f, true));

                CurseAuraChecker const auraChecker(curseAChecker, curseEChecker);
                CurseFinalChecker finalChecker(defaultCheker, auraChecker);

                return SelectTarget(SELECT_TARGET_RANDOM, 0, finalChecker);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                DoCast(SPELL_SUMMON_FELHUNTER);
                events.ScheduleEvent(EVENT_CORRUPTION, urand(2000, 5000));
                events.ScheduleEvent(EVENT_CURSE_OF_AGONY, urand(5000, 10000));
                events.ScheduleEvent(EVENT_CURSE_OF_EXHAUSTION, urand(5000, 10000));
                events.ScheduleEvent(EVENT_UNSTABLE_AFFLICTION, urand(7000, 14000));
                events.ScheduleEvent(EVENT_SEARING_PAIN, urand(7000, 14000));
                events.ScheduleEvent(EVENT_HELLFIRE, urand(10000, 15000));
                events.ScheduleEvent(EVENT_FEAR, urand(10000, 15000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_HELLFIRE:
                            {
                                if (HasEnoughEnemiesInRangeForCast(9.f, 3))
                                {
                                    DoCastAOE(SPELL_HELLFIRE);
                                    events.ScheduleEvent(EVENT_HELLFIRE, urand(10000, 30000));
                                    break;
                                }

                                events.ScheduleEvent(EVENT_HELLFIRE, 3000);
                            }
                            break;
                        case EVENT_CORRUPTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.f))
                                    DoCast(target, SPELL_CORRUPTION);

                                events.ScheduleEvent(EVENT_CORRUPTION, urand(15000, 25000));
                            }
                            break;
                        case EVENT_CURSE_OF_AGONY:
                            {
                                if (Unit* target = SelectTargetForCurse())
                                    DoCast(target, SPELL_CURSE_OF_AGONY);

                                events.ScheduleEvent(EVENT_CURSE_OF_AGONY, urand(20000, 35000));
                            }
                            break;
                        case EVENT_CURSE_OF_EXHAUSTION:
                            {
                                if (Unit* target = SelectTargetForCurse())
                                    DoCast(target, SPELL_CURSE_OF_EXHAUSTION);

                                events.ScheduleEvent(EVENT_CURSE_OF_EXHAUSTION, urand(20000, 35000));
                            }
                            break;
                        case EVENT_FEAR:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.f, true))
                                    DoCast(target, SPELL_FEAR);

                                events.ScheduleEvent(EVENT_FEAR, urand(5000, 20000));
                            }
                            break;
                        case EVENT_SEARING_PAIN:
                            DoCastVictim(SPELL_SEARING_PAIN);
                            events.ScheduleEvent(EVENT_SEARING_PAIN, urand(10000, 25000));
                            break;
                        case EVENT_UNSTABLE_AFFLICTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.f, true))
                                    DoCast(target, SPELL_UNSTABLE_AFFLICTION);

                                events.ScheduleEvent(EVENT_UNSTABLE_AFFLICTION, urand(10000, 25000));
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();

                DoSpellAttackIfReady(SPELL_SHADOW_BOLT);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_mage : public CreatureScript
{
    public:
        npc_toc_champion_mage() : CreatureScript("npc_toc_champion_mage") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_RANGED) { }

            enum
            {
                EVENT_ARCANE_BARRAGE    = 1,
                EVENT_ARCANE_BLAST      = 2,
                EVENT_ARCANE_EXPLOSION  = 3,
                EVENT_BLINK             = 4,
                EVENT_COUNTERSPELL      = 5,
                EVENT_FROST_NOVA        = 6,
                EVENT_ICE_BLOCK         = 7,
                EVENT_POLYMORPH         = 8,

                SPELL_ARCANE_BARRAGE    = 65799,
                SPELL_ARCANE_BLAST      = 65791,
                SPELL_ARCANE_EXPLOSION  = 65800,
                SPELL_BLINK             = 65793,
                SPELL_COUNTERSPELL      = 65790,
                SPELL_FROST_NOVA        = 65792,
                SPELL_FROSTBOLT         = 65807,
                SPELL_ICE_BLOCK         = 65802,
                SPELL_POLYMORPH         = 65801,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 47524, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_ARCANE_BARRAGE, urand(1000, 5000));
                events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(3000, 5000));
                events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(5000, 15000));
                events.ScheduleEvent(EVENT_BLINK, urand(15000, 20000));
                events.ScheduleEvent(EVENT_COUNTERSPELL, urand(10000, 20000));
                events.ScheduleEvent(EVENT_FROST_NOVA, urand(5000, 20000));
                events.ScheduleEvent(EVENT_ICE_BLOCK, urand(10000, 20000));
                events.ScheduleEvent(EVENT_POLYMORPH, urand(5000, 15000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_ARCANE_BARRAGE:
                            DoCastVictim(SPELL_ARCANE_BARRAGE);
                            events.ScheduleEvent(EVENT_ARCANE_BARRAGE, urand(5000, 7000));
                            break;
                        case EVENT_ARCANE_BLAST:
                            DoCastVictim(SPELL_ARCANE_BLAST);
                            events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(5000, 15000));
                            break;
                        case EVENT_ARCANE_EXPLOSION:
                            {
                                if (HasEnoughEnemiesInRangeForCast(10.f, 3))
                                {
                                    DoCastAOE(SPELL_ARCANE_EXPLOSION);
                                    events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(5000, 10000));
                                    break;
                                }

                                events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 2000);
                            }
                            break;
                        case EVENT_BLINK:
                            {
                                if (HasEnoughEnemiesInRangeForCast(10.f, 2))
                                {
                                    DoCast(SPELL_BLINK);
                                    events.ScheduleEvent(EVENT_BLINK, urand(10000, 20000));
                                    break;
                                }

                                events.ScheduleEvent(EVENT_BLINK, 2000);
                            }
                            break;
                        case EVENT_COUNTERSPELL:
                            {
                                typedef DoublePredicateSelector<PowersSelector, DefaultTargetSelector> ManaUserCheck;
                                typedef DoublePredicateSelector<ManaUserCheck, UnitStateSelector> CastingManaUserChecker;

                                PowersSelector powerChecker = PowersSelector(POWER_MANA);
                                DefaultTargetSelector defaultChecker = DefaultTargetSelector(me, 30.f, 0.f, true);
                                UnitStateSelector stateChecker = UnitStateSelector(UNIT_STATE_CASTING);

                                ManaUserCheck manaUserCheck(powerChecker, defaultChecker);
                                CastingManaUserChecker checker(manaUserCheck, stateChecker);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_COUNTERSPELL);
                                    events.ScheduleEvent(EVENT_COUNTERSPELL, 24000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_COUNTERSPELL, 1000);
                            }
                            break;
                        case EVENT_FROST_NOVA:
                            {
                                if (SelectTarget(SELECT_TARGET_NEAREST, 0, 10.f, true))
                                    DoCastAOE(SPELL_FROST_NOVA);

                                events.ScheduleEvent(EVENT_FROST_NOVA, 25000);
                            }
                            break;
                        case EVENT_ICE_BLOCK:
                            {
                                if (HealthBelowPct(30))
                                {
                                    DoCast(SPELL_ICE_BLOCK);
                                    events.RescheduleEvent(EVENT_ICE_BLOCK, 300000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_ICE_BLOCK, 5000);
                            }
                            break;
                        case EVENT_POLYMORPH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                    DoCast(target, SPELL_POLYMORPH);

                                events.ScheduleEvent(EVENT_POLYMORPH, urand(10000, 30000));
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();

                DoSpellAttackIfReady(SPELL_FROSTBOLT);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_hunter : public CreatureScript
{
    public:
        npc_toc_champion_hunter() : CreatureScript("npc_toc_champion_hunter") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_RANGED) { }

            enum
            {
                EVENT_AIMED_SHOT        = 1,
                EVENT_DETERRENCE        = 2,
                EVENT_DISENGAGE         = 3,
                EVENT_EXPLOSIVE_SHOT    = 4,
                EVENT_FROST_TRAP        = 5,
                EVENT_STEADY_SHOT       = 6,
                EVENT_WING_CLIP         = 7,
                EVENT_WYVERN_STING      = 8,

                SPELL_AIMED_SHOT        = 65883,
                SPELL_DETERRENCE        = 65871,
                SPELL_DISENGAGE         = 65869,
                SPELL_EXPLOSIVE_SHOT    = 65866,
                SPELL_FROST_TRAP        = 65880,
                SPELL_SHOOT             = 65868,
                SPELL_STEADY_SHOT       = 65867,
                SPELL_WING_CLIP         = 66207,
                SPELL_WYVERN_STING      = 65877,
                SPELL_CALL_PET          = 67777,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 47156, EQUIP_NO_CHANGE, 48711);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                DoCast(SPELL_CALL_PET);
                events.ScheduleEvent(EVENT_AIMED_SHOT, urand(5000, 10000));
                events.ScheduleEvent(EVENT_DETERRENCE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_DISENGAGE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_EXPLOSIVE_SHOT, urand(3000, 5000));
                events.ScheduleEvent(EVENT_FROST_TRAP, urand(10000, 20000));
                events.ScheduleEvent(EVENT_STEADY_SHOT, urand(5000, 10000));
                events.ScheduleEvent(EVENT_WING_CLIP, urand(10000, 20000));
                events.ScheduleEvent(EVENT_WYVERN_STING, urand(10000, 25000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_AIMED_SHOT:
                            DoCastVictim(SPELL_AIMED_SHOT);
                            events.ScheduleEvent(EVENT_AIMED_SHOT, urand(10000, 15000));
                            break;
                        case EVENT_DETERRENCE:
                            {
                                if (HealthBelowPct(30))
                                {
                                    DoCast(SPELL_DETERRENCE);
                                    events.RescheduleEvent(EVENT_DETERRENCE, 150000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_DETERRENCE, 10000);
                            }
                            break;
                        case EVENT_DISENGAGE:
                            {
                                if (HasEnoughEnemiesInRangeForCast(10.f, 3))
                                {
                                    DoCastAOE(SPELL_DISENGAGE);
                                    events.ScheduleEvent(EVENT_DISENGAGE, 20000);
                                    break;
                                }

                                events.ScheduleEvent(EVENT_DISENGAGE, 2000);
                            }
                            break;
                        case EVENT_EXPLOSIVE_SHOT:
                            DoCastVictim(SPELL_EXPLOSIVE_SHOT);
                            events.ScheduleEvent(EVENT_EXPLOSIVE_SHOT, urand(6000, 10000));
                            break;
                        case EVENT_FROST_TRAP:
                            {
                                if (SelectTarget(SELECT_TARGET_NEAREST, 0, 10.f, true))
                                    DoCastAOE(SPELL_FROST_TRAP);

                                events.ScheduleEvent(EVENT_FROST_TRAP, 30000);
                            }
                            break;
                        case EVENT_STEADY_SHOT:
                            DoCastVictim(SPELL_STEADY_SHOT);
                            events.ScheduleEvent(EVENT_STEADY_SHOT, urand(5000, 15000));
                            break;
                        case EVENT_WING_CLIP:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->GetDistance2d(target) < 6.f)
                                        DoCast(target, SPELL_WING_CLIP);
                                }

                                events.ScheduleEvent(EVENT_WING_CLIP, urand(15000, 25000));
                            }
                            break;
                        case EVENT_WYVERN_STING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                    DoCast(target, SPELL_WYVERN_STING);

                                events.ScheduleEvent(EVENT_WYVERN_STING, urand(10000, 30000));
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();

                DoSpellAttackIfReady(SPELL_SHOOT);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_boomkin : public CreatureScript
{
    public:
        npc_toc_champion_boomkin() : CreatureScript("npc_toc_champion_boomkin") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_RANGED) { }

            enum
            {
                EVENT_CYCLONE           = 1,
                EVENT_ENTANGLING_ROOTS  = 2,
                EVENT_FAERIE_FIRE       = 3,
                EVENT_FORCE_OF_NATURE   = 4,
                EVENT_INSECT_SWARM      = 5,
                EVENT_MOONFIRE          = 6,
                EVENT_STARFIRE          = 7,
                EVENT_DPS_BARKSKIN      = 8,

                SPELL_CYCLONE           = 65859,
                SPELL_ENTANGLING_ROOTS  = 65857,
                SPELL_FAERIE_FIRE       = 65863,
                SPELL_FORCE_OF_NATURE   = 65861,
                SPELL_INSECT_SWARM      = 65855,
                SPELL_MOONFIRE          = 65856,
                SPELL_STARFIRE          = 65854,
                SPELL_WRATH             = 65862,
                SPELL_BARKSKIN          = 65860,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 50966, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_CYCLONE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_ENTANGLING_ROOTS, urand(10000, 20000));
                events.ScheduleEvent(EVENT_FAERIE_FIRE, urand(2000, 5000));
                events.ScheduleEvent(EVENT_FORCE_OF_NATURE, urand(20000, 30000));
                events.ScheduleEvent(EVENT_INSECT_SWARM, urand(5000, 10000));
                events.ScheduleEvent(EVENT_MOONFIRE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_STARFIRE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_DPS_BARKSKIN, urand(20000, 30000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_CYCLONE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                    DoCast(target, SPELL_CYCLONE);

                                events.ScheduleEvent(EVENT_CYCLONE, urand(10000, 20000));
                            }
                            break;
                        case EVENT_ENTANGLING_ROOTS:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.f, true))
                                    DoCast(target, SPELL_ENTANGLING_ROOTS);

                                events.ScheduleEvent(EVENT_ENTANGLING_ROOTS, urand(10000, 20000));
                            }
                            break;
                        case EVENT_FAERIE_FIRE:
                            DoCastVictim(SPELL_FAERIE_FIRE);
                            events.ScheduleEvent(EVENT_FAERIE_FIRE, urand(30000, 40000));
                            break;
                        case EVENT_FORCE_OF_NATURE:
                            DoCastVictim(SPELL_FORCE_OF_NATURE);
                            events.ScheduleEvent(EVENT_FORCE_OF_NATURE, 180000);
                            break;
                        case EVENT_INSECT_SWARM:
                            DoCastVictim(SPELL_INSECT_SWARM);
                            events.ScheduleEvent(EVENT_INSECT_SWARM, urand(15000, 25000));
                            break;
                        case EVENT_MOONFIRE:
                            DoCastVictim(SPELL_MOONFIRE);
                            events.ScheduleEvent(EVENT_MOONFIRE, urand(15000, 30000));
                            break;
                        case EVENT_STARFIRE:
                            DoCastVictim(SPELL_STARFIRE);
                            events.ScheduleEvent(EVENT_STARFIRE, urand(15000, 30000));
                            break;
                        case EVENT_DPS_BARKSKIN:
                            {
                                if (HealthBelowPct(30))
                                {
                                    DoCast(me, SPELL_BARKSKIN);
                                    events.RescheduleEvent(EVENT_DPS_BARKSKIN, 60000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_DPS_BARKSKIN, 5000);
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();

                DoSpellAttackIfReady(SPELL_WRATH);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_warrior : public CreatureScript
{
    public:
        npc_toc_champion_warrior() : CreatureScript("npc_toc_champion_warrior") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_MELEE) { }

            enum
            {
                EVENT_BLADESTORM            = 1,
                EVENT_INTIMIDATING_SHOUT    = 2,
                EVENT_MORTAL_STRIKE         = 3,
                EVENT_WARR_CHARGE           = 4,
                EVENT_DISARM                = 5,
                EVENT_OVERPOWER             = 6,
                EVENT_SUNDER_ARMOR          = 7,
                EVENT_SHATTERING_THROW      = 8,
                EVENT_RETALIATION           = 9,

                SPELL_BLADESTORM            = 65947,
                SPELL_INTIMIDATING_SHOUT    = 65930,
                SPELL_MORTAL_STRIKE         = 65926,
                SPELL_CHARGE                = 68764,
                SPELL_DISARM                = 65935,
                SPELL_OVERPOWER             = 65924,
                SPELL_SUNDER_ARMOR          = 65936,
                SPELL_SHATTERING_THROW      = 65940,
                SPELL_RETALIATION           = 65932,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 47427, 46964, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_BLADESTORM, urand(10000, 15000));
                events.ScheduleEvent(EVENT_INTIMIDATING_SHOUT, urand(20000, 25000));
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(5000, 20000));
                events.ScheduleEvent(EVENT_WARR_CHARGE, 1000);
                events.ScheduleEvent(EVENT_DISARM, urand(5000, 20000));
                events.ScheduleEvent(EVENT_OVERPOWER, urand(10000, 20000));
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 10000));
                events.ScheduleEvent(EVENT_SHATTERING_THROW, urand(20000, 40000));
                events.ScheduleEvent(EVENT_RETALIATION, urand(5000, 20000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_BLADESTORM:
                            {
                                if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED) && HasEnoughEnemiesInRangeForCast(8.f, 3))
                                {
                                    DoCast(SPELL_BLADESTORM);
                                    events.ScheduleEvent(EVENT_BLADESTORM, 90000);
                                    break;
                                }

                                events.ScheduleEvent(EVENT_BLADESTORM, 5000);
                            }
                            break;
                        case EVENT_INTIMIDATING_SHOUT:
                            {
                                if (HasEnoughEnemiesInRangeForCast(8.f, 3))
                                {
                                    DoCastAOE(SPELL_INTIMIDATING_SHOUT);
                                    events.ScheduleEvent(EVENT_INTIMIDATING_SHOUT, 120000);
                                    break;
                                }

                                events.ScheduleEvent(EVENT_INTIMIDATING_SHOUT, 5000);
                            }
                            break;
                        case EVENT_MORTAL_STRIKE:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_MORTAL_STRIKE);
                                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(6000, 8000));
                            }
                            break;
                        case EVENT_WARR_CHARGE:
                            {
                                if (me->GetVictim() && me->GetDistance2d(me->GetVictim()) > 8.0f && me->GetDistance2d(me->GetVictim()) < 25.0f)
                                {
                                    DoCastVictim(SPELL_CHARGE);
                                    events.ScheduleEvent(EVENT_WARR_CHARGE, urand(10000, 20000));
                                    break;
                                }

                                events.ScheduleEvent(EVENT_WARR_CHARGE, 2000);
                            }
                            break;
                        case EVENT_DISARM:
                            DoCastVictim(SPELL_DISARM);
                            events.ScheduleEvent(EVENT_DISARM, urand(15000, 35000));
                            break;
                        case EVENT_OVERPOWER:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_OVERPOWER, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_OVERPOWER);
                                events.ScheduleEvent(EVENT_OVERPOWER, urand(20000, 40000));
                            }
                            break;
                        case EVENT_SUNDER_ARMOR:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_SUNDER_ARMOR, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_SUNDER_ARMOR);
                                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(2000, 5000));
                            }
                            break;
                        case EVENT_SHATTERING_THROW:
                            {
                                if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    if (Unit* target = me->GetVictim())
                                    {
                                        if (target->HasAuraWithMechanic(1 << MECHANIC_IMMUNE_SHIELD))
                                        {
                                            DoCast(target, SPELL_SHATTERING_THROW);
                                            events.ScheduleEvent(EVENT_SHATTERING_THROW, 300000);
                                            break;
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_SHATTERING_THROW, 3000);
                            }
                            break;
                        case EVENT_RETALIATION:
                            {
                                if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED) && HasEnoughEnemiesInRangeForCast(8.f, 3))
                                {
                                    DoCast(SPELL_RETALIATION);
                                    events.ScheduleEvent(EVENT_RETALIATION, 300000);
                                    break;
                                }

                                events.ScheduleEvent(EVENT_RETALIATION, 5000);
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_dk : public CreatureScript
{
    public:
        npc_toc_champion_dk() : CreatureScript("npc_toc_champion_dk") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_MELEE) { }

            enum
            {
                EVENT_CHAINS_OF_ICE         = 1,
                EVENT_DEATH_COIL            = 2,
                EVENT_DEATH_GRIP            = 3,
                EVENT_FROST_STRIKE          = 4,
                EVENT_ICEBOUND_FORTITUDE    = 5,
                EVENT_ICY_TOUCH             = 6,
                EVENT_STRANGULATE           = 7,

                SPELL_CHAINS_OF_ICE         = 66020,
                SPELL_DEATH_COIL            = 66019,
                SPELL_DEATH_GRIP            = 66017,
                SPELL_FROST_STRIKE          = 66047,
                SPELL_ICEBOUND_FORTITUDE    = 66023,
                SPELL_ICY_TOUCH             = 66021,
                SPELL_STRANGULATE           = 66018,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 47518, 51021, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_FROST_STRIKE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_CHAINS_OF_ICE, urand(10000, 15000));
                events.ScheduleEvent(EVENT_STRANGULATE, urand(1000, 1500));
                events.ScheduleEvent(EVENT_DEATH_COIL, urand(15000, 20000));
                events.ScheduleEvent(EVENT_ICY_TOUCH, urand(15000, 20000));
                events.ScheduleEvent(EVENT_DEATH_GRIP, urand(20000, 25000));
                events.ScheduleEvent(EVENT_ICEBOUND_FORTITUDE, urand(25000, 35000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_CHAINS_OF_ICE:
                            DoCastVictim(SPELL_CHAINS_OF_ICE);
                            events.ScheduleEvent(EVENT_CHAINS_OF_ICE, urand(15000, 25000));
                            break;
                        case EVENT_DEATH_COIL:
                            DoCastVictim(SPELL_DEATH_COIL);
                            events.ScheduleEvent(EVENT_DEATH_COIL, urand(5000, 15000));
                            break;
                        case EVENT_DEATH_GRIP:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->IsInRange(target, 5.f, 30.f, false))
                                    {
                                        DoCast(target, SPELL_DEATH_GRIP);
                                        events.RescheduleEvent(EVENT_DEATH_GRIP, urand(10000, 20000));
                                        break;
                                    }
                                }

                                events.RescheduleEvent(EVENT_DEATH_GRIP, 3000);
                            }
                            break;
                        case EVENT_FROST_STRIKE:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_FROST_STRIKE, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_FROST_STRIKE);
                                events.ScheduleEvent(EVENT_FROST_STRIKE, urand(6000, 10000));
                            }
                            break;
                        case EVENT_ICEBOUND_FORTITUDE:
                            {
                                if (HealthBelowPct(50))
                                {
                                    DoCast(SPELL_ICEBOUND_FORTITUDE);
                                    events.RescheduleEvent(EVENT_ICEBOUND_FORTITUDE, urand(20000, 25000));
                                }
                                else
                                    events.RescheduleEvent(EVENT_ICEBOUND_FORTITUDE, 5000);
                            }
                            break;
                        case EVENT_ICY_TOUCH:
                            DoCastVictim(SPELL_ICY_TOUCH);
                            events.ScheduleEvent(EVENT_ICY_TOUCH, urand(10000, 15000));
                            break;
                        case EVENT_STRANGULATE:
                            {
                                typedef DoublePredicateSelector<PowersSelector, DefaultTargetSelector> ManaUserCheck;
                                typedef DoublePredicateSelector<ManaUserCheck, UnitStateSelector> CastingManaUserChecker;

                                PowersSelector powerChecker = PowersSelector(POWER_MANA);
                                DefaultTargetSelector defaultChecker = DefaultTargetSelector(me, 30.f, 0.f, true);
                                UnitStateSelector stateChecker = UnitStateSelector(UNIT_STATE_CASTING);

                                ManaUserCheck manaUserCheck(powerChecker, defaultChecker);
                                CastingManaUserChecker checker(manaUserCheck, stateChecker);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_STRANGULATE);
                                    events.RescheduleEvent(EVENT_STRANGULATE, urand(15000, 25000));
                                }
                                else
                                    events.RescheduleEvent(EVENT_STRANGULATE, 1000);
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_rogue : public CreatureScript
{
    public:
        npc_toc_champion_rogue() : CreatureScript("npc_toc_champion_rogue") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_MELEE) { }

            enum
            {
                EVENT_FAN_OF_KNIVES = 1,
                EVENT_BLIND         = 2,
                EVENT_CLOAK         = 3,
                EVENT_BLADE_FLURRY  = 4,
                EVENT_SHADOWSTEP    = 5,
                EVENT_HEMORRHAGE    = 6,
                EVENT_EVISCERATE    = 7,
                EVENT_WOUND_POISON  = 8,

                SPELL_FAN_OF_KNIVES = 65955,
                SPELL_BLIND         = 65960,
                SPELL_CLOAK         = 65961,
                SPELL_BLADE_FLURRY  = 65956,
                SPELL_SHADOWSTEP    = 66178,
                SPELL_HEMORRHAGE    = 65954,
                SPELL_EVISCERATE    = 65957,
                SPELL_WOUND_POISON  = 65962,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 47422, 49982, EQUIP_NO_CHANGE);
                me->setPowerType(POWER_ENERGY);
                me->SetMaxPower(POWER_ENERGY, 100);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_FAN_OF_KNIVES, urand(5000, 10000));
                events.ScheduleEvent(EVENT_BLIND, urand(10000, 20000));
                events.ScheduleEvent(EVENT_CLOAK, urand(20000, 30000));
                events.ScheduleEvent(EVENT_BLADE_FLURRY, urand(10000, 20000));
                events.ScheduleEvent(EVENT_SHADOWSTEP, urand(20000, 30000));
                events.ScheduleEvent(EVENT_HEMORRHAGE, urand(3000, 10000));
                events.ScheduleEvent(EVENT_EVISCERATE, urand(20000, 40000));
                events.ScheduleEvent(EVENT_WOUND_POISON, urand(5000, 10000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_FAN_OF_KNIVES:
                            {
                                if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED) && HasEnoughEnemiesInRangeForCast(10.f, 3))
                                {
                                    DoCastAOE(SPELL_FAN_OF_KNIVES);
                                    events.ScheduleEvent(EVENT_FAN_OF_KNIVES, urand(10000, 20000));
                                    break;
                                }

                                events.ScheduleEvent(EVENT_FAN_OF_KNIVES, 5000);
                            }
                            break;
                        case EVENT_BLIND:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                    DoCast(target, SPELL_BLIND);

                                events.ScheduleEvent(EVENT_BLIND, urand(10000, 30000));
                            }
                            break;
                        case EVENT_CLOAK:
                            {
                                if (HealthBelowPct(50))
                                {
                                    DoCast(SPELL_CLOAK);
                                    events.RescheduleEvent(EVENT_CLOAK, 90000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_CLOAK, 5000);
                            }
                            break;
                        case EVENT_BLADE_FLURRY:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_BLADE_FLURRY, 5000);
                                    break;
                                }

                                if (SelectTarget(SELECT_TARGET_NEAREST, 0, 10.f, true))
                                {
                                    DoCast(SPELL_BLADE_FLURRY);
                                    events.RescheduleEvent(EVENT_BLADE_FLURRY, 120000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_BLADE_FLURRY, 5000);
                            }
                            break;
                        case EVENT_SHADOWSTEP:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->IsInRange(target, 10.f, 40.f, false))
                                    {
                                        DoCast(target, SPELL_SHADOWSTEP);
                                        events.RescheduleEvent(EVENT_SHADOWSTEP, 30000);
                                        break;
                                    }
                                }

                                events.RescheduleEvent(EVENT_SHADOWSTEP, 5000);
                            }
                            break;
                        case EVENT_HEMORRHAGE:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_HEMORRHAGE, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_HEMORRHAGE);
                                events.ScheduleEvent(EVENT_HEMORRHAGE, urand(3000, 10000));
                            }
                            break;
                        case EVENT_EVISCERATE:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_EVISCERATE, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_EVISCERATE);
                                events.ScheduleEvent(EVENT_EVISCERATE, urand(30000, 40000));
                            }
                            break;
                        case EVENT_WOUND_POISON:
                            DoCastVictim(SPELL_WOUND_POISON);
                            events.ScheduleEvent(EVENT_WOUND_POISON, urand(10000, 20000));
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_enh_shaman : public CreatureScript
{
    public:
        npc_toc_champion_enh_shaman() : CreatureScript("npc_toc_champion_enh_shaman") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature)
                : ChampionAI(creature, AI_MELEE)
                , summons(creature)
            { }

            enum
            {
                EVENT_DPS_EARTH_SHOCK       = 1,
                EVENT_LAVA_LASH             = 2,
                EVENT_STORMSTRIKE           = 3,
                EVENT_DPS_BLOODLUST_HEROISM = 4,
                EVENT_DEPLOY_TOTEM          = 5,
                EVENT_WINDFURY              = 6,

                SPELL_LAVA_LASH             = 65974,
                SPELL_STORMSTRIKE           = 65970,
                SPELL_WINDFURY              = 65976,
                SPELL_EARTH_SHOCK           = 65973,
                AURA_EXHAUSTION             = 57723,
                AURA_SATED                  = 57724,
                SPELL_HEROISM               = 65983,
                SPELL_BLOODLUST             = 65980,
            };

            SummonList summons;
            uint8 totemCount;
            float totemOldCenterX, totemOldCenterY;

            void Reset() override
            {
                ChampionAI::Reset();
                summons.DespawnAll();

                totemCount = 0;
                totemOldCenterX = me->GetPositionX();
                totemOldCenterY = me->GetPositionY();

                SetEquipmentSlots(false, 51803, 48013, EQUIP_NO_CHANGE);
                me->SetCanDualWield(true);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void SummonedCreatureDespawn(Creature* /*summoned*/) override
            {
                --totemCount;
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_DPS_EARTH_SHOCK, urand(5000, 10000));
                events.ScheduleEvent(EVENT_LAVA_LASH, urand(3000, 5000));
                events.ScheduleEvent(EVENT_STORMSTRIKE, urand(2000, 5000));
                events.ScheduleEvent(EVENT_DPS_BLOODLUST_HEROISM, 20000);
                events.ScheduleEvent(EVENT_DEPLOY_TOTEM, 1000);
                events.ScheduleEvent(EVENT_WINDFURY, urand(20000, 50000));
            }

            void JustDied(Unit* killer) override
            {
                ChampionAI::JustDied(killer);
                summons.DespawnAll();
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_DPS_EARTH_SHOCK:
                            {
                                typedef DoublePredicateSelector<PowersSelector, DefaultTargetSelector> ManaUserCheck;
                                typedef DoublePredicateSelector<ManaUserCheck, UnitStateSelector> CastingManaUserChecker;

                                PowersSelector powerChecker = PowersSelector(POWER_MANA);
                                DefaultTargetSelector defaultChecker = DefaultTargetSelector(me, 25.f, 0.f, true);
                                UnitStateSelector stateChecker = UnitStateSelector(UNIT_STATE_CASTING);

                                ManaUserCheck manaUserCheck(powerChecker, defaultChecker);
                                CastingManaUserChecker checker(manaUserCheck, stateChecker);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_EARTH_SHOCK);
                                    events.ScheduleEvent(EVENT_DPS_EARTH_SHOCK, 1000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_DPS_EARTH_SHOCK, urand(10000, 15000));
                            }
                            break;
                        case EVENT_LAVA_LASH:
                            DoCastVictim(SPELL_LAVA_LASH);
                            events.ScheduleEvent(EVENT_LAVA_LASH, urand(5000, 15000));
                            break;
                        case EVENT_STORMSTRIKE:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_STORMSTRIKE, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_STORMSTRIKE);
                                events.ScheduleEvent(EVENT_STORMSTRIKE, urand(8000, 10000));
                            }
                            break;
                        case EVENT_DPS_BLOODLUST_HEROISM:
                            {
                                if (me->getFaction()) //Am i alliance?
                                {
                                    if (!me->HasAura(AURA_EXHAUSTION))
                                        DoCastAOE(SPELL_HEROISM);
                                }
                                else
                                {
                                    if (!me->HasAura(AURA_SATED))
                                        DoCastAOE(SPELL_BLOODLUST);
                                }

                                events.ScheduleEvent(EVENT_DPS_BLOODLUST_HEROISM, 300000);
                            }
                            break;
                        case EVENT_DEPLOY_TOTEM:
                            {
                                if (totemCount < 4 || me->GetDistance2d(totemOldCenterX, totemOldCenterY) > 20.f)
                                {
                                    totemCount = 4;
                                    totemOldCenterX = me->GetPositionX();
                                    totemOldCenterY = me->GetPositionY();
                                }

                                events.ScheduleEvent(EVENT_DEPLOY_TOTEM, 1000);
                            }
                            break;
                        case EVENT_WINDFURY:
                            DoCastVictim(SPELL_WINDFURY);
                            events.ScheduleEvent(EVENT_WINDFURY, urand(20000, 60000));
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_retro_paladin : public CreatureScript
{
    public:
        npc_toc_champion_retro_paladin() : CreatureScript("npc_toc_champion_retro_paladin") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_MELEE) { }

            enum
            {
                EVENT_AVENGING_WRATH            = 1,
                EVENT_CRUSADER_STRIKE           = 2,
                EVENT_DIVINE_STORM              = 3,
                EVENT_HAMMER_OF_JUSTICE_RET     = 4,
                EVENT_JUDGEMENT_OF_COMMAND      = 5,
                EVENT_REPENTANCE                = 6,
                EVENT_DPS_HAND_OF_PROTECTION    = 7,
                EVENT_DPS_DIVINE_SHIELD         = 8,

                SPELL_AVENGING_WRATH            = 66011,
                SPELL_CRUSADER_STRIKE           = 66003,
                SPELL_DIVINE_STORM              = 66006,
                SPELL_HAMMER_OF_JUSTICE_RET     = 66007,
                SPELL_JUDGEMENT_OF_COMMAND      = 66005,
                SPELL_REPENTANCE                = 66008,
                SPELL_SEAL_OF_COMMAND           = 66004,
                SPELL_FORBEARANCE               = 25771,
                SPELL_DIVINE_SHIELD             = 66010,
                SPELL_HAND_OF_PROTECTION        = 66009,
            };

            void Reset() override
            {
                ChampionAI::Reset();
                SetEquipmentSlots(false, 47519, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            }

            void EnterCombat(Unit* who) override
            {
                ChampionAI::EnterCombat(who);
                DoCast(SPELL_SEAL_OF_COMMAND);
                events.ScheduleEvent(EVENT_AVENGING_WRATH, urand(25000, 35000));
                events.ScheduleEvent(EVENT_CRUSADER_STRIKE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_DIVINE_STORM, urand(10000, 20000));
                events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE_RET, urand(10000, 30000));
                events.ScheduleEvent(EVENT_JUDGEMENT_OF_COMMAND, urand(5000, 15000));
                events.ScheduleEvent(EVENT_REPENTANCE, urand(15000, 30000));
                events.ScheduleEvent(EVENT_DPS_HAND_OF_PROTECTION, urand(20000, 30000));
                events.ScheduleEvent(EVENT_DPS_DIVINE_SHIELD, urand(20000, 30000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_AVENGING_WRATH:
                            DoCast(SPELL_AVENGING_WRATH);
                            events.ScheduleEvent(EVENT_AVENGING_WRATH, 180000);
                            break;
                        case EVENT_CRUSADER_STRIKE:
                            {
                                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED))
                                {
                                    events.ScheduleEvent(EVENT_CRUSADER_STRIKE, 5000);
                                    break;
                                }

                                DoCastVictim(SPELL_CRUSADER_STRIKE);
                                events.ScheduleEvent(EVENT_CRUSADER_STRIKE, urand(10000, 15000));
                            }
                            break;
                        case EVENT_DIVINE_STORM:
                            {
                                if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISARMED) && HasEnoughEnemiesInRangeForCast(10.f, 3))
                                {
                                    DoCastAOE(SPELL_DIVINE_STORM);
                                    events.ScheduleEvent(EVENT_DIVINE_STORM, urand(10000, 20000));
                                    break;
                                }

                                events.ScheduleEvent(EVENT_DIVINE_STORM, 5000);
                            }
                            break;
                        case EVENT_HAMMER_OF_JUSTICE_RET:
                            DoCastVictim(SPELL_HAMMER_OF_JUSTICE_RET);
                            events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE_RET, 40000);
                            break;
                        case EVENT_JUDGEMENT_OF_COMMAND:
                            DoCastVictim(SPELL_JUDGEMENT_OF_COMMAND);
                            events.ScheduleEvent(EVENT_JUDGEMENT_OF_COMMAND, urand(10000, 15000));
                            break;
                        case EVENT_REPENTANCE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                    DoCast(target, SPELL_REPENTANCE);

                                events.ScheduleEvent(EVENT_REPENTANCE, 60000);
                            }
                            break;
                        case EVENT_DPS_HAND_OF_PROTECTION:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(30.f))
                                {
                                    if (!target->HasAura(SPELL_FORBEARANCE))
                                    {
                                        DoCast(target, SPELL_HAND_OF_PROTECTION);
                                        events.RescheduleEvent(EVENT_DPS_HAND_OF_PROTECTION, 300000);
                                    }
                                    else
                                        events.RescheduleEvent(EVENT_DPS_HAND_OF_PROTECTION, 5000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_DPS_HAND_OF_PROTECTION, 5000);
                            }
                            break;
                        case EVENT_DPS_DIVINE_SHIELD:
                            {
                                if (HealthBelowPct(30) && !me->HasAura(SPELL_FORBEARANCE))
                                {
                                    DoCast(me, SPELL_DIVINE_SHIELD);
                                    events.RescheduleEvent(EVENT_DPS_DIVINE_SHIELD, 300000);
                                }
                                else
                                    events.RescheduleEvent(EVENT_DPS_DIVINE_SHIELD, 5000);
                            }
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_pet_warlock : public CreatureScript
{
    public:
        npc_toc_champion_pet_warlock() : CreatureScript("npc_toc_champion_pet_warlock") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_PET) { }

            enum
            {
                EVENT_DEVOUR_MAGIC  = 1,
                EVENT_SPELL_LOCK    = 2,

                SPELL_DEVOUR_MAGIC  = 67518,
                SPELL_SPELL_LOCK    = 67519,
            };

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_DEVOUR_MAGIC, urand(15000, 30000));
                events.ScheduleEvent(EVENT_SPELL_LOCK, urand(15000, 30000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_DEVOUR_MAGIC:
                            DoCastVictim(SPELL_DEVOUR_MAGIC);
                            events.ScheduleEvent(EVENT_DEVOUR_MAGIC, urand(8000, 10000));
                            break;
                        case EVENT_SPELL_LOCK:
                            DoCast(SPELL_SPELL_LOCK);
                            events.ScheduleEvent(EVENT_SPELL_LOCK, urand(24000, 30000));
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_toc_champion_pet_hunter : public CreatureScript
{
    public:
        npc_toc_champion_pet_hunter() : CreatureScript("npc_toc_champion_pet_hunter") { }

    private:
        struct creature_script_impl : public ChampionAI
        {
            creature_script_impl(Creature* creature) : ChampionAI(creature, AI_PET) { }

            enum
            {
                EVENT_SPELL_CLAW    = 1,

                SPELL_CLAW          = 67793,
            };

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_SPELL_CLAW, urand(5000, 10000));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_SPELL_CLAW:
                            DoCastVictim(SPELL_CLAW);
                            events.ScheduleEvent(EVENT_SPELL_CLAW, urand(5000, 10000));
                            break;
                        default:
                            ExecuteEvent(eventId);
                            break;
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class spell_toc_champion_warl_unstable_affliction : public SpellScriptLoader
{
    public:
        spell_toc_champion_warl_unstable_affliction() : SpellScriptLoader("spell_toc_champion_warl_unstable_affliction") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_UNSTABLE_AFFLICTION_DISPEL = 65813,
            };

            void HandleDispel(DispelInfo* dispelInfo)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell(dispelInfo->GetDispeller(), SPELL_UNSTABLE_AFFLICTION_DISPEL, true, NULL, GetEffect(EFFECT_0));
            }

            void Register() override
            {
                AfterDispel += AuraDispelFn(aura_script_impl::HandleDispel);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_toc_champion_death_grip : public SpellScriptLoader
{
    public:
        spell_toc_champion_death_grip() : SpellScriptLoader("spell_toc_champion_death_grip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_DEATH_GRIP_PULL = 64431,
            };

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (target && caster)
                    target->CastSpell(caster, SPELL_DEATH_GRIP_PULL);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_toc_champion_bloodlust : public SpellScriptLoader
{
    public:
        spell_toc_champion_bloodlust() : SpellScriptLoader("spell_toc_champion_bloodlust") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                AURA_SATED = 57724,
            };

            WorldObjectList m_targets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::UnitAuraCheck(true, AURA_SATED));
                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.swap(m_targets);
            }

            void ApplyDebuff()
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, AURA_SATED, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ALLY);
                AfterHit += SpellHitFn(spell_script_impl::ApplyDebuff);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_toc_champion_heroism : public SpellScriptLoader
{
    public:
        spell_toc_champion_heroism() : SpellScriptLoader("spell_toc_champion_heroism") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                AURA_EXHAUSTION = 57723,
            };

            WorldObjectList m_targets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::UnitAuraCheck(true, AURA_EXHAUSTION));
                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.swap(m_targets);
            }

            void ApplyDebuff()
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, AURA_EXHAUSTION, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ALLY);
                AfterHit += SpellHitFn(spell_script_impl::ApplyDebuff);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_toc_champion_disengage : public SpellScriptLoader
{
    public:
        spell_toc_champion_disengage() : SpellScriptLoader("spell_toc_champion_disengage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, 65870, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_faction_champions()
{
    new boss_toc_champion_controller();
    new npc_toc_champion_druid();
    new npc_toc_champion_shaman();
    new npc_toc_champion_paladin();
    new npc_toc_champion_priest();
    new npc_toc_champion_shadow_priest();
    new npc_toc_champion_mage();
    new npc_toc_champion_warlock();
    new npc_toc_champion_hunter();
    new npc_toc_champion_boomkin();
    new npc_toc_champion_warrior();
    new npc_toc_champion_dk();
    new npc_toc_champion_rogue();
    new npc_toc_champion_enh_shaman();
    new npc_toc_champion_retro_paladin();
    new npc_toc_champion_pet_warlock();
    new npc_toc_champion_pet_hunter();

    new spell_toc_champion_warl_unstable_affliction();
    new spell_toc_champion_death_grip();
    new spell_toc_champion_bloodlust();
    new spell_toc_champion_heroism();
    new spell_toc_champion_disengage();
}

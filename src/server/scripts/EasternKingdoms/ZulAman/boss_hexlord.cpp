/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2007 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "zulaman.h"

enum
{
    // Death Knight
    SPELL_DK_PLAGUE_STRIKE                  = 61600,
    SPELL_DK_DEATH_AND_DECAY                = 61603,
    SPELL_DK_BLOOD_WORMS                    = 97628,
    SPELL_DK_BLOOD_WORMS_HEAL               = 97630,

    // Druid
    SPELL_DR_TYPHOON                        = 97636,
    SPELL_DR_MOONFIRE                       = 43545,
    SPELL_DR_LIFEBLOOM                      = 43421,
    SPELL_DR_LIFEBLOOM_FINAL_HEAL           = 43422,

    // Hunter
    SPELL_HU_EXPLOSIVE_TRAP                 = 43444,
    SPELL_HU_FREEZING_TRAP                  = 43447,
    SPELL_HU_SNAKE_TRAP                     = 43449,

    // Mage
    SPELL_MG_FROST_NOVA                     = 43426,
    SPELL_MG_ICE_LANCE                      = 43427,
    SPELL_MG_FROSTBOLT                      = 43428,

    // Paladin
    SPELL_PA_CONSECRATION                   = 43429,
    SPELL_PA_AVENGING_WRATH                 = 43430,
    SPELL_PA_HOLY_LIGHT                     = 43451,

    // Priest
    SPELL_PR_FLASH_HEAL                     = 43431,
    SPELL_PR_PSYCHIC_SCREAM                 = 43432,
    SPELL_PR_SHADOW_WORD_PAIN               = 97642,

    // Rogue
    SPELL_RO_BLIND                          = 43433,
    SPELL_RO_SLICE_DICE                     = 43457,
    SPELL_RO_WOUND_POISON                   = 43461,

    // Shaman
    SPELL_SH_CHAIN_LIGHT                    = 43435,
    SPELL_SH_FIRE_NOVA_TOTEM                = 43436,
    SPELL_SH_HEALING_WAVE                   = 43548,

    // Warlock
    SPELL_WL_CURSE_OF_DOOM                  = 43439,
    SPELL_WL_RAIN_OF_FIRE                   = 43440,
    SPELL_WL_UNSTABLE_AFFL                  = 43522,
    SPELL_WL_UNSTABLE_AFFL_DISPEL           = 43523,

    // Warrior
    SPELL_WR_MORTAL_STRIKE                  = 43441,
    SPELL_WR_HEROIC_LEAP                    = 97521,
    SPELL_WR_SPELL_REFLECT                  = 43443,

    // Hex Lord Malacrass
    EVENT_SPIRIT_BOLTS                      = 1,
    EVENT_DRAIN_POWER                       = 2,
    EVENT_SIPHON_SOUL                       = 3,
    EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_0   = 4,
    EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_1   = 5,
    EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_2   = 6,
    EVENT_CHECK_ROOM_POSITION               = 7,
    // Blood Worm
    EVENT_BLOOD_WORM_CHECK                  = 1,
    // Alyson Antille
    EVENT_ARCANE_TORRENT                    = 1,
    EVENT_FLASH_HEAL                        = 2,
    EVENT_EMPOWERED_SMITE                   = 3,
    // Slither
    EVENT_VENOM_SPIT                        = 1,
    // Gazakroth
    EVENT_FIREBOLT                          = 1,
    // Darkheart
    EVENT_PSYCHIC_WAIL                      = 1,
    EVENT_WAIL_OF_SOULS                     = 2,

    HEXLORD_YELL_AGGRO                      = 0,
    HEXLORD_YELL_BOLT                       = 1,
    HEXLORD_YELL_SOUL                       = 2,
    HEXLORD_YELL_DIED                       = 3,
    HEXLORD_YELL_KILL_PLAYER                = 4,
    HEXLORD_YELL_DRAIN                      = 5,
    HEXLORD_YELL_MINION_DIED                = 6,

    DATA_NULL_CLASS                         = 21,
    DATA_HEXLORD_CLASS                      = 10,
};

enum TargetType
{
    TARGET_TYPE_SELF                        = 0,
    TARGET_TYPE_VICTIM                      = 1,
    TARGET_TYPE_RANDOM_ENEMY                = 2,
    TARGET_TYPE_FARTHEST_ENEMY              = 3,
    TARGET_TYPE_HEAL                        = 4,
    TARGET_TYPE_AOE                         = 5,
};

struct PlayerAbilityStruct
{
    uint32 spell;
    TargetType target;
    uint32 cooldown;
};

static PlayerAbilityStruct PlayerAbility[][3] =
{
    // 1 warrior
    {
        {SPELL_WR_SPELL_REFLECT, TARGET_TYPE_SELF, 10000},
        {SPELL_WR_HEROIC_LEAP, TARGET_TYPE_FARTHEST_ENEMY, 10000},
        {SPELL_WR_MORTAL_STRIKE, TARGET_TYPE_VICTIM, 6000}
    },
    // 2 paladin
    {
        {SPELL_PA_CONSECRATION, TARGET_TYPE_AOE, 10000},
        {SPELL_PA_HOLY_LIGHT, TARGET_TYPE_HEAL, 10000},
        {SPELL_PA_AVENGING_WRATH, TARGET_TYPE_SELF, 10000}
    },
    // 3 hunter
    {
        {SPELL_HU_EXPLOSIVE_TRAP, TARGET_TYPE_AOE, 10000},
        {SPELL_HU_FREEZING_TRAP, TARGET_TYPE_AOE, 10000},
        {SPELL_HU_SNAKE_TRAP, TARGET_TYPE_AOE, 10000}
    },
    // 4 rogue
    {
        {SPELL_RO_WOUND_POISON, TARGET_TYPE_VICTIM, 5000},
        {SPELL_RO_SLICE_DICE, TARGET_TYPE_SELF, 10000},
        {SPELL_RO_BLIND, TARGET_TYPE_RANDOM_ENEMY, 10000}
    },
    // 5 priest
    {
        {SPELL_PR_SHADOW_WORD_PAIN, TARGET_TYPE_RANDOM_ENEMY, 10000},
        {SPELL_PR_FLASH_HEAL, TARGET_TYPE_HEAL, 10000},
        {SPELL_PR_PSYCHIC_SCREAM, TARGET_TYPE_AOE, 10000}
    },
    // 6 Death Knight
    {
        {SPELL_DK_PLAGUE_STRIKE, TARGET_TYPE_VICTIM, 10000},
        {SPELL_DK_DEATH_AND_DECAY, TARGET_TYPE_RANDOM_ENEMY, 10000},
        {SPELL_DK_BLOOD_WORMS, TARGET_TYPE_RANDOM_ENEMY, 6000}
    },
    // 7 shaman
    {
        {SPELL_SH_FIRE_NOVA_TOTEM, TARGET_TYPE_AOE, 10000},
        {SPELL_SH_HEALING_WAVE, TARGET_TYPE_HEAL, 10000},
        {SPELL_SH_CHAIN_LIGHT, TARGET_TYPE_RANDOM_ENEMY, 8000}
    },
    // 8 mage
    {
        {SPELL_MG_FROST_NOVA, TARGET_TYPE_AOE, 8000},
        {SPELL_MG_FROSTBOLT, TARGET_TYPE_RANDOM_ENEMY, 5000},
        {SPELL_MG_ICE_LANCE, TARGET_TYPE_RANDOM_ENEMY, 2000}
    },
    // 9 warlock
    {
        {SPELL_WL_CURSE_OF_DOOM, TARGET_TYPE_RANDOM_ENEMY, 10000},
        {SPELL_WL_RAIN_OF_FIRE, TARGET_TYPE_RANDOM_ENEMY, 10000},
        {SPELL_WL_UNSTABLE_AFFL, TARGET_TYPE_RANDOM_ENEMY, 10000}
    },
    // 11 druid
    {
        {SPELL_DR_LIFEBLOOM, TARGET_TYPE_HEAL, 10000},
        {SPELL_DR_MOONFIRE, TARGET_TYPE_RANDOM_ENEMY, 10000},
        {SPELL_DR_TYPHOON, TARGET_TYPE_RANDOM_ENEMY, 8000}
    }
};

const Position MinionSpawnPos[2]=
{
    {125.58f, 923.153f, 33.9725f, 1.58825f},
    {109.30f, 923.050f, 33.9726f, 1.55334f},
};

const float RoomCenter[2] = {118.261f, 968.298f};

class boss_hexlord_malacrass : public CreatureScript
{
    public:
        boss_hexlord_malacrass() : CreatureScript("boss_hexlord_malacrass") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_HEXLORD_EVENT) { }

            ObjectGuid minionGUID[2];
            uint8 currSoulPlayerClass;

            void InitializeAI()
            {
                uint32 MinionEntry[4]=
                {
                    24240,
                    24242,
                    24244,
                    24246,
                };

                std::random_shuffle(MinionEntry, MinionEntry + 4);

                if (me->IsAlive())
                    for (uint8 i = 0; i < 2; ++i)
                        if (Creature* minion = me->SummonCreature(MinionEntry[i], MinionSpawnPos[i]))
                            minionGUID[i] = minion->GetGUID();

                Reset();
            }

            void Reset()
            {
                _Reset();
                currSoulPlayerClass = 0;
            }

            void JustReachedHome() override
            {
                for (uint8 i = 0; i < 2; ++i)
                {
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, minionGUID[i]))
                    {
                        minion->SetReactState(REACT_PASSIVE);
                        minion->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                        if (!minion->IsAlive())
                        {
                            minion->Respawn();
                            minion->SetHomePosition(MinionSpawnPos[i]);
                            minion->NearTeleportTo(MinionSpawnPos[i]);
                        }
                    }
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == DATA_HEXLORD_CLASS)
                {
                    if (data != DATA_NULL_CLASS)
                    {
                        currSoulPlayerClass = data;
                        events.Reset();
                        events.ScheduleEvent(EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_0, PlayerAbility[currSoulPlayerClass][0].cooldown + irand(-0.5 * PlayerAbility[currSoulPlayerClass][0].cooldown, 0.5 * PlayerAbility[currSoulPlayerClass][0].cooldown));
                        events.ScheduleEvent(EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_1, PlayerAbility[currSoulPlayerClass][1].cooldown + irand(-0.5 * PlayerAbility[currSoulPlayerClass][1].cooldown, 0.5 * PlayerAbility[currSoulPlayerClass][1].cooldown));
                        events.ScheduleEvent(EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_2, PlayerAbility[currSoulPlayerClass][2].cooldown + irand(-0.5 * PlayerAbility[currSoulPlayerClass][2].cooldown, 0.5 * PlayerAbility[currSoulPlayerClass][2].cooldown));
                    }
                    else
                    {
                        events.Reset();
                        events.ScheduleEvent(EVENT_SPIRIT_BOLTS, 1000);
                    }
                }
            }

            void CastSpell(uint32 spell, TargetType target_type)
            {
                Unit* target = NULL;

                switch (target_type)
                {
                    case TARGET_TYPE_VICTIM:
                        target = me->GetVictim();
                        break;
                    case TARGET_TYPE_RANDOM_ENEMY:
                        target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50, true);
                        break;
                    case TARGET_TYPE_FARTHEST_ENEMY:
                        target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 50, true);
                        break;
                    case TARGET_TYPE_SELF:
                        target = me;
                        break;
                    case TARGET_TYPE_HEAL:
                        target = DoSelectLowestHpFriendly(50, 0);
                        break;
                    case TARGET_TYPE_AOE:
                        break;
                }

                if (target || target_type == TARGET_TYPE_AOE)
                    me->CastSpell(target, spell, false);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 52827)
                    summons.Summon(summoned);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                switch (summoned->GetEntry())
                {
                    case 24240:
                    case 24242:
                    case 24244:
                    case 24246:
                        Talk(HEXLORD_YELL_MINION_DIED);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(HEXLORD_YELL_AGGRO);
                events.ScheduleEvent(EVENT_SPIRIT_BOLTS, urand(3000, 7000));
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);

                for (uint8 i = 0; i < 2; ++i)
                {
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, minionGUID[i]))
                    {
                        minion->SetReactState(REACT_AGGRESSIVE);
                        minion->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        minion->SetInCombatWithZone();
                    }
                }
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(HEXLORD_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(HEXLORD_YELL_DIED);

                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, minionGUID[i]))
                        minion->DespawnOrUnsummon();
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
                        case EVENT_SPIRIT_BOLTS:
                            Talk(HEXLORD_YELL_BOLT);
                            me->CastSpell(me, 43383, false);
                            events.ScheduleEvent(EVENT_DRAIN_POWER, 6000);
                            break;
                        case EVENT_DRAIN_POWER:
                            Talk(HEXLORD_YELL_DRAIN);
                            me->CastSpell((Unit*)NULL, 44131, false);
                            events.ScheduleEvent(EVENT_SIPHON_SOUL, 1000);
                            break;
                        case EVENT_SIPHON_SOUL:
                            Talk(HEXLORD_YELL_SOUL);
                            me->CastSpell((Unit*)NULL, 43498, false);
                            break;
                        case EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_0:
                            CastSpell(PlayerAbility[currSoulPlayerClass][0].spell, PlayerAbility[currSoulPlayerClass][0].target);
                            events.ScheduleEvent(EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_0, PlayerAbility[currSoulPlayerClass][0].cooldown + irand(-0.5 * PlayerAbility[currSoulPlayerClass][0].cooldown, 0.5 * PlayerAbility[currSoulPlayerClass][0].cooldown));
                            break;
                        case EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_1:
                            CastSpell(PlayerAbility[currSoulPlayerClass][1].spell, PlayerAbility[currSoulPlayerClass][1].target);
                            events.ScheduleEvent(EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_1, PlayerAbility[currSoulPlayerClass][1].cooldown + irand(-0.5 * PlayerAbility[currSoulPlayerClass][1].cooldown, 0.5 * PlayerAbility[currSoulPlayerClass][1].cooldown));
                            break;
                        case EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_2:
                            CastSpell(PlayerAbility[currSoulPlayerClass][2].spell, PlayerAbility[currSoulPlayerClass][2].target);
                            events.ScheduleEvent(EVENT_SIPHON_SOUL_CAST_PLAYER_SPELL_2, PlayerAbility[currSoulPlayerClass][2].cooldown + irand(-0.5 * PlayerAbility[currSoulPlayerClass][2].cooldown, 0.5 * PlayerAbility[currSoulPlayerClass][2].cooldown));
                            break;
                        case EVENT_CHECK_ROOM_POSITION:
                            {
                                if (me->GetExactDist2dSq(RoomCenter[0], RoomCenter[1]) > 2500.0f)
                                {
                                    ScriptedAI::EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hexlord_blood_worm : public CreatureScript
{
    public:
        npc_hexlord_blood_worm() : CreatureScript("npc_hexlord_blood_worm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            ObjectGuid hexlordGUID;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);

                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    if (Creature* _Hexlord = Unit::GetCreature(*me, instance->GetGuidData(DATA_HEXLORD)))
                    {
                        if (_Hexlord->IsAlive() && _Hexlord->IsAIEnabled())
                        {
                            _Hexlord->AI()->JustSummoned(me);
                            hexlordGUID = _Hexlord->GetGUID();
                            events.ScheduleEvent(EVENT_BLOOD_WORM_CHECK, 100);
                        }
                        else
                            me->DespawnOrUnsummon();
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_BLOOD_WORM_CHECK)
                {
                    if (Creature* hexlord = ObjectAccessor::GetCreature(*me, hexlordGUID))
                    {
                        float x, y;
                        float dist = me->GetExactDist2d(hexlord);

                        if (dist < 2.5f)
                        {
                            me->StopMoving();
                            me->CastSpell((Unit*)NULL, SPELL_DK_BLOOD_WORMS_HEAL, false);
                            me->DespawnOrUnsummon(1500);
                        }
                        else
                        {
                            me->GetNearPoint2D(x, y, dist - 2.0f, me->GetAngle(hexlord));
                            Movement::MoveSplineInit init(me);
                            init.MoveTo(x, y, hexlord->GetPositionZ());
                            init.Launch();
                            events.ScheduleEvent(EVENT_BLOOD_WORM_CHECK, 250);
                        }
                    }
                }
            }
        };
};

class boss_alyson_antille : public CreatureScript
{
    public:
        boss_alyson_antille() : CreatureScript("boss_alyson_antille") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ARCANE_TORRENT, urand(7000, 14000));
                events.ScheduleEvent(EVENT_FLASH_HEAL, urand(5000, 12000));
                events.ScheduleEvent(EVENT_EMPOWERED_SMITE, urand(3000, 5000));
            }

            void KilledUnit(Unit* victim)
            {
                if (me->IsSummon() && victim->GetTypeId() == TYPEID_PLAYER)
                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        if (summoner->IsAIEnabled())
                            summoner->AI()->Talk(HEXLORD_YELL_KILL_PLAYER);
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
                        case EVENT_ARCANE_TORRENT:
                            me->CastSpell((Unit*)NULL, 33390, false);
                            events.ScheduleEvent(EVENT_ARCANE_TORRENT, urand(7000, 14000));
                            break;
                        case EVENT_FLASH_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(50, 0))
                                    me->CastSpell(target, 43575, false);

                                events.ScheduleEvent(EVENT_FLASH_HEAL, urand(5000, 12000));
                            }
                            break;
                        case EVENT_EMPOWERED_SMITE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50, true))
                                    me->CastSpell(target, 97510, false);

                                events.ScheduleEvent(EVENT_EMPOWERED_SMITE, urand(3000, 5000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_slither : public CreatureScript
{
    public:
        boss_slither() : CreatureScript("boss_slither") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_VENOM_SPIT, 1000);
            }

            void KilledUnit(Unit* victim)
            {
                if (me->IsSummon() && victim->GetTypeId() == TYPEID_PLAYER)
                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        if (summoner->IsAIEnabled())
                            summoner->AI()->Talk(HEXLORD_YELL_KILL_PLAYER);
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

                if (events.ExecuteEvent() == EVENT_VENOM_SPIT)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50, true, -43579))
                        me->CastSpell(target, 43579, false);

                    events.ScheduleEvent(EVENT_VENOM_SPIT, urand(2000, 3000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_gazakroth : public CreatureScript
{
    public:
        boss_gazakroth() : CreatureScript("boss_gazakroth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FIREBOLT, 500);
            }

            void KilledUnit(Unit* victim)
            {
                if (me->IsSummon() && victim->GetTypeId() == TYPEID_PLAYER)
                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        if (summoner->IsAIEnabled())
                            summoner->AI()->Talk(HEXLORD_YELL_KILL_PLAYER);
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

                if (events.ExecuteEvent() == EVENT_FIREBOLT)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50, true))
                        me->CastSpell(target, 43584, false);

                    events.ScheduleEvent(EVENT_FIREBOLT, urand(500, 1500));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_darkheart : public CreatureScript
{
    public:
        boss_darkheart() : CreatureScript("boss_darkheart") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_PSYCHIC_WAIL, urand(7000, 14000));
                events.ScheduleEvent(EVENT_WAIL_OF_SOULS, urand(3000, 7000));
            }

            void KilledUnit(Unit* victim)
            {
                if (me->IsSummon() && victim->GetTypeId() == TYPEID_PLAYER)
                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        if (summoner->IsAIEnabled())
                            summoner->AI()->Talk(HEXLORD_YELL_KILL_PLAYER);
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
                        case EVENT_PSYCHIC_WAIL:
                            me->CastSpell((Unit*)NULL, 43590, false);
                            events.ScheduleEvent(EVENT_PSYCHIC_WAIL, urand(7000, 14000));
                            break;
                        case EVENT_WAIL_OF_SOULS:
                            me->CastSpell((Unit*)NULL, 97511, false);
                            events.ScheduleEvent(EVENT_WAIL_OF_SOULS, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_siphon_soul_targeting : public SpellScriptLoader
{
    public:
        spell_siphon_soul_targeting() : SpellScriptLoader("spell_siphon_soul_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitPlayer();

                if (caster && target)
                    caster->CastSpell(target, 43501, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_siphon_soul : public SpellScriptLoader
{
    public:
        spell_siphon_soul() : SpellScriptLoader("spell_siphon_soul") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (caster->GetTypeId() == TYPEID_UNIT && caster->IsAIEnabled())
                        caster->ToCreature()->AI()->SetData(DATA_HEXLORD_CLASS, GetTarget()->getClass() == CLASS_DRUID ? GetTarget()->getClass() - 2 : GetTarget()->getClass() - 1);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (caster->GetTypeId() == TYPEID_UNIT && caster->IsAIEnabled())
                        caster->ToCreature()->AI()->SetData(DATA_HEXLORD_CLASS, DATA_NULL_CLASS);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_hexlord_unstable_affliction : public SpellScriptLoader
{
    public:
        spell_hexlord_unstable_affliction() : SpellScriptLoader("spell_hexlord_unstable_affliction") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleDispel(DispelInfo* dispelInfo)
            {
                GetCaster()->CastSpell(dispelInfo->GetDispeller(), SPELL_WL_UNSTABLE_AFFL_DISPEL, true);
            }

            void Register()
            {
                AfterDispel += AuraDispelFn(aura_script_impl::HandleDispel);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_hexlord_lifebloom : public SpellScriptLoader
{
    public:
        spell_hexlord_lifebloom() : SpellScriptLoader("spell_hexlord_lifebloom") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE && GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL)
                    return;

                GetTarget()->CastSpell(GetTarget(), SPELL_DR_LIFEBLOOM_FINAL_HEAL, true, NULL, aurEff, GetCasterGUID());
            }

            void Register()
            {
                 AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_HEAL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_hex_lord_malacrass()
{
    new boss_hexlord_malacrass();
    new boss_alyson_antille();
    new boss_slither();
    new boss_gazakroth();
    new boss_darkheart();
    new npc_hexlord_blood_worm();

    new spell_siphon_soul_targeting();
    new spell_siphon_soul();
    new spell_hexlord_unstable_affliction();
    new spell_hexlord_lifebloom();
}

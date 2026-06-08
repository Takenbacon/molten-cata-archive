#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuras.h"
#include "end_time.h"

enum
{
    ACTION_HOURGLASS_USED   = -1,
    ACTION_PLAYER_TO_BEGIN  = -2,
    ACTION_MINION_SPECIAL   = -3,
    ACTION_MINION_DIED      = -4,
    ACTION_MINION_ENGAGED   = -5,
};

struct CreatureObjectEntrySpawn
{
    uint32 entry;
    Position pos;
};

const CreatureObjectEntrySpawn InfiniteMinionSP[4] =
{
    { 54923, { 4124.25f, -407.835f, 122.155f, 4.13643f } },
    { 54923, { 4088.73f, -414.411f, 120.696f, 5.70723f } },
    { 54920, { 4104.93f, -405.556f, 120.733f, 4.83456f } },
    { 54920, { 4085.56f, -430.510f, 121.071f, 6.17846f } },
};

class boss_murozond : public CreatureScript
{
    public:
        boss_murozond() : CreatureScript("boss_murozond") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<spell_script_impl>(creature);
        }

        struct spell_script_impl : public BossAI
        {
            spell_script_impl(Creature* creature)
                : BossAI(creature, TYPE_MUROZOND)
                , minions(creature)
                , deadMinionsCount(0)
                , encounterState(ENCOUNTER_STATE_NONE)
            { }

            enum
            {
                EVENT_DISTORTION_BOMB           = 1,
                EVENT_PLAYER_MOVE_TO_IMAGES     = 2,
                EVENT_PLAYER_TO_BEGIN           = 3,
                EVENT_EXIT_TIME_HALT            = 4,
                EVENT_DISTORTION_BOMB_2         = 5,
                EVENT_TEMPORAL_BLAST            = 6,
                EVENT_INFINITE_BREATH           = 7,
                EVENT_TAIL_SWEEP                = 8,
                EVENT_FLY_TO_FIGHT              = 9,
                EVENT_FLY_TO_FIGHT_DONE         = 10,
                EVENT_BOSS_DIED                 = 11,
                EVENT_ENGAGE                    = 12,

                MUROZOND_YELL_INTRO_1           = 1,
                MUROZOND_YELL_INTRO_2           = 2,
                MUROZOND_YELL_AGGRO             = 3,
                MUROZOND_YELL_HOURGLASS_1       = 4,
                MUROZOND_YELL_HOURGLASS_2       = 5,
                MUROZOND_YELL_HOURGLASS_3       = 6,
                MUROZOND_YELL_HOURGLASS_4       = 7,
                MUROZOND_YELL_HOURGLASS_5       = 8,
                MUROZOND_YELL_KILL_PLAYER       = 9,
                MUROZOND_YELL_DIED              = 10,

                ENCOUNTER_STATE_NONE            = 0x0,
                ENCOUNTER_STATE_INTRO_YELL      = 0x1,
                ENCOUNTER_STATE_MINION_ENGAGE   = 0x2,
                ENCOUNTER_STATE_ENRAGE          = 0x4,
                ENCOUNTER_STATE_DEATH_EVENT     = 0x8,
            };

            SummonList minions;
            uint8 hourglassCount;
            uint8 deadMinionsCount;
            uint8 encounterState;

            void InitializeAI()
            {
                bool locked = instance->GetData(TYPE_MUROZOND_LOCK) == DATA_LOCKED;

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* minion = me->SummonCreature(InfiniteMinionSP[i].entry, InfiniteMinionSP[i].pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                    {
                        if (minion->IsAIEnabled())
                            minion->AI()->DoAction(ACTION_MINION_SPECIAL);

                        if (locked)
                        {
                            minion->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            minion->SetReactState(REACT_PASSIVE);
                        }
                    }
                }

                Reset();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                ResetEncounter();
                ClearEncounterState(ENCOUNTER_STATE_ENRAGE | ENCOUNTER_STATE_DEATH_EVENT);
                hourglassCount = 5;
                me->SetReactState(REACT_PASSIVE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
            }

            void ResetEncounter()
            {
                RemoveDistortionBomb();
                instance->DoRemoveAurasDueToSpellOnPlayers(102668);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(TYPE_HOURGLASS_OF_TIME)))
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void ClearEncounterState(uint32 state)
            {
                encounterState &= ~state;
            }

            void RemoveDistortionBomb()
            {
                me->InterruptSpell(CURRENT_GENERIC_SPELL, true);
                me->CancelMissile(102516);
                me->CancelMissile(101983);

                const Unit::DynObjectList& dList = me->getDynObjectList();

                for (Unit::DynObjectList::const_iterator itr = dList.begin(); itr != dList.end(); ++itr)
                {
                    DynamicObject* dynObj = *itr;

                    if (dynObj->GetSpellId() == 101984)
                    {
                        float x, y, z;
                        dynObj->GetPosition(x, y, z);
                        dynObj->SetDuration(500);
                        me->CastSpell(x, y, z, 102652, false);
                    }
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54920:
                    case 54923:
                        minions.Summon(summoned);
                        break;
                    default:
                        summons.Summon(summoned);
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54920:
                    case 54923:
                        minions.Despawn(summoned);
                        break;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_HOURGLASS_USED:
                        {
                            if (hourglassCount > 0)
                            {
                                --hourglassCount;

                                switch (hourglassCount)
                                {
                                    case 4:
                                        Talk(MUROZOND_YELL_HOURGLASS_1);
                                        break;
                                    case 3:
                                        Talk(MUROZOND_YELL_HOURGLASS_2);
                                        break;
                                    case 2:
                                        Talk(MUROZOND_YELL_HOURGLASS_3);
                                        break;
                                    case 1:
                                        Talk(MUROZOND_YELL_HOURGLASS_4);
                                        break;
                                    case 0:
                                        Talk(MUROZOND_YELL_HOURGLASS_5);
                                        break;
                                }

                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                me->CastStop();
                                RemoveDistortionBomb();
                                events.DelayEvents(5000);
                                events.ScheduleEvent(EVENT_PLAYER_MOVE_TO_IMAGES, 2000);

                                Map::PlayerList const &lPlayers = me->GetMap()->GetPlayers();

                                for (Map::PlayerList::const_iterator itr = lPlayers.begin(); itr != lPlayers.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        player->CastSpell(player, 102364, false);
                                        player->SetPower(POWER_ALTERNATE_POWER, hourglassCount);
                                    }
                                }

                                if (!hourglassCount)
                                    if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(TYPE_HOURGLASS_OF_TIME)))
                                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                            }
                        }
                        break;
                    case ACTION_MINION_ENGAGED:
                        {
                            if (!HasEncounterState(ENCOUNTER_STATE_INTRO_YELL))
                            {
                                AddEncounterState(ENCOUNTER_STATE_INTRO_YELL);
                                Talk(MUROZOND_YELL_INTRO_1);
                            }

                            if (!HasEncounterState(ENCOUNTER_STATE_MINION_ENGAGE))
                            {
                                AddEncounterState(ENCOUNTER_STATE_MINION_ENGAGE);

                                for (SummonList::const_iterator itr = minions.begin(); itr != minions.end(); ++itr)
                                    if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                        if (minion->IsAlive())
                                            minion->SetInCombatWithZone();

                                ClearEncounterState(ENCOUNTER_STATE_MINION_ENGAGE);
                            }
                        }
                        break;
                    case ACTION_MINION_DIED:
                        {
                            ++deadMinionsCount;

                            if (deadMinionsCount == 4)
                            {
                                Talk(MUROZOND_YELL_INTRO_2);
                                me->SetHomePosition(4181.117f, -420.2193f, 138.3806f, 3.106686f);
                                me->GetMotionMaster()->MoveSplinePoint(4181.117f, -420.2193f, 138.3806f, 10.f, true, true, NULL, 3.106686f);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }
                        }
                        break;
                    case ACTION_BOSS_UNLOCKED:
                        {
                            for (SummonList::const_iterator itr = minions.begin(); itr != minions.end(); ++itr)
                            {
                                if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                {
                                    minion->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    minion->SetReactState(REACT_AGGRESSIVE);
                                }
                            }
                        }
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= 30 && !HasEncounterState(ENCOUNTER_STATE_ENRAGE))
                {
                    AddEncounterState(ENCOUNTER_STATE_ENRAGE);
                    events.ScheduleEvent(EVENT_DISTORTION_BOMB_2, 2000);
                }

                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (!HasEncounterState(ENCOUNTER_STATE_DEATH_EVENT))
                    {
                        if (Player* player = instance->GetValidLootRecipient())
                            player->RewardPlayerAndGroupAtKill(me, false);

                        AddEncounterState(ENCOUNTER_STATE_DEATH_EVENT);
                        instance->SetBossState(TYPE_MUROZOND, DONE);
                        Talk(MUROZOND_YELL_DIED);
                        ResetEncounter();
                        events.Reset();
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->SetStandState(UNIT_STAND_STATE_DEAD);
                        me->SetReactState(REACT_PASSIVE);
                        me->DeleteThreatList();
                        me->CombatStop();
                        me->StopMoving();
                        me->CastSpell(me, 107550, false);
                        me->CastSpell((Unit*)NULL, 110158, false);
                        me->DespawnOrUnsummon(30000);
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(MUROZOND_YELL_AGGRO);
                me->CastSpell((Unit*)NULL, 101592, false);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

                Map::PlayerList const &lPlayers = me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = lPlayers.begin(); itr != lPlayers.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        player->CastSpell(player, 102668, false);
                        player->SetPower(POWER_ALTERNATE_POWER, 5);
                    }
                }

                if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(TYPE_HOURGLASS_OF_TIME)))
                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                events.ScheduleEvent(EVENT_FLY_TO_FIGHT, 3000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(MUROZOND_YELL_KILL_PLAYER);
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
                        case EVENT_FLY_TO_FIGHT:
                            me->GetMotionMaster()->MoveLand(0, 4181.117f, -420.2193f, 119.7746f);
                            events.ScheduleEvent(EVENT_FLY_TO_FIGHT_DONE, me->GetSplineDuration());
                            break;
                        case EVENT_FLY_TO_FIGHT_DONE:
                            me->SetCanFly(false);
                            me->SetDisableGravity(false);
                            me->SendSetPlayHoverAnim(false);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            events.ScheduleEvent(EVENT_ENGAGE, 1000);
                            break;
                        case EVENT_ENGAGE:
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_DISTORTION_BOMB, 7000);
                            events.ScheduleEvent(EVENT_TEMPORAL_BLAST, urand(7000, 15000));
                            events.ScheduleEvent(EVENT_INFINITE_BREATH, urand(7000, 15000));
                            events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(7000, 15000));
                            break;
                        case EVENT_DISTORTION_BOMB:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 300.0f, true))
                                    me->CastSpell(target, 101983, false);

                                events.ScheduleEvent(EVENT_DISTORTION_BOMB, urand(5000, 15000));
                            }
                            break;
                        case EVENT_PLAYER_MOVE_TO_IMAGES:
                            {
                                EntryCheckPredicate pred(54435);
                                summons.DoAction(ACTION_HOURGLASS_USED, pred);
                                events.ScheduleEvent(EVENT_PLAYER_TO_BEGIN, 2000);
                            }
                            break;
                        case EVENT_PLAYER_TO_BEGIN:
                            {
                                EntryCheckPredicate pred(54435);
                                summons.DoAction(ACTION_PLAYER_TO_BEGIN, pred);
                                events.ScheduleEvent(EVENT_EXIT_TIME_HALT, 1000);
                            }
                            break;
                        case EVENT_EXIT_TIME_HALT:
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_DISTORTION_BOMB_2:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 300.0f, true))
                                    me->CastSpell(target, 102516, false);

                                events.ScheduleEvent(EVENT_DISTORTION_BOMB_2, urand(2000, 5000));
                            }
                            break;
                        case EVENT_TEMPORAL_BLAST:
                            me->CastSpell((Unit*)NULL, 102381, false);
                            events.ScheduleEvent(EVENT_TEMPORAL_BLAST, urand(7000, 15000));
                            break;
                        case EVENT_INFINITE_BREATH:
                            me->CastSpell((Unit*)NULL, 102569, false);
                            events.ScheduleEvent(EVENT_INFINITE_BREATH, urand(7000, 15000));
                            break;
                        case EVENT_TAIL_SWEEP:
                            me->CastSpell((Unit*)NULL, 108589, false);
                            events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(5000, 12000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_murozon_temporal_snapshot_mirror_image : public CreatureScript
{
    public:
        npc_murozon_temporal_snapshot_mirror_image() : CreatureScript("npc_murozon_temporal_snapshot_mirror_image") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summonerPower(0)
                , summonerHealth(0)
            { }

            uint32 summonerPower;
            uint32 summonerHealth;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->SetAnimKit(ANIM_KIT_1, 1552);
                me->CastSpell(summoner, 45206, true);
                me->CastSpell(summoner, 41055, true);
                summoner->CastSpell(me, 45204, true);
                me->CastSpell(me, 102571, true);
                me->CastSpell(me, 102541, true);
                me->CastSpell(me, 69676, true);

                Powers power = summoner->getPowerType();
                uint8 ownerClass = 0;

                switch (power)
                {
                    case POWER_MANA:
                        ownerClass = CLASS_MAGE;
                        break;
                    case POWER_RAGE:
                        ownerClass = CLASS_WARRIOR;
                        break;
                    default:
                        ownerClass = CLASS_ROGUE;
                        break;
                }

                summonerHealth = summoner->GetHealth();
                summonerPower = summoner->GetPower(power);
                me->SetByteValue(UNIT_FIELD_BYTES_0, 1, ownerClass);
                me->setPowerType(power);
                me->SetMaxPower(power, summoner->GetMaxPower(power));
                me->SetPower(power, summonerPower);

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* murozond = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MUROZOND)))
                        if (murozond->IsAIEnabled())
                            murozond->AI()->JustSummoned(me);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_HOURGLASS_USED:
                        {
                            if (Player* summoner = me->ToTempSummon()->GetSummonerPlayer())
                            {
                                if (!summoner->IsAlive())
                                {
                                    summoner->ResurrectPlayer(1.f);
                                    summoner->SpawnCorpseBones();
                                    summoner->SaveToDB();
                                }

                                float speed = summoner->GetExactDist2d(me) / 2;

                                Movement::MoveSplineInit init(summoner);
                                init.SetOrientationInversed();
                                me->GetMotionMaster()->MovePointSmooth(*me, false, false, speed, me->GetOrientation(), &init);
                            }
                        }
                        break;
                    case ACTION_PLAYER_TO_BEGIN:
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, me->ToTempSummon()->GetSummonerGUID()))
                            {
                                if (!player->IsAlive())
                                    return;

                                player->RemoveArenaSpellCooldowns(true);
                                player->SetHealth(summonerHealth);
                                player->SetPower(player->getPowerType(), summonerPower);

                                Unit::AuraMap const auras = player->GetOwnedAuras();

                                for (Unit::AuraMap::const_iterator itr = auras.begin(); itr != auras.end(); ++itr)
                                {
                                    Aura* aura = itr->second;

                                    if (!aura->GetSpellInfo()->IsPositive() && !(aura->GetSpellInfo()->AttributesEx & SPELL_ATTR1_DONT_DISPLAY_IN_AURA_BAR))
                                        aura->Remove();
                                }
                            }
                        }
                        break;
                }
            }
        };
};

class npc_murozond_infinite_suppressor : public CreatureScript
{
    public:
        npc_murozond_infinite_suppressor() : CreatureScript("npc_murozond_infinite_suppressor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , special(false)
            { }

            enum
            {
                EVENT_VOID_SHIELD   = 1,
                EVENT_VOID_STRIKE   = 2,
            };

            EventMap events;
            bool special;

            void Reset()
            {
                events.Reset();
            }

            void JustReachedHome()
            {
                if (special)
                    me->CastSpell((Unit*)NULL, 102534, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_MINION_SPECIAL)
                {
                    special = true;
                    me->CastSpell((Unit*)NULL, 102534, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (special)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_MINION_ENGAGED);

                events.ScheduleEvent(EVENT_VOID_STRIKE, urand(3500, 7000));
                events.ScheduleEvent(EVENT_VOID_SHIELD, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();

                if (special)
                {
                    special = false;

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_MINION_DIED);
                }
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
                        case EVENT_VOID_STRIKE:
                            me->CastSpell(me->GetVictim(), 102598, false);
                            events.ScheduleEvent(EVENT_VOID_STRIKE, urand(3500, 7000));
                            break;
                        case EVENT_VOID_SHIELD:
                            me->CastSpell(me, 102599, false);
                            events.ScheduleEvent(EVENT_VOID_SHIELD, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_murozond_infinite_warden : public CreatureScript
{
    public:
        npc_murozond_infinite_warden() : CreatureScript("npc_murozond_infinite_warden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , special(false)
            { }

            enum
            {
                EVENT_ARCANE_WAVE       = 1,
                EVENT_TEMPORAL_VORTEX   = 2,
            };

            EventMap events;
            bool special;

            void Reset()
            {
                events.Reset();
            }

            void JustReachedHome()
            {
                if (special)
                    me->CastSpell((Unit*)NULL, 102534, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_MINION_SPECIAL)
                {
                    special = true;
                    me->CastSpell((Unit*)NULL, 102534, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (special)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_MINION_ENGAGED);

                events.ScheduleEvent(EVENT_TEMPORAL_VORTEX, urand(3500, 7000));
                events.ScheduleEvent(EVENT_ARCANE_WAVE, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();

                if (special)
                {
                    special = false;

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_MINION_DIED);
                }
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
                        case EVENT_TEMPORAL_VORTEX:
                            me->CastSpell(me->GetVictim(), 102600, false);
                            events.ScheduleEvent(EVENT_TEMPORAL_VORTEX, urand(8000, 16000));
                            break;
                        case EVENT_ARCANE_WAVE:
                            me->CastSpell(me->GetVictim(), 102601, false);
                            events.ScheduleEvent(EVENT_ARCANE_WAVE, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_murozon_hourglass_of_time : public GameObjectScript
{
    public:
        go_murozon_hourglass_of_time() : GameObjectScript("go_murozon_hourglass_of_time") { }

        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                if (Creature* murozond = ObjectAccessor::GetCreature(*go, instance->GetGuidData(TYPE_MUROZOND)))
                    if (murozond->IsAIEnabled())
                        murozond->AI()->DoAction(ACTION_HOURGLASS_USED);

            return false;
        }
};

class spell_murozon_clone_master_health : public SpellScriptLoader
{
    public:
        spell_murozon_clone_master_health() : SpellScriptLoader("spell_murozon_clone_master_health") { }

        class spell_murozon_clone_master_health_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_murozon_clone_master_health_SpellScript)

            void ScriptEffect(SpellEffIndex /*effIndex*/)
            {
                if (!GetHitUnit()->IsSummon())
                    return;

                GetCaster()->SetMaxHealth(GetHitUnit()->ToTempSummon()->GetSummoner()->GetMaxHealth());
                GetCaster()->SetHealth(GetHitUnit()->ToTempSummon()->GetSummoner()->GetHealth());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_murozon_clone_master_health_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_murozon_clone_master_health_SpellScript();
        }
};

class spell_murozon_track_master_helpful_auras : public SpellScriptLoader
{
    public:
        spell_murozon_track_master_helpful_auras() : SpellScriptLoader("spell_murozon_track_master_helpful_auras") { }

        class spell_murozon_track_master_helpful_auras_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_murozon_track_master_helpful_auras_SpellScript)

            void ScriptEffect(SpellEffIndex /*effIndex*/)
            {
                if (!GetCaster()->IsSummon())
                    return;

                Unit::AuraMap const& auras = GetCaster()->ToTempSummon()->GetSummoner()->GetOwnedAuras();

                for (Unit::AuraMap::const_iterator itr = auras.begin(); itr != auras.end(); ++itr)
                {
                    Aura* aura = itr->second;

                    if (aura->GetSpellInfo()->IsPositive() && !(aura->GetSpellInfo()->AttributesEx & SPELL_ATTR1_DONT_DISPLAY_IN_AURA_BAR))
                        if (Aura* _aura = GetCaster()->AddAura(aura->GetSpellInfo()->Id, GetCaster()))
                        {
                            _aura->SetMaxDuration(-1);
                            _aura->SetDuration(-1);
                        }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_murozon_track_master_helpful_auras_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_murozon_track_master_helpful_auras_SpellScript();
        }
};

class spell_murozon_temporal_snapshot : public SpellScriptLoader
{
    public:
        spell_murozon_temporal_snapshot() : SpellScriptLoader("spell_murozon_temporal_snapshot") { }

        class spell_murozon_temporal_snapshot_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_murozon_temporal_snapshot_SpellScript)

            void Function(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->CastSpell(GetHitUnit(), GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_murozon_temporal_snapshot_SpellScript::Function, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_murozon_temporal_snapshot_SpellScript();
        }
};

void AddSC_boss_murozond()
{
    new boss_murozond();
    new npc_murozon_temporal_snapshot_mirror_image();
    new npc_murozond_infinite_suppressor();
    new npc_murozond_infinite_warden();

    new go_murozon_hourglass_of_time();

    new spell_murozon_clone_master_health();
    new spell_murozon_track_master_helpful_auras();
    new spell_murozon_temporal_snapshot();
}

#include "dragon_soul.h"
#include "CreatureTextMgr.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum
{
    ACTION_DESTROY_ALL_LIFE     = -1,
};

const Position FightPos = {-1707.89f, -2384.9f, 353.84f, 3.281219f};

const Position BunnySP[17] =
{
    {-1743.262f, -2405.554f, 340.932f, 3.551f},
    {-1754.736f, -2410.330f, 340.906f, 4.891f},
    {-1760.977f, -2415.809f, 344.858f, 0.766f},
    {-1764.875f, -2402.512f, 341.683f, 2.730f},
    {-1748.761f, -2383.710f, 340.920f, 6.133f},
    {-1766.687f, -2368.888f, 341.853f, 0.967f},
    {-1758.695f, -2378.934f, 340.895f, 2.438f},
    {-1737.009f, -2377.736f, 340.936f, 2.377f},
    {-1737.281f, -2396.752f, 340.935f, 2.720f},
    {-1742.965f, -2395.993f, 340.919f, 5.438f},
    {-1755.898f, -2369.915f, 340.912f, 4.973f},
    {-1755.486f, -2389.485f, 341.003f, 0.567f},
    {-1771.402f, -2378.182f, 341.683f, 2.253f},
    {-1763.993f, -2389.414f, 341.438f, 0.979f},
    {-1746.973f, -2370.924f, 340.936f, 0.783f},
    {-1755.963f, -2398.106f, 340.892f, 0.435f},
    {-1735.097f, -2385.712f, 340.935f, 2.864f},
};

class boss_ultraxion : public CreatureScript
{
    public:
        boss_ultraxion() : CreatureScript("boss_ultraxion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature);
        }

        class ExploiterCheck
        {
            public:
                bool operator()(Player* target) const
                {
                    return (target->GetExactDist(&FightPos) > 100.f);
                }
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_ULTRAXION)
                , exploitersChecker(creature)
            { }

            enum
            {
                EVENT_INTRO_INSTALL_PASSENGERS          = 1,
                EVENT_INTRO_TWILIGHT_SHIFT              = 2,
                EVENT_INTRO_UICL_1                      = 3,
                EVENT_INTRO_UICL_2                      = 4,
                EVENT_INTRO_UICL_3                      = 5,
                EVENT_INTRO_UICL_4                      = 6,
                EVENT_INTRO_UICL_DONE                   = 7,
                EVENT_INTRO_HEROIC_WILL                 = 8,
                EVENT_INTRO_FLY                         = 9,

                EVENT_UNSTABLE_MONSTROSITY_1            = 11,
                EVENT_UNSTABLE_MONSTROSITY_2            = 12,
                EVENT_UNSTABLE_MONSTROSITY_3            = 13,
                EVENT_UNSTABLE_MONSTROSITY_4            = 14,
                EVENT_UNSTABLE_MONSTROSITY_5            = 15,
                EVENT_UNSTABLE_MONSTROSITY_6            = 16,
                EVENT_TWILIGHT_ERUPTION                 = 17,
                EVENT_TWILIGHT_SHIFT                    = 18,
                EVENT_HOUR_OF_TWILIGHT                  = 19,
                EVENT_TWILIGHT_BURST                    = 20,
                EVENT_THRALL_BUFF                       = 21,
                EVENT_ALEXSTRASZA_BUFF                  = 22,
                EVENT_YSERA_BUFF                        = 23,
                EVENT_KALECGOS_BUFF                     = 24,
                EVENT_NOZDORMU_BUFF                     = 25,
                EVENT_END_OF_LIFE                       = 26,
                EVENT_ENTER_EVADE                       = 27,

                TALK_INTRO_1                            = 1,
                TALK_INTRO_2                            = 2,
                TALK_INTRO_3                            = 3,
                TALK_AGGRO                              = 4,
                TALK_TWILIGHT_ERUPTION_1                = 5,
                TALK_TWILIGHT_ERUPTION_2                = 6,
                TALK_KILL_PLAYER                        = 7,
                TALK_HOUR_OF_TWILIGHT_1                 = 8,
                TALK_HOUR_OF_TWILIGHT_2                 = 9,
                TALK_MORE_UNSTABLE_1                    = 10,
                TALK_MORE_UNSTABLE_2                    = 11,
                TALK_DEATH                              = 12,
                YSERA_TALK_ESSENCE_OF_DREAMS_1          = 3,
                YSERA_TALK_ESSENCE_OF_DREAMS_2          = 4,
                ALEXSTRASZA_TALK_GIFT_OF_LIFE_1         = 3,
                ALEXSTRASZA_TALK_GIFT_OF_LIFE_2         = 4,
                THRALL_TALK_LAST_DEFENDERS_OF_AZEROTH_1 = 4,
                THRALL_TALK_LAST_DEFENDERS_OF_AZEROTH_2 = 5,
                KALECGOS_TALK_SOURCE_OF_MAGIC_1         = 2,
                KALECGOS_TALK_SOURCE_OF_MAGIC_2         = 3,
                NOZDORMU_TALK_TIMELOOP_1                = 2,
                NOZDORMU_TALK_TIMELOOP_2                = 3,
            };

            ExploitersChecker<ExploiterCheck> exploitersChecker;
            typedef GuidList GameobjectList;
            EventMap introEvents;
            EventMap events;
            GameobjectList gameobjects;
            bool achievement;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetCombatMovement(false);
                me->SetPhaseMask(17, true);
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                introEvents.Reset();
                me->SetReactState(REACT_DEFENSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                achievement = true;
            }

            void IsSummonedBy(Unit* summoner)
            {
                sCreatureTextMgr->SendChat(me, TALK_INTRO_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                me->CastSpell(me, 109414, false);
                introEvents.ScheduleEvent(EVENT_INTRO_INSTALL_PASSENGERS, 250);
                introEvents.ScheduleEvent(EVENT_INTRO_TWILIGHT_SHIFT, 8000);

                for (int i = 0; i < 17 ; ++i)
                    me->SummonCreature(45979, BunnySP[i]);
            }

            void EnterEvadeMode()
            {
                Reset();
                DespawnEvent();
                me->DespawnOrUnsummon();

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetData(TYPE_ULTRAXION, FAIL);
            }

            void DespawnEvent()
            {
                RemoveEncounterAurasFromPlayers();

                for (GameobjectList::const_iterator itr = gameobjects.begin(); itr != gameobjects.end(); ++itr)
                    if (GameObject* go = ObjectAccessor::GetGameObject(*me, *itr))
                        go->Delete();

                gameobjects.clear();
                exploitersChecker.Reset();
            }

            void RemoveEncounterAurasFromPlayers()
            {
                uint32 FadingLA = sSpellMgr->GetSpellIdForDifficulty(109075, me);
                uint32 FadingLB = sSpellMgr->GetSpellIdForDifficulty(105925, me);

                uint32 const aurasToRemove[]=
                {
                    105554,
                    106368,
                    106498,
                    106080,
                    106226,
                    106227,
                    106224,
                    106182,
                    105896,
                    105900,
                    105903,
                    105984,
                    109188,
                    FadingLA,
                    FadingLB,
                };

                instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
            }

            void JustSummonedGO(GameObject* go)
            {
                gameobjects.push_back(go->GetGUID());
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DESTROY_ALL_LIFE)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->SetData(TYPE_ULTRAXION, SPECIAL);

                    me->CastStop();
                    events.Reset();
                    events.RescheduleEvent(EVENT_TWILIGHT_ERUPTION, 1000);
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (achievement && type == TYPE_ACHIEVEMENT_DATA && data == FAIL)
                    achievement = false;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    me->SendMovementSetSplineAnim(Movement::FlyToGround);
                    me->SendSetPlayHoverAnim(true);
                    me->SetDisableGravity(true);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(TALK_AGGRO);
                events.ScheduleEvent(EVENT_TWILIGHT_SHIFT, 250);
                events.ScheduleEvent(EVENT_TWILIGHT_BURST, 1000);
                events.ScheduleEvent(EVENT_UNSTABLE_MONSTROSITY_1, 1000);
                events.ScheduleEvent(EVENT_THRALL_BUFF, urand(10000, 15000));
                events.ScheduleEvent(EVENT_HOUR_OF_TWILIGHT, 45000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(TALK_KILL_PLAYER);
            }

            void JustDied(Unit* killer)
            {
                _JustDied();
                Talk(TALK_DEATH);
                DespawnEvent();

                Movement::MoveSplineInit init(me);
                init.MoveTo(-1672.699f, -2383.561f, 52.231f, false);
                init.SetFall();
                init.Launch();

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetData(TYPE_ULTRAXION, DONE);

                instance->SetData(TYPE_ULTRAXION, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                {
                    introEvents.Update(diff);

                    if (uint32 eventId = introEvents.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                            case EVENT_INTRO_INSTALL_PASSENGERS:
                                {
                                    float x, y, z, o;
                                    me->GetPosition(x, y, z, o);

                                    for (int i = 0; i < 7; ++i)
                                    {
                                        if (Creature* ultraxion = me->SummonCreature(56259, x, y, z, o))
                                        {
                                            ultraxion->setActive(true);
                                            ultraxion->EnterVehicle(me);
                                        }
                                    }

                                    introEvents.ScheduleEvent(EVENT_INTRO_UICL_1, 6000);
                                }
                                break;
                            case EVENT_INTRO_TWILIGHT_SHIFT:
                                me->CastSpell((Unit*)NULL, 106369, false);
                                sCreatureTextMgr->SendChat(me, TALK_INTRO_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                introEvents.ScheduleEvent(EVENT_INTRO_HEROIC_WILL, 5000);
                                introEvents.ScheduleEvent(EVENT_INTRO_FLY, 5000);
                                introEvents.ScheduleEvent(EVENT_TWILIGHT_SHIFT, 3500);
                                break;
                            case EVENT_INTRO_HEROIC_WILL:
                                me->CastSpell((Unit*)NULL, 105554, false);
                                break;
                            case EVENT_INTRO_FLY:
                                {
                                    Movement::MoveSplineInit init(me);
                                    init.MoveTo(FightPos.GetPositionX(), FightPos.GetPositionY(), FightPos.GetPositionZ(), false);
                                    init.SetAnimation(Movement::ToFly);
                                    init.SetWalk(false);
                                    init.SetFly();
                                    init.SetVelocity(17.5f);
                                    init.Launch();

                                    me->CastSpell(me, 74426, false);
                                    sCreatureTextMgr->SendChat(me, TALK_INTRO_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    introEvents.ScheduleEvent(EVENT_INTRO_UICL_DONE, me->GetSplineDuration());
                                }
                                break;
                            case EVENT_INTRO_UICL_1:
                                me->CastSpell(me, 109397, false);
                                introEvents.ScheduleEvent(EVENT_INTRO_UICL_2, 6000);
                                break;
                            case EVENT_INTRO_UICL_2:
                                me->RemoveAura(109397);
                                me->CastSpell(me, 109402, false);
                                introEvents.ScheduleEvent(EVENT_INTRO_UICL_3, 4000);
                                break;
                            case EVENT_INTRO_UICL_3:
                                me->RemoveAura(109402);
                                me->CastSpell(me, 109403, false);
                                introEvents.ScheduleEvent(EVENT_INTRO_UICL_4, 4000);
                                break;
                            case EVENT_INTRO_UICL_4:
                                me->RemoveAura(109403);
                                me->CastSpell(me, 109412, false);
                                break;
                            case EVENT_INTRO_UICL_DONE:
                                {
                                    if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                        me->SetFacingToObject(soul);

                                    me->RemoveAura(74426);
                                    me->RemoveAura(109412);
                                    me->CastSpell(me, 109395, false);
                                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    summons.DespawnEntry(45979);
                                }
                                break;
                            case EVENT_TWILIGHT_SHIFT:
                                me->CastSpell((Unit*)NULL, 106369, true);
                                introEvents.ScheduleEvent(EVENT_TWILIGHT_SHIFT, 3500);
                                break;
                        }
                    }

                    return;
                }

                exploitersChecker.Update(diff);

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_UNSTABLE_MONSTROSITY_1:
                            me->CastSpell(me, 106372, false);
                            events.ScheduleEvent(EVENT_UNSTABLE_MONSTROSITY_2, 60000);
                            break;
                        case EVENT_UNSTABLE_MONSTROSITY_2:
                            Talk(TALK_MORE_UNSTABLE_1);
                            Talk(TALK_MORE_UNSTABLE_2);
                            me->RemoveAura(106372);
                            me->CastSpell(me, 106376, false);
                            events.ScheduleEvent(EVENT_UNSTABLE_MONSTROSITY_3, 60000);
                            break;
                        case EVENT_UNSTABLE_MONSTROSITY_3:
                            Talk(TALK_MORE_UNSTABLE_1);
                            Talk(TALK_MORE_UNSTABLE_2);
                            me->RemoveAura(106376);
                            me->CastSpell(me, 106377, false);
                            events.ScheduleEvent(EVENT_UNSTABLE_MONSTROSITY_4, 60000);
                            break;
                        case EVENT_UNSTABLE_MONSTROSITY_4:
                            Talk(TALK_MORE_UNSTABLE_1);
                            Talk(TALK_MORE_UNSTABLE_2);
                            me->RemoveAura(106377);
                            me->CastSpell(me, 106378, false);
                            events.ScheduleEvent(EVENT_UNSTABLE_MONSTROSITY_5, 60000);
                            break;
                        case EVENT_UNSTABLE_MONSTROSITY_5:
                            Talk(TALK_MORE_UNSTABLE_1);
                            Talk(TALK_MORE_UNSTABLE_2);
                            me->RemoveAura(106378);
                            me->CastSpell(me, 106379, false);
                            events.ScheduleEvent(EVENT_UNSTABLE_MONSTROSITY_6, 60000);
                            break;
                        case EVENT_UNSTABLE_MONSTROSITY_6:
                            Talk(TALK_MORE_UNSTABLE_1);
                            Talk(TALK_MORE_UNSTABLE_2);
                            me->RemoveAura(106379);
                            me->CastSpell(me, 106380, false);
                            events.ScheduleEvent(EVENT_END_OF_LIFE, 59000);
                            events.ScheduleEvent(EVENT_TWILIGHT_ERUPTION, 60000);
                            break;
                        case EVENT_END_OF_LIFE:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->SetData(TYPE_ULTRAXION, SPECIAL);
                            }
                            break;
                        case EVENT_TWILIGHT_ERUPTION:
                            Talk(TALK_TWILIGHT_ERUPTION_1);
                            Talk(TALK_TWILIGHT_ERUPTION_2);
                            events.Reset();
                            events.ScheduleEvent(EVENT_ENTER_EVADE, 10000);
                            me->RemoveAura(106379);
                            me->CastSpell(me, 106388, false);
                            break;
                        case EVENT_ENTER_EVADE:
                            EnterEvadeMode();
                            break;
                        case EVENT_TWILIGHT_SHIFT:
                            me->CastSpell((Unit*)NULL, 106369, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_SHIFT, 3500);
                            break;
                        case EVENT_HOUR_OF_TWILIGHT:
                            Talk(TALK_HOUR_OF_TWILIGHT_1);
                            Talk(TALK_HOUR_OF_TWILIGHT_2);
                            me->CastSpell((Unit*)NULL, 109419, false);
                            me->CastSpell(me, RAID_MODE<uint32>(106371, 109415, 109416, 109417), false);
                            events.ScheduleEvent(EVENT_HOUR_OF_TWILIGHT, 45000);
                            break;
                        case EVENT_TWILIGHT_BURST:
                            {
                                Unit* victim = me->GetVictim();

                                if (!victim)
                                {
                                    me->CastSpell((Unit*)NULL, 106415, false);
                                    events.ScheduleEvent(EVENT_TWILIGHT_BURST, 1000);
                                    return;
                                }

                                if (me->GetExactDist2dSq(victim) > 2025.f || victim->HasAura(106108))
                                {
                                    ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                    for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                                    {
                                        if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        {
                                            if (me->GetExactDist2dSq(target) < 625.f && !target->HasAura(106108))
                                            {
                                                me->getThreatManager().addThreat(target, me->getThreatManager().getThreat(victim));
                                                me->getThreatManager().modifyThreatPercent(victim, -100);
                                                AttackStart(target);
                                                events.ScheduleEvent(EVENT_TWILIGHT_BURST, 1000);
                                                return;
                                            }
                                        }
                                    }

                                    me->CastSpell((Unit*)NULL, 106415, false);
                                }

                                DoMeleeAttackIfReady();
                                events.ScheduleEvent(EVENT_TWILIGHT_BURST, 1000);
                            }
                            break;
                        case EVENT_THRALL_BUFF:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                {
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_LAST_DEFENDERS_OF_AZEROTH_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_LAST_DEFENDERS_OF_AZEROTH_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    thrall->CastSpell(thrall, 106218, true, NULL, NULL, me->GetGUID());
                                }

                                events.ScheduleEvent(EVENT_ALEXSTRASZA_BUFF, urand(60000, 90000));
                            }
                            break;
                        case EVENT_ALEXSTRASZA_BUFF:
                            {
                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                {
                                    sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_GIFT_OF_LIFE_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_GIFT_OF_LIFE_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    alexstrasza->CastSpell((Unit*)NULL, 106042, true, NULL, NULL, me->GetGUID());
                                }

                                events.ScheduleEvent(EVENT_YSERA_BUFF, urand(60000, 90000));
                            }
                            break;
                        case EVENT_YSERA_BUFF:
                            {
                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                {
                                    sCreatureTextMgr->SendChat(ysera, YSERA_TALK_ESSENCE_OF_DREAMS_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    sCreatureTextMgr->SendChat(ysera, YSERA_TALK_ESSENCE_OF_DREAMS_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    ysera->CastSpell((Unit*)NULL, 106049, true, NULL, NULL, me->GetGUID());
                                }

                                events.ScheduleEvent(EVENT_KALECGOS_BUFF, urand(60000, 90000));
                            }
                            break;
                        case EVENT_KALECGOS_BUFF:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    sCreatureTextMgr->SendChat(kalecgos, KALECGOS_TALK_SOURCE_OF_MAGIC_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    sCreatureTextMgr->SendChat(kalecgos, KALECGOS_TALK_SOURCE_OF_MAGIC_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    kalecgos->CastSpell((Unit*)NULL, 106050, true, NULL, NULL, me->GetGUID());
                                }

                                events.ScheduleEvent(EVENT_NOZDORMU_BUFF, urand(60000, 90000));
                            }
                            break;
                        case EVENT_NOZDORMU_BUFF:
                            {
                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                {
                                    sCreatureTextMgr->SendChat(nozdormu, NOZDORMU_TALK_TIMELOOP_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    sCreatureTextMgr->SendChat(nozdormu, NOZDORMU_TALK_TIMELOOP_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    nozdormu->CastSpell((Unit*)NULL, 105984, true);
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class go_ultraxion_gift_of_life : public GameObjectScript
{
    public:
        go_ultraxion_gift_of_life() : GameObjectScript("go_ultraxion_gift_of_life") { }

        bool IsAllowedToInteraction(const Player* player, const GameObject* go)
        {
            return player->IsHealSpec() && !player->HasAura(105896);
        }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            InstanceScript* instance = go->GetInstanceScript();

            if (instance && instance->GetBossState(TYPE_ULTRAXION) == IN_PROGRESS)
            {
                if (!go->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE))
                {
                    player->RemoveAura(105900);
                    player->RemoveAura(105903);
                    return false;
                }
            }

            return true;
        }
};

class go_ultraxion_essence_of_dreams : public GameObjectScript
{
    public:
        go_ultraxion_essence_of_dreams() : GameObjectScript("go_ultraxion_essence_of_dreams") { }

        bool IsAllowedToInteraction(const Player* player, const GameObject* go)
        {
            return player->IsHealSpec() && !player->HasAura(105900);
        }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            InstanceScript* instance = go->GetInstanceScript();

            if (instance && instance->GetBossState(TYPE_ULTRAXION) == IN_PROGRESS)
            {
                if (!go->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE))
                {
                    player->RemoveAura(105896);
                    player->RemoveAura(105903);
                    return false;
                }
            }

            return true;
        }
};

class go_ultraxion_source_of_magic : public GameObjectScript
{
    public:
        go_ultraxion_source_of_magic() : GameObjectScript("go_ultraxion_source_of_magic") { }

        bool IsAllowedToInteraction(const Player* player, const GameObject* go)
        {
            return player->IsHealSpec() && !player->HasAura(105903);
        }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            InstanceScript* instance = go->GetInstanceScript();

            if (instance && instance->GetBossState(TYPE_ULTRAXION) == IN_PROGRESS)
            {
                if (!go->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE))
                {
                    player->RemoveAura(105896);
                    player->RemoveAura(105900);
                    return false;
                }
            }

            return true;
        }
};

class spell_ultraxion_uicl : public SpellScriptLoader
{
    public:
        spell_ultraxion_uicl(const char* scriptName, uint32 entry)
            : SpellScriptLoader(scriptName)
            , _spellEntry(entry)
        { }

        uint32 _spellEntry;

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 entry)
                : _spellEntry(entry)
            { }

        private:
            const uint32 _spellEntry;

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                target->CastSpell((Unit*)NULL, _spellEntry, true, NULL, NULL, caster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl(_spellEntry);
        }
};

class spell_ultraxion_uicl_visual_filter : public SpellScriptLoader
{
    class UICLFilter
    {
        public:
            UICLFilter(ObjectGuid casterGUID) : _casterGUID(casterGUID) { }

            bool operator()(WorldObject* target)
            {
                if (Creature* creature = target->ToCreature())
                    if (creature->IsSummon())
                        return creature->ToTempSummon()->GetSummonerGUID() != _casterGUID;

                return true;
            }

        private:
            ObjectGuid _casterGUID;
    };

    public:
        spell_ultraxion_uicl_visual_filter() : SpellScriptLoader("spell_ultraxion_uicl_visual_filter") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetOriginalCaster())
                    targets.remove_if(UICLFilter(caster->GetGUID()));

                if (targets.size() > 1)
                {
                    std::vector<WorldObject*> tempTargets(targets.begin(), targets.end());
                    std::random_shuffle(tempTargets.begin(), tempTargets.end());
                    targets.clear();
                    targets.push_back(tempTargets.front());
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_heroic_will : public SpellScriptLoader
{
    public:
        spell_ultraxion_heroic_will() : SpellScriptLoader("spell_ultraxion_heroic_will") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    return;

                if (Unit* target = GetTarget())
                {
                    target->RemoveAura(106175);
                    target->CastSpell((Unit*)NULL, 105928, false);
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_PACIFY_SILENCE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ultraxion_normal_realm_cosmetic_cancel : public SpellScriptLoader
{
    public:
        spell_ultraxion_normal_realm_cosmetic_cancel() : SpellScriptLoader("spell_ultraxion_normal_realm_cosmetic_cancel") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (target && caster)
                    target->RemoveAura(105929, caster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_twilight_instability_trigger : public SpellScriptLoader
{
    public:
        spell_ultraxion_twilight_instability_trigger() : SpellScriptLoader("spell_ultraxion_twilight_instability_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, 106374, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_twilight_instability_selector : public SpellScriptLoader
{
    public:
        spell_ultraxion_twilight_instability_selector() : SpellScriptLoader("spell_ultraxion_twilight_instability_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                caster->CastSpell(target, 106375, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_twilight_instability_damage : public SpellScriptLoader
{
    public:
        spell_ultraxion_twilight_instability_damage() : SpellScriptLoader("spell_ultraxion_twilight_instability_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
        public:
            spell_script_impl()
                : totalTargets(0) { }

        private:
            PrepareSpellScript(spell_script_impl)

            uint8 totalTargets;

            void FilterTargets(WorldObjectList& targets)
            {
                totalTargets = targets.size();
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (totalTargets > 0)
                    SetHitDamage(int32(GetHitDamage() / totalTargets));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_hour_of_twilight_main : public SpellScriptLoader
{
    public:
        spell_ultraxion_hour_of_twilight_main() : SpellScriptLoader("spell_ultraxion_hour_of_twilight_main") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster->GetVictim(), GetSpellInfo()->Effects[EFFECT_2].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ultraxion_hour_of_twilight_damage : public SpellScriptLoader
{
    class HoTFilter
    {
        public:
            HoTFilter(uint32 auraEntry, bool hasAura)
                : _auraEntry(auraEntry)
                , _hasAura(hasAura)
            { }

            bool operator()(WorldObject* target)
            {
                if (Unit* unit = target->ToUnit())
                    return _hasAura == unit->HasAura(_auraEntry);

                return true;
            }

        private:
            uint32 _auraEntry;
            bool _hasAura;
    };

    public:
        spell_ultraxion_hour_of_twilight_damage() : SpellScriptLoader("spell_ultraxion_hour_of_twilight_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsDamage(WorldObjectList& targets)
            {
                targets.remove_if(HoTFilter(106368, false));
                sharedTargets = targets;

                if (Unit* caster = GetCaster())
                {
                    uint8 minTargetCount = 1;

                    switch (caster->GetMap()->GetDifficulty())
                    {
                        case RAID_DIFFICULTY_10MAN_HEROIC:
                            minTargetCount = 2;
                            break;
                        case RAID_DIFFICULTY_25MAN_NORMAL:
                            minTargetCount = 3;
                            break;
                        case RAID_DIFFICULTY_25MAN_HEROIC:
                            minTargetCount = 5;
                            break;
                    }

                    if (targets.size() < minTargetCount && caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_DESTROY_ALL_LIFE);
                }
            }

            void FilterTargetsInstaKill(WorldObjectList& targets)
            {
                targets = sharedTargets;
                targets.remove_if(HoTFilter(106498, false));
            }

            void FilterTargetsAchievement(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
                targets.remove_if(HoTFilter(106498, true));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsDamage, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInstaKill, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsAchievement, EFFECT_2, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class FadingLightAuraScript : public AuraScript
{
    PrepareAuraScript(FadingLightAuraScript);

    void CalcMaxDuration(int32 &maxDuration)
    {
        uint8 tickToBoom = urand(5, 10);
        maxDuration = tickToBoom * IN_MILLISECONDS;
    }

    void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* target = GetTarget())
            target->CastSpell(target, 109200, true);
    }

    void HandleEffectRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
        {
            if (Unit* target = GetTarget())
            {
                if (target->HasAura(106108))
                    target->CastSpell(target, 105927, true);
                else
                    target->CastSpell(target, 105926, true);
            }
        }
    }

    void Register()
    {
        OnCalcMaxDuration += AuraCalcMaxDurationFn(FadingLightAuraScript::CalcMaxDuration);
        OnEffectApply += AuraEffectApplyFn(FadingLightAuraScript::HandleEffectApply, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        OnEffectRemove += AuraEffectRemoveFn(FadingLightAuraScript::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ultraxion_fading_light_selector : public SpellScriptLoader
{
    class FLFilter
    {
        public:
            FLFilter(Unit* boss) : _boss(boss) { }

            bool operator()(WorldObject* target)
            {
                if (_boss->GetVictim() == target)
                    return true;

                if (Player* player = target->ToPlayer())
                    return player->IsHealSpec() || player->IsTankSpec();

                return true;
            }

        private:
            Unit* _boss;
    };

    public:
        spell_ultraxion_fading_light_selector() : SpellScriptLoader("spell_ultraxion_fading_light_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    targets.remove_if(FLFilter(caster));

                    uint8 targetsCount = 1;

                    switch (caster->GetMap()->GetDifficulty())
                    {
                        case RAID_DIFFICULTY_10MAN_HEROIC:
                            targetsCount = 3;
                            break;
                        case RAID_DIFFICULTY_25MAN_NORMAL:
                            targetsCount = 3;
                            break;
                        case RAID_DIFFICULTY_25MAN_HEROIC:
                            targetsCount = 6;
                            break;
                    }

                    Trinity::Containers::RandomResizeList(targets, targetsCount);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }

        AuraScript* GetAuraScript() const
        {
            return new FadingLightAuraScript();
        }
};

class spell_ultraxion_fading_light_main : public SpellScriptLoader
{
    public:
        spell_ultraxion_fading_light_main() : SpellScriptLoader("spell_ultraxion_fading_light_main") { }

    private:
        AuraScript* GetAuraScript() const
        {
            return new FadingLightAuraScript();
        }
};

class spell_ultraxion_last_defender_of_azeroth : public SpellScriptLoader
{
    public:
        spell_ultraxion_last_defender_of_azeroth(const char* scriptName, TalentTree talentSpec)
            : SpellScriptLoader(scriptName)
            , _talentSpec(talentSpec)
        { }

    private:
        TalentTree _talentSpec;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl(TalentTree talentSpec)
                : _talentSpec(talentSpec)
            { }

        private:
            class LDAFilter
            {
                public:
                    LDAFilter(TalentTree talentSpec)
                        : _talentSpec(talentSpec)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (Player* player = target->ToPlayer())
                            if (player->GetActiveTalentTree() == _talentSpec)
                                return false;

                        return true;
                    }

                private:
                    TalentTree _talentSpec;
            };

            WorldObjectList sharedTargets;
            TalentTree _talentSpec;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(LDAFilter(_talentSpec));

                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl(_talentSpec);
        }
};

class spell_ultraxion_last_defender_of_azeroth_druid : public SpellScriptLoader
{
    public:
        spell_ultraxion_last_defender_of_azeroth_druid() : SpellScriptLoader("spell_ultraxion_last_defender_of_azeroth_druid") { }

    private:
        class LDAFilter
        {
            public:
                LDAFilter() { }

                bool operator()(WorldObject* target)
                {
                    if (Player* player = target->ToPlayer())
                        if (player->GetActiveTalentTree() == TALENT_TREE_DRUID_FERAL_COMBAT)
                            return !player->HasAura(5487);

                    return true;
                }
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(LDAFilter());

                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_last_defender_of_azeroth_common : public SpellScriptLoader
{
    public:
        spell_ultraxion_last_defender_of_azeroth_common() : SpellScriptLoader("spell_ultraxion_last_defender_of_azeroth_common") { }

    private:
        class LDAFilter
        {
            public:
                LDAFilter() { }

                bool operator()(WorldObject* target)
                {
                    if (Player* player = target->ToPlayer())
                        return !player->IsTankSpec();

                    return true;
                }
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(LDAFilter());

                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_last_defender_of_azeroth_reset_tank_cd : public SpellScriptLoader
{
    public:
        spell_ultraxion_last_defender_of_azeroth_reset_tank_cd() : SpellScriptLoader("spell_ultraxion_last_defender_of_azeroth_reset_tank_cd") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* player = GetHitPlayer())
                {
                    uint32 familyName = 0;
                    uint32 familyFlags[] = { 0, 0, 0 };

                    switch (player->getClass())
                    {
                        case CLASS_PALADIN:
                            familyName = SPELLFAMILY_PALADIN;
                            familyFlags[0] = 41360;
                            familyFlags[1] = 64;
                            familyFlags[2] = 2160214784;
                            break;
                        case CLASS_WARRIOR:
                            familyName = SPELLFAMILY_WARRIOR;
                            familyFlags[0] = 2415931392;
                            familyFlags[1] = 720898;
                            familyFlags[2] = 2147483696;
                            break;
                        case CLASS_DEATH_KNIGHT:
                            familyName = SPELLFAMILY_DEATHKNIGHT;
                            familyFlags[0] = 1209663488;
                            familyFlags[1] = 88;
                            familyFlags[2] = 2147484672;
                            break;
                        case CLASS_DRUID:
                            familyName = SPELLFAMILY_DRUID;
                            familyFlags[0] = 524672;
                            familyFlags[1] = 1076101120;
                            familyFlags[2] = 8388736;
                            break;
                        default:
                            return;
                    }

                    SpellCooldowns const &cm = player->GetSpellCooldownMap();

                    SpellCooldowns::const_iterator i = cm.begin();
                    SpellCooldowns::const_iterator next = i;

                    for (; i != cm.end(); i = next)
                    {
                        ++next;

                        SpellInfo const * const spellInfo = sSpellMgr->GetSpellInfo(i->first);
                        if (!spellInfo)
                            continue;

                        if (spellInfo->SpellFamilyName != familyName || !spellInfo->SpellFamilyFlags.HasFlag(familyFlags[0], familyFlags[1], familyFlags[2]))
                            continue;

                        player->RemoveSpellCooldown(spellInfo->Id, true);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_last_defender_of_azeroth_trigger : public SpellScriptLoader
{
    public:
        spell_ultraxion_last_defender_of_azeroth_trigger() : SpellScriptLoader("spell_ultraxion_last_defender_of_azeroth_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    caster->CastSpell((Unit*)NULL, 106182, true);
                    caster->CastSpell((Unit*)NULL, 106080, true);
                    caster->CastSpell((Unit*)NULL, 106224, true);
                    caster->CastSpell((Unit*)NULL, 106226, true);
                    caster->CastSpell((Unit*)NULL, 106227, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ultraxion_essence_of_dreams : public SpellScriptLoader
{
    public:
        spell_ultraxion_essence_of_dreams() : SpellScriptLoader("spell_ultraxion_essence_of_dreams") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
                Unit* target = eventInfo.GetActionTarget();
                Unit* caster = eventInfo.GetActor();

                if (target && caster && spellInfo)
                {
                    for (uint8 index = EFFECT_0; index <= EFFECT_2; ++index)
                        if (spellInfo->Effects[index].IsTargetingArea() && caster != target)
                            return false;

                    return true;
                }

                return false;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* caster = eventInfo.GetActor();
                HealInfo* healInfo = eventInfo.GetHealInfo();

                if (caster && healInfo)
                {
                    int32 amount = healInfo->GetHeal();
                    caster->CastCustomSpell((Unit*)NULL, 105996, &amount, NULL, NULL, true);
                }
            }

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                // Update GameObjects interact conditions (aspect gifts)
                if (Unit* target = GetTarget())
                    if (Player* player = target->ToPlayer())
                        player->UpdateForQuestWorldObjects();
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_TRANSFORM);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ultraxion_timeloop : public SpellScriptLoader
{
    public:
        spell_ultraxion_timeloop() : SpellScriptLoader("spell_ultraxion_timeloop") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void Absorb(AuraEffect *, DamageInfo &dmgInfo, uint32& absorbAmount)
            {
                if (dmgInfo.GetSpellInfo() && dmgInfo.GetSpellInfo()->Id == 106388)
                {
                    PreventDefaultAction();
                    return;
                }

                if (Unit* target = GetTarget())
                {
                    uint32 damage = dmgInfo.GetDamage();
                    uint32 health = target->GetHealth();

                    if (damage >= health)
                    {
                        absorbAmount = damage;
                        int32 healAmount = int32(target->GetMaxHealth() - health);
                        target->CastCustomSpell(target, 105992, &healAmount, NULL, NULL, true);
                    }
                    else
                        PreventDefaultAction();
                }
            }

            void Register()
            {
                OnEffectAbsorb += AuraEffectAbsorbFn(aura_script_impl::Absorb, EFFECT_1);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ultraxion_aspect_gift_buff : public SpellScriptLoader
{
    public:
        spell_ultraxion_aspect_gift_buff() : SpellScriptLoader("spell_ultraxion_aspect_gift_buff") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                // Update GameObjects interact conditions (aspect gifts)
                if (Unit* target = GetTarget())
                    if (Player* player = target->ToPlayer())
                        player->UpdateForQuestWorldObjects();
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ultraxion_achievement_aura : public SpellScriptLoader
{
    public:
        spell_ultraxion_achievement_aura() : SpellScriptLoader("spell_ultraxion_achievement_aura") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->HasAura(109188))
                        target->CastSpell((Unit*)NULL, 109194, true);
            }

            void Register() override
            {
                OnEffectLaunchTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_1, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_ultraxion_minutes_to_midnight : public AchievementCriteriaScript
{
    public:
        achievement_ultraxion_minutes_to_midnight() : AchievementCriteriaScript("achievement_ultraxion_minutes_to_midnight") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_ultraxion()
{
    new boss_ultraxion();

    new go_ultraxion_gift_of_life();
    new go_ultraxion_essence_of_dreams();
    new go_ultraxion_source_of_magic();

    new achievement_ultraxion_minutes_to_midnight();

    new spell_ultraxion_uicl("spell_ultraxion_uicl_1", 105592);
    new spell_ultraxion_uicl("spell_ultraxion_uicl_2", 109405);
    new spell_ultraxion_uicl("spell_ultraxion_uicl_34", 109406);
    new spell_ultraxion_uicl_visual_filter();
    new spell_ultraxion_heroic_will();
    new spell_ultraxion_normal_realm_cosmetic_cancel();
    new spell_ultraxion_twilight_instability_trigger();
    new spell_ultraxion_twilight_instability_selector();
    new spell_ultraxion_twilight_instability_damage();
    new spell_ultraxion_hour_of_twilight_main();
    new spell_ultraxion_hour_of_twilight_damage();
    new spell_ultraxion_fading_light_selector();
    new spell_ultraxion_fading_light_main();
    new spell_ultraxion_last_defender_of_azeroth("spell_ultraxion_last_defender_of_azeroth_warrior", TALENT_TREE_WARRIOR_PROTECTION);
    new spell_ultraxion_last_defender_of_azeroth("spell_ultraxion_last_defender_of_azeroth_paladin", TALENT_TREE_PALADIN_PROTECTION);
    new spell_ultraxion_last_defender_of_azeroth("spell_ultraxion_last_defender_of_azeroth_dk", TALENT_TREE_DEATH_KNIGHT_BLOOD);
    new spell_ultraxion_last_defender_of_azeroth_druid();
    new spell_ultraxion_last_defender_of_azeroth_common();
    new spell_ultraxion_last_defender_of_azeroth_reset_tank_cd();
    new spell_ultraxion_last_defender_of_azeroth_trigger();
    new spell_ultraxion_essence_of_dreams();
    new spell_ultraxion_timeloop();
    new spell_ultraxion_aspect_gift_buff();
    new spell_ultraxion_achievement_aura();
}

#include "dragon_soul.h"
#include "CombatAI.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum
{
    // Events
    EVENT_MORCHOK_FALLING_FRAGMENTS             = 1,
    EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH      = 2,
    EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH_DONE = 3,
    EVENT_MORCHOK_RESONATING_CRYSTAL            = 4,
    EVENT_MORCHOK_STOMP                         = 5,
    EVENT_MORCHOK_CRUSH_ARMOR                   = 6,

    // Miscs
    ACTION_MORCHOK_BLACK_BLOOD_OF_THE_EARTH     = -1,
    ACTION_ACHIEVEMENT_FAIL                     = -2,

    TYPE_KOHCROM_DELAYED_EVENT                  = 1,
    TYPE_KOHCROM_GUID                           = 2,
};

const Position spikePos[11]=
{
    {-1878.925f, -2384.378f, 91.04893f, 0.f},
    {-1890.286f, -2381.125f, 117.1067f, 0.f},
    {-1875.254f, -2421.137f, 90.68354f, 0.f},
    {-1875.212f, -2364.043f, 114.5112f, 0.f},
    {-1885.205f, -2429.769f, 116.0197f, 0.f},
    {-1886.035f, -2410.070f, 52.25082f, 0.f},
    {-1863.609f, -2421.599f, 125.7535f, 0.f},
    {-1875.201f, -2366.760f, 52.22720f, 0.f},
    {-1874.297f, -2416.710f, 60.68300f, 0.f},
    {-1867.922f, -2436.486f, 92.39846f, 0.f},
    {-1887.920f, -2403.962f, 118.9348f, 0.f},
};

struct MorchokAI
{
    #define     SEGMENT_DIST                            7.f
    #define     SEGMENT_LENGHT                          2.5f

    MorchokAI(Creature* creature)
        : me(creature)
        , bloodCount(0)
        , friendAI(NULL)
        , eventHealthPct(100)
    { }

    struct CoordXY
    {
        float _x;
        float _y;

        CoordXY() : _x(0) , _y(0) { }
        CoordXY(float x, float y) : _x(x) , _y(y) { }
    };

    typedef GuidList FragmentsList;
    typedef std::list<CoordXY> BlackBloodList;
    typedef std::pair<WorldObject const *, uint8> PlayerRangePair;
    typedef std::vector<PlayerRangePair> PlayerRangeTracker;

    PlayerRangeTracker playerRangeTracker;
    MorchokAI* friendAI;
    FragmentsList fragmentsList;
    BlackBloodList blackBloodList;
    Creature* me;
    uint8 bloodCount;
    uint8 eventHealthPct;
    bool isHeroic;

	void Reset()
	{
		friendAI = NULL;
		DespawnBlackBlood();
	}

    void SetFriendAI(MorchokAI* ai)
    {
        friendAI = ai;
    }

    FragmentsList const & GetFragmentsList() const
    {
        return fragmentsList;
    }

    void DespawnBlackBlood()
    {
        for (FragmentsList::const_iterator itr = fragmentsList.begin(); itr != fragmentsList.end(); ++itr)
        {
            if (GameObject* go = ObjectAccessor::GetGameObject(*me, *itr))
            {
                go->SetGoState(GO_STATE_ACTIVE);
                go->SetLootState(GO_ACTIVATED);
            }
        }

        fragmentsList.clear();
        blackBloodList.clear();
        bloodCount = 0;
    }

    bool CanSpawnBlood(const FragmentsList & fragments, float radius, float angle)
    {
        for (FragmentsList::const_iterator itr = fragments.begin(); itr != fragments.end(); ++itr)
        {
            if (GameObject* go = ObjectAccessor::GetGameObject(*me, *itr))
            {
                float distToGo = me->GetExactDist2d(go);

                if (distToGo > radius)
                    continue;

                float _x, _y, goZ;
                me->GetPosition(_x, _y);
                goZ = go->GetPositionZ() + 1.f;

                G3D::Vector3 _casterPos(_x, _y, goZ);

                me->GetNearPoint2D(_x, _y, radius, angle, false);
                G3D::Vector3 _targetPos(_x, _y, goZ);

                G3D::Ray ray(_casterPos, (_targetPos - _casterPos).direction());
                me->GetNearPoint2D(_x, _y, distToGo, angle, false);

                if (go->m_model->intersectRay(ray, distToGo, true, go->GetPhaseMask()) ||
                    (go->GetExactDist2dSq(_x, _y) < 16.f && (distToGo + 3.f < radius)))
                    return false;
            }
        }

        return true;
    }

    void SpawnBlackBlood()
    {
        ++bloodCount;
        float radius = bloodCount * SEGMENT_DIST;
        float segAngle = SEGMENT_LENGHT / radius * M_PI;
        float angle = 0.f;

        while (angle < M_PI * 2)
        {
            bool canSpawn = CanSpawnBlood(fragmentsList, radius, angle);

            if (canSpawn && friendAI)
            {
                const FragmentsList & fragments = friendAI->GetFragmentsList();
                canSpawn = CanSpawnBlood(fragments, radius, angle);
            }

            if (canSpawn)
            {
                float x, y, z;
                me->GetNearPoint2D(x, y, radius, angle, false);
                z = me->GetMap()->GetHeight(x, y, MAX_HEIGHT);
                CoordXY blackBlood(x, y);
                blackBloodList.push_back(blackBlood);
                me->SendPlaySpellVisual((Unit*)NULL, x, y, z, 14 - bloodCount, 21700);
            }

            angle += segAngle;
        }

        if (bloodCount < 8)
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORCHOK_BLACK_BLOOD_OF_THE_EARTH), me->m_Events.CalculateTime(1000), true, 1055265);
    }

    bool IsOnBlood(float x, float y) const
    {
        for (BlackBloodList::const_iterator itr = blackBloodList.begin(); itr != blackBloodList.end(); ++itr)
        {
            float dx = x - itr->_x;
            float dy = y - itr->_y;

            if (dx*dx + dy*dy < 50.f)
                return true;
        }

        return false;
    }

    void FragmentsSummoned(ObjectGuid guid)
    {
        fragmentsList.push_back(guid);
    }

    bool CheckAchievementMode(const WorldObjectList& targets, uint8 const maxAllowedInRange)
    {
        if (targets.empty())
            return false;

        uint8 playersCount = targets.size();
        playerRangeTracker.clear();
        playerRangeTracker.reserve(playersCount);

        for (WorldObjectList::const_iterator itr = targets.begin(); itr != targets.end(); ++itr)
                playerRangeTracker.push_back(PlayerRangePair(*itr, 0));

        uint8 j = 0;

        while (j < playerRangeTracker.size() - 1)
        {
            PlayerRangePair &from = playerRangeTracker[j];

            for (size_t i = j + 1; i < playerRangeTracker.size(); ++i)
            {
                PlayerRangePair &to = playerRangeTracker[i];

                float const squareDistance = from.first->GetExactDist2dSq(to.first);

                // Not in circle - move along
                if (squareDistance > 25)
                    continue;

                // We know that these 2 players are in range for each other
                ++from.second;
                ++to.second;

                if (from.second > maxAllowedInRange || to.second > maxAllowedInRange)
                    return false;
            }

            ++j;
        }

        return true;
    }

    void DamageTaken(uint32& damage)
    {
        uint8 currHealthPct = uint8(me->GetHealthPct());

        if (currHealthPct < eventHealthPct)
        {
            float scale = 1.f;
            eventHealthPct = currHealthPct;
            scale -= (100.f - eventHealthPct) / 200.f;

            if (friendAI)
            {
                scale /= 2;
                damage /= 2;
                friendAI->eventHealthPct = eventHealthPct;
                friendAI->me->SetObjectScale(scale);
            }

            me->SetObjectScale(scale);
        }

        if (friendAI)
        {
            if (friendAI->me->GetHealth() <= damage)
                me->Kill(friendAI->me);
            else if (friendAI->me->IsAlive())
                friendAI->me->ModifyHealth(-int32(damage));
        }
    }

    void ProcessingEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_MORCHOK_FALLING_FRAGMENTS:
                me->SetReactState(REACT_PASSIVE);
                me->StopMoving();
                me->SetFacingTo(me->GetOrientation());
                me->AttackStop();
                me->CastSpell((Unit*)NULL, 103821, false);
                me->CastSpell(me, 103176, false);
                break;
            case EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH:
                bloodCount = 0;
                me->CastSpell(me, 103851, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MORCHOK_BLACK_BLOOD_OF_THE_EARTH), me->m_Events.CalculateTime(3000), true, 1055265);
                break;
            case EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH_DONE:
                DespawnBlackBlood();
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_MORCHOK_RESONATING_CRYSTAL:
                {
                    float x, y, z;
                    me->GetNearPoint2D(x, y, frand(30.f, 40.f), frand(-M_PI, M_PI), false);
                    z = me->GetMap()->GetHeight(x, y, MAX_HEIGHT);
                    me->CastSpell(x, y, z + 2.5f, 103640, false);
                }
                break;
            case EVENT_MORCHOK_STOMP:
                me->CastSpell((Unit*)NULL, 103414, false);
                break;
        }
    }
};

class boss_morchok : public CreatureScript
{
    public:
        boss_morchok() : CreatureScript("boss_morchok") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        class MorchokFacingEvent : public BasicEvent
        {
            public:
                MorchokFacingEvent(Creature* morchok, float orientation)
                    : m_morchok(morchok)
                    , m_orientation(orientation)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    m_morchok->SetFacingTo(m_orientation);
                    return true;
                }

            private:
                Creature* m_morchok;
                float m_orientation;
        };

    public:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_MORCHOK)
                , morchokAI(creature)
            { }

            MorchokAI * GetMorchokAI()
            {
                return &morchokAI;
            }

            bool IsOnBlood(float x, float y)
            {
                return morchokAI.IsOnBlood(x, y);
            }

            void SetVortexTargets(const WorldObjectList & targets)
            {
                vortexTargets = targets;
            }

            WorldObjectList const & GetVortexTargets() const
            {
                return vortexTargets;
            }
        private:
            enum
            {
                EVENT_TROWN_SPIKE           = 1,
                EVENT_CHECK_ACHIEVEMENT     = 21,

                ACTION_FINISH_SPLIT         = 1,

                YELL_INTRO                  = 1,  // 1 to 5
                YELL_EARTHEN_VORTEX         = 6,  // 6 to 9
                YELL_BLACK_BLOOD            = 10, // 10 to 13
                YELL_AGGRO                  = 14,
                YELL_SUMMON_KOHCROM         = 15,
                YELL_KILL_PLAYER            = 16,
                YELL_RESONATING_CRYSTAL     = 17,
                YELL_DEATH                  = 18,
            };

            WorldObjectList vortexTargets;
            MorchokAI morchokAI;
            EventMap intro_events;
            ObjectGuid kohcromGUID;
            uint8 crystalCount;
            uint8 bloodTextId;
            uint8 eventHealthPct;
            bool canSummonKohcrom;
            bool furious;
            bool achievement;
            bool split;

            void InitializeAI()
            {
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                if (Creature* kohcrom = ObjectAccessor::GetCreature(*me, kohcromGUID))
                {
                    if (kohcrom->IsAIEnabled())
                        kohcrom->AI()->Reset();

                    kohcrom->DespawnOrUnsummon();
                }

                _Reset();
                me->SetObjectScale(1.f);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
                me->m_Events.DeleteEventId(1055265);
                ClearAurasOnPlayers();
                kohcromGUID.Clear();
                crystalCount = 0;
                bloodTextId = 0;
                eventHealthPct = 100;
                furious = false;
                achievement = true;
                split = false;
                canSummonKohcrom = IsHeroic();
                morchokAI.Reset();
                intro_events.RescheduleEvent(EVENT_TROWN_SPIKE, 1000);
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            ObjectGuid GetGUID(int32 type) const
            {
                if (type == TYPE_KOHCROM_GUID)
                    return kohcromGUID;

                return ObjectGuid::Empty;
            }

            void ClearAurasOnPlayers()
            {
                uint32 const aurasToRemove[]=
                {
                    103534,
                    103536,
                    103541
                };

                instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MORCHOK_BLACK_BLOOD_OF_THE_EARTH:
                        morchokAI.SpawnBlackBlood();
                        break;
                    case ACTION_ACHIEVEMENT_FAIL:
                        achievement = false;
                        events.CancelEvent(EVENT_CHECK_ACHIEVEMENT);
                        break;
                    case ACTION_FINISH_SPLIT:
                        {
                            split = false;
                            me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);

                            if (Creature* kohcrom = ObjectAccessor::GetCreature(*me, kohcromGUID))
                                kohcrom->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
                        }
                        break;
                }
            }

            void JustSummonedGO(GameObject* go)
            {
                if (go->GetEntry() == 209596)
                    morchokAI.FragmentsSummoned(go->GetGUID());
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 57773)
                {
                    kohcromGUID = summoned->GetGUID();
                    summoned->SetHealth(me->GetHealth());

                    summoned->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
                    summoned->SetInCombatWithZone();

                    me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
                    AttackStop();
                    me->getThreatManager().resetAllAggro();

                    float scale = me->GetObjectScale();
                    scale /= 2;
                    me->SetObjectScale(scale);
                    summoned->SetObjectScale(scale);

                    float x, y, z;
                    me->GetNearPoint2D(x, y, 20.f, me->GetOrientation() + M_PI / 2, false);
                    z = me->GetMap()->GetHeight(x, y, me->GetPositionZ() + 25.f);
                    me->GetMotionMaster()->MoveJump(-2019.11f, -2428.02f, 70.4221f, 15.f, 10.f);
                    me->m_Events.AddEvent(new MorchokFacingEvent(me, 3.298672f), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));

                    me->GetNearPoint2D(x, y, 20.f, me->GetOrientation() - M_PI / 2, false);
                    z = me->GetMap()->GetHeight(x, y, me->GetPositionZ() + 25.f);
                    summoned->GetMotionMaster()->MoveJump(-2016.34f, -2391.29f, 70.8304f, 15.f, 10.f);
                    summoned->m_Events.AddEvent(new MorchokFacingEvent(summoned, 3.298672f), summoned->m_Events.CalculateTime(summoned->GetSplineDuration() + 500));

                    split = true;
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_SPLIT), me->m_Events.CalculateTime(10000));
                    return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            bool IsPlayerAtGroupRewardDistance(Player const* player) const
            {
                return player->GetMap() == me->GetMap();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                morchokAI.DamageTaken(damage);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_AGGRO);
                intro_events.Reset();
                events.ScheduleEvent(EVENT_MORCHOK_STOMP, urand(12000, 14000));
                me->LowerPlayerDamageReq(me->GetMaxHealth() * 0.95f);

                if (!IsHeroic())
                    events.ScheduleEvent(EVENT_MORCHOK_CRUSH_ARMOR, urand(3000, 7000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_DEATH);
                ClearAurasOnPlayers();
                morchokAI.Reset();

                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        player->KilledMonsterCredit(me->GetEntry(), me->GetGUID());
            }

            void UpdateAI(uint32 diff)
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN))
                    return;

                if (!UpdateVictim())
                {
                    intro_events.Update(diff);

                    if (intro_events.ExecuteEvent() == EVENT_TROWN_SPIKE)
                    {
                        me->CastSpell(spikePos[urand(0, 10)], 107541, false);
                        intro_events.ScheduleEvent(EVENT_TROWN_SPIKE, urand(3500, 7000));
                    }

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || split)
                    return;

                if (canSummonKohcrom && me->GetHealthPct() <= 90.f)
                {
                    Talk(YELL_SUMMON_KOHCROM);
                    canSummonKohcrom = false;
                    me->CastSpell((Unit*)NULL, 109017, false);
                }

                if (!furious && me->GetHealthPct() <= 20.f)
                {
                    furious = true;
                    me->CastSpell(me, 103846, false);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MORCHOK_FALLING_FRAGMENTS:
                            bloodTextId = urand(0, 3);
                            Talk(YELL_EARTHEN_VORTEX + bloodTextId);
                            events.CancelEvent(EVENT_MORCHOK_STOMP);
                            events.ScheduleEvent(EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH, 5000);
                            break;
                        case EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH:
                            {
                                Talk(YELL_BLACK_BLOOD + bloodTextId);

                                if (achievement)
                                    events.ScheduleEvent(EVENT_CHECK_ACHIEVEMENT, 5000);

                                events.ScheduleEvent(EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH_DONE, 15000);
                            }
                            break;
                        case EVENT_CHECK_ACHIEVEMENT:
                            {
                                achievement = morchokAI.CheckAchievementMode(vortexTargets, Is25ManRaid() ? 3 : 1);

                                if (achievement)
                                    events.ScheduleEvent(EVENT_CHECK_ACHIEVEMENT, 250);
                                else if (IsHeroic())
                                    if (Creature* kohcrom = ObjectAccessor::GetCreature(*me, kohcromGUID))
                                        if (kohcrom->IsAIEnabled())
                                            kohcrom->GetAI()->DoAction(ACTION_ACHIEVEMENT_FAIL);
                            }
                            return;
                        case EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH_DONE:
                            vortexTargets.clear();
                            events.CancelEvent(EVENT_CHECK_ACHIEVEMENT);
                            events.ScheduleEvent(EVENT_MORCHOK_STOMP, urand(7000, 14000));
                            break;
                        case EVENT_MORCHOK_RESONATING_CRYSTAL:
                            {
                                Talk(YELL_RESONATING_CRYSTAL);
                                ++crystalCount;

                                if (crystalCount == 3)
                                {
                                    crystalCount = 0;
                                    events.ScheduleEvent(EVENT_MORCHOK_FALLING_FRAGMENTS, 15000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_MORCHOK_STOMP, urand(6000, 7000));
                            }
                            break;
                        case EVENT_MORCHOK_STOMP:
                            events.ScheduleEvent(EVENT_MORCHOK_RESONATING_CRYSTAL, urand(6000, 7000));
                            break;
                        case EVENT_MORCHOK_CRUSH_ARMOR:
                            me->CastSpell(me->GetVictim(), 103687, false);
                            events.ScheduleEvent(EVENT_MORCHOK_CRUSH_ARMOR, urand(7000, 14000));
                            break;
                    }

                    morchokAI.ProcessingEvent(eventId);

                    if (IsHeroic())
                        if (Creature* kohcrom = ObjectAccessor::GetCreature(*me, kohcromGUID))
                            if (kohcrom->IsAIEnabled())
                                kohcrom->GetAI()->SetData(TYPE_KOHCROM_DELAYED_EVENT, eventId);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_kohcrom : public CreatureScript
{
    public:
        boss_kohcrom() : CreatureScript("boss_kohcrom") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

    public:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , morchokAI(creature)
                , furious(false)
            { }

            void SetVortexTargets(const WorldObjectList & targets)
            {
                vortexTargets = targets;
            }

            const MorchokAI* GetMorchokAI() const
            {
                return &morchokAI;
            }

            bool IsOnBlood(float x, float y)
            {
                return morchokAI.IsOnBlood(x, y);
            }

        private:
            enum
            {
                EVENT_CHECK_ACHIEVEMENT = 21,
            };

            WorldObjectList vortexTargets;
            SummonList summons;
            MorchokAI morchokAI;
            EventMap events;
            bool furious;
            bool achievement;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
                morchokAI.Reset();
                furious = false;
                achievement = true;
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
            }

            void IsSummonedBy(Unit* summoner)
            {
                ASSERT(summoner->GetEntry() == 55265);

                typedef boss_morchok::creature_script_impl BossMorchokAI;

                if (BossMorchokAI* morchok = dynamic_cast<BossMorchokAI*>(summoner->GetAI()))
                {
                    if (MorchokAI* morchokMorchokAI = morchok->GetMorchokAI())
                    {
                        morchokAI.SetFriendAI(morchokMorchokAI);
                        morchokMorchokAI->SetFriendAI(&morchokAI);
                    }
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_KOHCROM_DELAYED_EVENT)
                    events.ScheduleEvent(data, 6000);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MORCHOK_BLACK_BLOOD_OF_THE_EARTH:
                        morchokAI.SpawnBlackBlood();
                        break;
                    case ACTION_ACHIEVEMENT_FAIL:
                        achievement = false;
                        events.CancelEvent(EVENT_CHECK_ACHIEVEMENT);
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummonedGO(GameObject* go)
            {
                if (go->GetEntry() == 209596)
                    morchokAI.FragmentsSummoned(go->GetGUID());
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                morchokAI.DamageTaken(damage);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                summons.DespawnAll();
                morchokAI.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN))
                    return;

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!furious && me->GetHealthPct() <= 20.f)
                {
                    furious = true;
                    me->CastSpell(me, 103846, false);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH:
                            {
                                if (achievement)
                                    events.ScheduleEvent(EVENT_CHECK_ACHIEVEMENT, 5000);
                            }
                            break;
                        case EVENT_CHECK_ACHIEVEMENT:
                            {
                                achievement = morchokAI.CheckAchievementMode(vortexTargets, Is25ManRaid() ? 3 : 1);

                                if (achievement)
                                    events.ScheduleEvent(EVENT_CHECK_ACHIEVEMENT, 250);
                                else if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_ACHIEVEMENT_FAIL);
                            }
                            return;
                        case EVENT_MORCHOK_BLACK_BLOOD_OF_THE_EARTH_DONE:
                            vortexTargets.clear();
                            events.CancelEvent(EVENT_CHECK_ACHIEVEMENT);
                            break;
                    }

                    morchokAI.ProcessingEvent(eventId);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_morchok_earthen_vortex : public CreatureScript
{
    public:
        npc_morchok_earthen_vortex() : CreatureScript("npc_morchok_earthen_vortex") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                EVENT_EARTHEN_VORTEX_REMOVE_PASSENGER   = 1,
            };

            EventMap events;

            void IsSummonedBy(Unit* summoner)
            {
                me->CastSpell(me, 108246, false);
                me->SetControlled(true, UNIT_STATE_STUNNED);
                uint32 vertexSpellEntry = sSpellMgr->GetSpellIdForDifficulty(103821, me);

                if (Aura* aura = summoner->GetAura(vertexSpellEntry))
                {
                    if (Unit* caster = aura->GetCaster())
                    {
                        float speed = 15.f;
                        float dist = me->GetExactDist(caster);
                        float minSpeed = dist / 2.f;

                        if (speed < minSpeed)
                            speed = minSpeed;

                        me->GetMotionMaster()->MovePointSmooth(*caster, true, false, speed);
                    }
                }

                events.ScheduleEvent(EVENT_EARTHEN_VORTEX_REMOVE_PASSENGER, 5000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_EARTHEN_VORTEX_REMOVE_PASSENGER)
                {
                    float x, y, z, o;
                    me->GetPosition(x, y, z, o);
                    z = me->GetMap()->GetHeight(x, y, me->GetPositionZ() + 25.f);
                    me->setVehicleEjectPos(x, y, z, o);
                    DragonSoul::RemoveAllAurasFromCreature(me);
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_morchok_resonating_crystal : public CreatureScript
{
    public:
        npc_morchok_resonating_crystal() : CreatureScript("npc_morchok_resonating_crystal") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CRYSTAL_BOOM      = 1,
                EVENT_CRYSTAL_DESPAWN   = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, false);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 103494, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CRYSTAL_BOOM, 12000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CRYSTAL_BOOM:
                            {
                                if (AuraEffect* auraEff = me->GetAuraEffect(103494, EFFECT_0))
                                    auraEff->SetPeriodic(false);

                                if (InstanceScript* instance = me->GetInstanceScript())
                                {
                                    uint32 const aurasToRemove[]=
                                    {
                                        103534,
                                        103536,
                                        103541
                                    };

                                    instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
                                }

                                me->CastSpell(me, 103673, false);
                                me->CastSpell((Unit*)NULL, 110041, false);
                                events.ScheduleEvent(EVENT_CRYSTAL_DESPAWN, 2500);
                            }
                            break;
                        case EVENT_CRYSTAL_DESPAWN:
                            DragonSoul::RemoveAllAurasFromCreature(me);
                            me->DespawnOrUnsummon(1000);
                            break;
                    }
                }
            }
        };
};

class spell_morchok_falling_fragments : public SpellScriptLoader
{
    public:
        spell_morchok_falling_fragments() : SpellScriptLoader("spell_morchok_falling_fragments") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            #define GO_SEG_ANGLE_MIN    0.2f
            #define GO_SEG_ANGLE_MAX    0.6f

            struct FragmentCoord
            {
                float _x;
                float _y;
                float _z;

                FragmentCoord(float x, float y, float z) : _x(x), _y(y), _z(z) { }
            };

            typedef std::vector<FragmentCoord> FragmentList;

            FragmentList fragments;

            bool Load()
            {
                if (Unit* caster = GetCaster())
                {
                    float angle = 0.f;

                    while (angle < M_PI * 2)
                    {
                        float dist = frand(25.f, 35.f);
                        float x, y, z;
                        caster->GetNearPoint2D(x, y, dist, angle, false);
                        z = caster->GetMap()->GetHeight(x, y, MAX_HEIGHT);

                        FragmentCoord fragment(x, y, z);
                        fragments.push_back(fragment);

                        angle += frand(GO_SEG_ANGLE_MIN, GO_SEG_ANGLE_MAX);
                    }

                    std::random_shuffle(fragments.begin(), fragments.end());
                    return true;
                }

                return false;
            }

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();

                if (!caster || fragments.empty())
                    return;

                uint8 count = urand(1, 2);

                for (uint8 i = 0; i < count; ++i)
                {
                    FragmentCoord fragment = fragments.back();
                    caster->CastSpell(fragment._x, fragment._y, fragment._z, 103177, false);
                    fragments.pop_back();
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_morchok_earthen_vortex : public SpellScriptLoader
{
    public:
        spell_morchok_earthen_vortex() : SpellScriptLoader("spell_morchok_earthen_vortex") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!caster || targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    if (!caster->GetAI())
                        return;

                    typedef boss_morchok::creature_script_impl BossMorchokAI;
                    typedef boss_kohcrom::creature_script_impl BossKohcromAI;

                    if (caster->GetEntry() == 55265)
                    {
                        if (BossMorchokAI* morchokAI = dynamic_cast<BossMorchokAI*>(caster->GetAI()))
                        {
                            if (Creature* kohcrom = ObjectAccessor::GetCreature(*caster, caster->GetAI()->GetGUID(TYPE_KOHCROM_GUID)))
                            {
                                for (WorldObjectList::iterator itr = targets.begin(); itr != targets.end(); )
                                {
                                    if (Unit* target = (*itr)->ToUnit())
                                    {
                                        if (caster->getThreatManager().getThreat(target) < kohcrom->getThreatManager().getThreat(target))
                                        {
                                            itr = targets.erase(itr);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }
                            }

                            morchokAI->SetVortexTargets(targets);
                        }
                    }
                    else if (caster->GetEntry() == 57773)
                    {
                        if (Creature* kohcrom = caster->ToCreature())
                        {
                            if (kohcrom->IsAIEnabled() && kohcrom->IsSummon())
                            {
                                if (Creature* morchok = kohcrom->ToTempSummon()->GetSummonerCreature())
                                {
                                    if (BossMorchokAI* morchokAI = dynamic_cast<BossMorchokAI*>(morchok->GetAI()))
                                    {
                                        WorldObjectList const & vortexTargets = morchokAI->GetVortexTargets();

                                        for (WorldObjectList::iterator kohcromItr = targets.begin(); kohcromItr != targets.end(); )
                                        {
                                            bool found = false;

                                            for (WorldObjectList::const_iterator morchokItr  = vortexTargets.begin(); morchokItr != vortexTargets.end(); ++morchokItr)
                                            {
                                                if (*kohcromItr == *morchokItr)
                                                {
                                                    found = true;
                                                    break;
                                                }
                                            }

                                            if (found)
                                                kohcromItr = targets.erase(kohcromItr);
                                            else
                                                ++kohcromItr;
                                        }
                                    }

                                    if (BossKohcromAI* kohcromAI = dynamic_cast<BossKohcromAI*>(kohcrom->GetAI()))
                                        kohcromAI->SetVortexTargets(targets);
                                }
                            }
                        }
                    }
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void HandleForceCast(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleForceCast, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_morchok_black_blood_of_the_earth_selector : public SpellScriptLoader
{
    public:
        spell_morchok_black_blood_of_the_earth_selector() : SpellScriptLoader("spell_morchok_black_blood_of_the_earth_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)
            class BlackBloodFilter
            {
                public:
                    BlackBloodFilter(const MorchokAI* morchokAI)
                        : _morchokAI(morchokAI)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        float x, y;
                        target->GetPosition(x, y);
                        return !(_morchokAI->IsOnBlood(x, y));
                    }

                private:
                    const MorchokAI* _morchokAI;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!caster || targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    typedef boss_morchok::creature_script_impl BossMorchokAI;
                    typedef boss_kohcrom::creature_script_impl BossKohcromAI;

                    const MorchokAI* morchokAI = NULL;

                    if (caster->GetEntry() == 55265)
                    {
                        if (BossMorchokAI* morchok = dynamic_cast<BossMorchokAI*>(caster->GetAI()))
                            morchokAI = morchok->GetMorchokAI();
                    }
                    else if (caster->GetEntry() == 57773)
                        if (BossKohcromAI* kohcrom = dynamic_cast<BossKohcromAI*>(caster->GetAI()))
                            morchokAI = kohcrom->GetMorchokAI();

                    if (morchokAI)
                        targets.remove_if(BlackBloodFilter(morchokAI));
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_morchok_target_selection : public SpellScriptLoader
{
    public:
        spell_morchok_target_selection() : SpellScriptLoader("spell_morchok_target_selection") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl()
                : totalDists(0.f)
                , totalTargets(0)
            { }

        private:
            float totalDists;
            uint8 totalTargets;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 minTargetsCount = 3;

                    if (caster->GetMap()->Is25ManRaid())
                        minTargetsCount = 7;

                    if (targets.size() < minTargetsCount)
                        return;

                    targets.sort(Trinity::ObjectDistanceOrderPred(caster));
                    targets.resize(minTargetsCount);
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                float dist = caster->GetExactDist2d(target);
                uint32 spellEntry = 0;

                if (dist > 30.f)
                {
                    spellEntry = 103534;
                    target->RemoveAura(103536);
                    target->RemoveAura(103541);
                }
                else if (dist > 15.f)
                {
                    spellEntry = 103536;
                    target->RemoveAura(103534);
                    target->RemoveAura(103541);
                }
                else
                {
                    spellEntry = 103541;
                    target->RemoveAura(103534);
                    target->RemoveAura(103536);
                }

                ++totalTargets;
                totalDists += dist;
                caster->CastSpell(target, spellEntry, false);
            }

            void HandleAfterCast()
            {
                if (!totalTargets)
                    return;

                if (Unit* caster = GetCaster())
                {
                    if (AuraEffect* auraEff = caster->GetAuraEffect(103494, EFFECT_1))
                    {
                        int32 totalAmount = int32(totalDists / totalTargets * 5.f);
                        int32 amount = auraEff->GetAmount();

                        if (abs(amount - totalAmount) >= 10)
                            auraEff->ChangeAmount(totalAmount);
                    }
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_1, SPELL_EFFECT_DUMMY);
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_morchok_stomp : public SpellScriptLoader
{
    public:
        spell_morchok_stomp() : SpellScriptLoader("spell_morchok_stomp") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl()
                : totalTargets(0)
            { }

        private:
            uint8 totalTargets;
            WorldObjectList closeTargets;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    totalTargets = targets.size();
                    targets.sort(Trinity::ObjectDistanceOrderPred(caster));

                    if (totalTargets > 2)
                    {
                        WorldObjectList::const_iterator itr = targets.begin();
                        closeTargets.push_back(*itr);
                        closeTargets.push_back(*(++itr));
                        totalTargets += 2;
                    }
                    else
                    {
                        closeTargets = targets;
                        totalTargets += totalTargets;
                    }
                }
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    uint8 mult = 1;

                    for (WorldObjectList::const_iterator itr = closeTargets.begin(); itr != closeTargets.end(); ++itr)
                    {
                        if (target == *itr)
                        {
                            mult = 2;
                            break;
                        }
                    }

                    SetHitDamage(int32(GetHitDamage() / totalTargets * mult));
                }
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

class spell_morchok_resonating_crystal : public SpellScriptLoader
{
    public:
        spell_morchok_resonating_crystal() : SpellScriptLoader("spell_morchok_resonating_crystal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl()
                : damagePct(0.4f)
            { }

        private:
            float damagePct;
            WorldObjectList closeTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    uint16 totalTargets = targets.size();
                    targets.sort(Trinity::ObjectDistanceOrderPred(caster));

                    if (totalTargets > 3)
                    {
                        totalTargets = 3;
                        targets.resize(3);
                    }

                    float totalDist = 0.f;

                    for (WorldObjectList::const_iterator itr = targets.begin(); itr != targets.end(); ++itr)
                        totalDist += caster->GetExactDist2d(*itr);

                    damagePct += totalDist * 2 / (totalTargets * 100);
                    closeTargets = targets;
                }
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = closeTargets;
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                SetHitDamage(int32(GetHitDamage() * damagePct));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_morchok_dont_stand_so_close_to_me : public AchievementCriteriaScript
{
    public:
        achievement_morchok_dont_stand_so_close_to_me() : AchievementCriteriaScript("achievement_morchok_dont_stand_so_close_to_me") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_morchok()
{
    new boss_morchok();
    new boss_kohcrom();
    new npc_morchok_earthen_vortex();
    new npc_morchok_resonating_crystal();

    new spell_morchok_falling_fragments();
    new spell_morchok_earthen_vortex();
    new spell_morchok_black_blood_of_the_earth_selector();
    new spell_morchok_target_selection();
    new spell_morchok_stomp();
    new spell_morchok_resonating_crystal();

    new achievement_morchok_dont_stand_so_close_to_me();
}

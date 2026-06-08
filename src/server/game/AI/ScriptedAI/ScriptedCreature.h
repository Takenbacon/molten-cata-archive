/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#ifndef SCRIPTEDCREATURE_H_
#define SCRIPTEDCREATURE_H_

#include "Creature.h"
#include "CreatureAI.h"
#include "InstanceScript.h"
#include "EventMap.h"
#include "SpellAuras.h"
#include "SmartScript.h"

#define DEFAULT_BASIC_EVENT_ID 1000000
#define COMBAT_PULSE_EVENT_ID 1337337

#define CAST_AI(a, b)   (dynamic_cast<a*>(b))
#define ENSURE_AI(a,b)  (EnsureAI<a>(b))

template<class T, class U>
T* EnsureAI(U* ai)
{
    T* cast_ai = dynamic_cast<T*>(ai);
    ASSERT(cast_ai);
    return cast_ai;
};

class InstanceScript;

struct CreatureSpawn
{
    uint32 entry;
    Position spawnPos;
};

struct GOSpawn
{
    uint32 entry;
    GOPosition spawnPos;
};

class SummonList
{
public:
    typedef GuidList StorageType;
    typedef StorageType::iterator iterator;
    typedef StorageType::const_iterator const_iterator;
    typedef StorageType::size_type size_type;
    typedef StorageType::value_type value_type;

    explicit SummonList(Creature* creature)
        : me(creature)
        , despawnLock(false)
    { }

    // And here we see a problem of original inheritance approach. People started
    // to exploit presence of std::list members, so I have to provide wrappers

    iterator begin()
    {
        return storage_.begin();
    }

    const_iterator begin() const
    {
        return storage_.begin();
    }

    iterator end()
    {
        return storage_.end();
    }

    const_iterator end() const
    {
        return storage_.end();
    }

    iterator erase(iterator i)
    {
        return storage_.erase(i);
    }

    bool empty() const
    {
        return storage_.empty();
    }

    size_type size() const
    {
        return storage_.size();
    }

    void Clear() { storage_.clear(); }
    void Summon(Creature const* summon) { storage_.push_back(summon->GetGUID()); }
    void Despawn(Creature const* summon)
    {
        if (!despawnLock)
            storage_.remove(summon->GetGUID());
    }
    void RemoveGUID(ObjectGuid guid)
    {
        if (!despawnLock)
            storage_.remove(guid);
    }
    void DespawnEntry(uint32 entry);
    void DespawnAll();
    void SetDespawnLock(bool lock) { despawnLock = lock; }

    template <typename T>
    void DespawnIf(T const &predicate)
    {
        if (!despawnLock)
            storage_.remove_if(predicate);
    }

    template <class Predicate>
    void DoAction(int32 info, Predicate& predicate, uint16 max = 0)
    {
        // We need to use a copy of SummonList here, otherwise original SummonList would be modified
        StorageType listCopy = storage_;
        Trinity::Containers::RandomResizeList<ObjectGuid, Predicate>(listCopy, predicate, max);
        for (StorageType::iterator i = listCopy.begin(); i != listCopy.end(); )
        {
            Creature* summon = Unit::GetCreature(*me, *i++);
            if (summon && summon->IsAIEnabled())
                summon->AI()->DoAction(info);
        }
    }

    void DoZoneInCombat(uint32 entry = 0);
    void RemoveNotExisting();
    bool HasEntry(uint32 entry) const;

private:
    Creature* me;
    StorageType storage_;
    bool despawnLock;
};

class EntryCheckPredicate
{
    public:
        EntryCheckPredicate(uint32 entry) : _entry(entry) { }
        bool operator()(ObjectGuid guid) { return guid.GetEntry() == _entry; }

    private:
        uint32 _entry;
};

class DummyEntryCheckPredicate
{
    public:
        bool operator()(ObjectGuid) { return true; }
};

struct ScriptedAI : public CreatureAI
{
    explicit ScriptedAI(Creature* creature);
    virtual ~ScriptedAI() { }

    // *************
    //CreatureAI Functions
    // *************

    void AttackStartNoMove(Unit* target);

    // Called at any Damage from any attacker (before damage apply)
    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) {}

    //Called at World update tick
    virtual void UpdateAI(uint32 diff);

    //Called at creature death
    void JustDied(Unit* /*killer*/) { }

    //Called before creature death
    void BeforeDied(Unit* /*killer*/) { }

    //Called at creature killing another unit
    void KilledUnit(Unit* /*victim*/) { }

    // Called when the creature summon successfully other creature
    void JustSummoned(Creature* /*summon*/) { }

    // Called when a summoned creature is despawned
    void SummonedCreatureDespawn(Creature* /*summon*/) { }

    // Called on despawn
    void OnDespawn() {}

    // Called when hit by a spell
    void SpellHit(Unit* /*caster*/, SpellInfo const* /*spell*/) { }

    // Called when spell hits a target
    void SpellHitTarget(Unit* /*target*/, SpellInfo const* /*spell*/) { }

    //Called at waypoint reached or PointMovement end
    void MovementInform(uint32 /*type*/, uint32 /*id*/) { }

    // Called when AI is temporarily replaced or put back when possess is applied or removed
    void OnPossess(bool /*apply*/) { }

    // *************
    // Variables
    // *************

    //Pointer to creature we are manipulating
    Creature* me;

    //For fleeing
    bool IsFleeing;

    // *************
    //Pure virtual functions
    // *************

    //Called at creature reset either by death or evade
    void Reset() { }

    //Called at creature aggro either by MoveInLOS or Attack Start
    void EnterCombat(Unit* /*victim*/) { }

    // Called before EnterCombat even before the creature is in combat.
    void AttackStart(Unit* /*target*/);

    void AttackStop();

    // *************
    //AI Helper Functions
    // *************

    //Start movement toward victim
    void DoStartMovement(Unit* target, float distance = 0.0f, float angle = 0.0f);

    //Start no movement on victim
    void DoStartNoMovement(Unit* target);

    //Stop attack of current victim
    void DoStopAttack();

    //Cast spell by spell info
    void DoCastSpell(Unit* target, SpellInfo const* spellInfo, bool triggered = false);

    //Plays a sound to all nearby players
    void DoPlaySoundToSet(WorldObject* source, uint32 soundId);

    //Drops all threat to 0%. Does not remove players from the threat list
    void DoResetThreat();

    float DoGetThreat(Unit* unit);
    void DoModifyThreatPercent(Unit* unit, int32 pct);

    void DoTeleportTo(float x, float y, float z, uint32 time = 0);
    void DoTeleportTo(float const pos[4]);

    //Teleports a player without dropping threat (only teleports to same map)
    void DoTeleportPlayer(Unit* unit, float x, float y, float z, float o);
    void DoTeleportAll(float x, float y, float z, float o);

    //Returns friendly unit with the most amount of hp missing from max hp
    Unit* DoSelectLowestHpFriendly(float range, uint32 minHPDiff = 1, int32 auraEntry = 0);

    //Returns a list of friendly CC'd units within range
    std::list<Creature*> DoFindFriendlyCC(float range);

    //Returns a list of all friendly units missing a specific buff within range
    std::list<Creature*> DoFindFriendlyMissingBuff(float range, uint32 spellId);

    //Spawns a creature relative to me
    Creature* DoSpawnCreature(uint32 entry, float offsetX, float offsetY, float offsetZ, float angle, uint32 type, uint32 despawntime);

    bool HealthBelowPct(uint32 pct) const { return me->HealthBelowPct(pct); }
    bool HealthAbovePct(uint32 pct) const { return me->HealthAbovePct(pct); }

    //Returns spells that meet the specified criteria from the creatures spell list
    SpellInfo const* SelectSpell(Unit* target, uint32 school, uint32 mechanic, SelectTargetType targets, uint32 powerCostMin, uint32 powerCostMax, float rangeMin, float rangeMax, SelectEffect effect);

    void SetEquipmentSlots(bool loadDefault, int32 mainHand = EQUIP_NO_CHANGE, int32 offHand = EQUIP_NO_CHANGE, int32 ranged = EQUIP_NO_CHANGE);

    // Used to control if MoveChase() is to be used or not in AttackStart(). Some creatures does not chase victims
    // NOTE: If you use SetCombatMovement while the creature is in combat, it will do NOTHING - This only affects AttackStart
    //       You should make the necessary to make it happen so.
    //       Remember that if you modified _isCombatMovementAllowed (e.g: using SetCombatMovement) it will not be reset at Reset().
    //       It will keep the last value you set.
    void SetCombatMovement(bool allowMovement);
    bool IsCombatMovementAllowed() const { return _isCombatMovementAllowed; }

    bool EnterEvadeIfOutOfCombatArea(uint32 const diff, const float distance = 100.0f);

    // return true for heroic mode. i.e.
    //   - for dungeon in mode 5-heroic,
    //   - for raid in mode 10-Heroic
    //   - for raid in mode 25-heroic
    // DO NOT USE to check raid in mode 25-normal.
    bool IsHeroic() const { return _isHeroic; }

    // return the dungeon or raid difficulty
    Difficulty GetDifficulty() const { return _difficulty; }

    // return true for 25 man or 25 man heroic mode
    bool Is25ManRaid() const { return _difficulty & RAID_DIFFICULTY_MASK_25MAN; }

    template<class T> inline
    const T& DUNGEON_MODE(const T& normal5, const T& heroic5) const
    {
        if (_difficulty == DUNGEON_DIFFICULTY_NORMAL)
            return normal5;

        return heroic5;
    }

    template<class T> inline
    const T& RAID_MODE(const T& normal10, const T& normal25) const
    {
        switch (_difficulty)
        {
            case RAID_DIFFICULTY_10MAN_NORMAL:
                return normal10;
            case RAID_DIFFICULTY_25MAN_NORMAL:
                return normal25;
            default:
                break;
        }

        return normal25;
    }

    template<class T> inline
    const T& RAID_MODE(const T& normal10, const T& normal25, const T& heroic10, const T& heroic25) const
    {
        switch (_difficulty)
        {
            case RAID_DIFFICULTY_10MAN_NORMAL:
                return normal10;
            case RAID_DIFFICULTY_25MAN_NORMAL:
                return normal25;
            case RAID_DIFFICULTY_10MAN_HEROIC:
                return heroic10;
            case RAID_DIFFICULTY_25MAN_HEROIC:
                return heroic25;
            default:
                break;
        }

        return heroic25;
    }

    void SetImmuneToPullPushEffects(bool immune);

    void SendEncounterFrame(Player* player, uint32 type, uint8 param1 = 0, uint8 param2 = 0);

    private:
        Difficulty _difficulty;
        uint32 _evadeCheckCooldown;
        bool _isCombatMovementAllowed;
        bool _isHeroic;
};

struct RangeAttackerAI : public ScriptedAI
{
    RangeAttackerAI(Creature* creature, float dist);

    void InitializeAI();

    void Reset();

    void _Reset();

    void AttackStart(Unit* who);

    bool UpdateRangeAI(uint32 diff);

    uint32 chaseTimer;
    float maxAttackDist;
};

struct LandAttackerAI : public ScriptedAI
{
    LandAttackerAI(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* target) override;

    Unit* SelectVictim();

    bool UpdateVictim();

    void UpdateAI(uint32 diff);
};

class BossAI : public ScriptedAI
{
    public:
        BossAI(Creature* creature, uint32 bossId);
        virtual ~BossAI() { }

        InstanceScript* const instance;
        BossBoundaryMap const* GetBoundary() const { return _boundary; }

        void JustSummoned(Creature* summon);
        void SummonedCreatureDespawn(Creature* summon);

        virtual void UpdateAI(uint32 diff);
        virtual void EnterEvadeMode();

        // Hook used to execute events scheduled into EventMap without the need
        // to override UpdateAI
        // note: You must re-schedule the event within this method if the event
        // is supposed to run more than once
        virtual void ExecuteEvent(uint32 /*eventId*/) { }

        virtual void ScheduleTasks() {}

        void Reset() { _Reset(); }
        void EnterCombat(Unit* /*who*/) { _EnterCombat(); }
        void JustDied(Unit* /*killer*/) { _JustDied(); }
        void JustReachedHome() { }

        const uint32 GetBossId() const { return _bossId; }

    protected:
        void _Reset();
        void _EnterCombat();
        void _JustDied();
        void _JustReachedHome() { me->setActive(false); }
        void _DespawnAtEvade();

        virtual bool CheckInRoom()
        {
            if (CheckBoundary(me))
                return true;

            EnterEvadeMode();
            return false;
        }

        bool CheckBoundary(Unit* who);
        void TeleportCheaters();

        EventMap events;
        SummonList summons;

    private:
        BossBoundaryMap const* const _boundary;
        uint32 const _bossId;
};

class WorldBossAI : public ScriptedAI
{
    public:
        WorldBossAI(Creature* creature);
        virtual ~WorldBossAI() { }

        void JustSummoned(Creature* summon);
        void SummonedCreatureDespawn(Creature* summon);

        virtual void UpdateAI(uint32 diff);

        // Hook used to execute events scheduled into EventMap without the need
        // to override UpdateAI
        // note: You must re-schedule the event within this method if the event
        // is supposed to run more than once
        virtual void ExecuteEvent(uint32 /*eventId*/) { }

        void Reset() { _Reset(); }
        void EnterCombat(Unit* /*who*/) { _EnterCombat(); }
        void JustDied(Unit* /*killer*/) { _JustDied(); }

    protected:
        void _Reset();
        void _EnterCombat();
        void _JustDied();

        EventMap events;
        SummonList summons;
};

template<class Checker>
struct ExploitersChecker
{
    public:
        ExploitersChecker(Creature* owner)
            : me(owner)
            , updateTimer(0)
        { }

        void Update(uint32 diff)
        {
            if (updateTimer <= diff)
            {
                updateTimer = 1000;

                for (auto itr = exploiters.begin(); itr != exploiters.end();)
                {
                    if (Player* target = ObjectAccessor::GetPlayer(*me, itr->first))
                    {
                        if (checker(target))
                        {
                            if (itr->second > 0)
                            {
                                --itr->second;
                                ++itr;
                                continue;
                            }

                            target->CastSpell(target, 98950, false);

                            if (Aura* aura = target->GetAura(98950))
                                aura->SetDuration(5000);
                        }
                    }

                    itr = exploiters.erase(itr);
                }

                ThreatContainer::StorageType const & threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Player* target = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (checker(target))
                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                exploiters.insert(std::make_pair(target->GetGUID(), 3));
            }
            else
                updateTimer -= diff;
        }

        void Reset()
        {
            exploiters.clear();
            updateTimer = 0;
        }

    private:
        Checker checker;
        Creature* me;
        uint32 updateTimer;

        typedef std::map<ObjectGuid, uint8> ExploitersContainer;
        ExploitersContainer exploiters;
};

class DelayEventDoAction : public BasicEvent
{
    public:
        DelayEventDoAction(Unit* me, int32 action)
            : m_me(me)
            , m_action(action)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            if (m_me->IsAIEnabled())
                m_me->GetAI()->DoAction(m_action);

            return true;
        }

    private:
        Unit* m_me;
        int32 m_action;
};

class DelayedRespawnAction : public BasicEvent
{
public:
    DelayedRespawnAction(SmartScript* s)
        : m_script(s)
    { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_script->ProcessEventsFor(SMART_EVENT_RESPAWN);
        return true;
    }

private:
    SmartScript *m_script;
};

class DelayEventSetData : public BasicEvent
{
    public:
        DelayEventSetData(Unit* me, uint32 type, uint32 data)
            : m_me(me)
            , m_type(type)
            , m_data(data)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            if (m_me->IsAIEnabled() && m_me->IsAlive())
                m_me->GetAI()->SetData(m_type, m_data);

            return true;
        }

    private:
        Unit* m_me;
        uint32 m_type;
        uint32 m_data;
};


class DelayEventCastSpell : public BasicEvent
{
    public:
        DelayEventCastSpell(Unit* caster, uint32 spellId, ObjectGuid targetGuid = ObjectGuid::Empty, ObjectGuid originalCasterGuid = ObjectGuid::Empty, bool triggered = false)
            : m_caster(caster)
            , m_spellId(spellId)
            , m_targetGuid(targetGuid)
            , m_originalCasterGuid(originalCasterGuid)
            , m_triggered(triggered)
        { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            Unit* target = ObjectAccessor::GetUnit(*m_caster, m_targetGuid);

            if (target || m_targetGuid.IsEmpty())
                m_caster->CastSpell(target, m_spellId, m_triggered, NULL, NULL, m_originalCasterGuid);

            return true;
        }

    private:
        Unit* m_caster;
        uint32 m_spellId;
        bool m_triggered;
        ObjectGuid m_targetGuid;
        ObjectGuid m_originalCasterGuid;
};

class DelayEventRemoveAura : public BasicEvent
{
    public:
        DelayEventRemoveAura(Unit* me, uint32 auraId)
            : m_me(me)
            , m_auraId(auraId)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            m_me->RemoveAura(m_auraId);
            return true;
        }

    private:
        Unit* m_me;
        int32 m_auraId;
};

class DelayEventTalkTo : public BasicEvent
{
    public:
        DelayEventTalkTo(Creature* creature, uint32 textId, ObjectGuid targetGuid, bool personal = false)
            : m_creature(creature)
            , m_textId(textId)
            , m_targetGuid(targetGuid)
            , m_personal(personal)
        { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            if (m_creature->IsAIEnabled())
                m_creature->AI()->Talk(m_textId, m_targetGuid, m_personal);

            return true;
        }

    private:
        Creature* m_creature;
        ObjectGuid m_targetGuid;
        uint32 m_textId;
        bool m_personal;
};

class DelayEventSetFacingTo : public BasicEvent
{
public:
    DelayEventSetFacingTo(Unit* unit, float angle = 0.f, ObjectGuid targetGuid = ObjectGuid::Empty)
        : m_unit(unit)
        , m_angle(angle)
        , m_targetGuid(targetGuid)
    { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        if (Unit* target = ObjectAccessor::GetUnit(*m_unit, m_targetGuid))
            m_unit->SetFacingToObject(target);
        else
            m_unit->SetFacingTo(m_angle);

        return true;
    }

    Unit* m_unit;
    float m_angle;
    ObjectGuid m_targetGuid;
};

class CombatPulseEvent : public BasicEvent
{
    public:
        CombatPulseEvent(Creature* me) : BasicEvent()
            , m_me(me)
        { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            if (m_me->IsInCombat())
            {
                Map::PlayerList const& lPlayers = m_me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = lPlayers.begin(); itr != lPlayers.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        if (player->IsGameMaster() || player->IsInCombatWith(m_me))
                            continue;

                        m_me->SetInCombatWith(player);
                        player->SetInCombatWith(m_me);
                        m_me->AddThreat(player, 0.0f);
                    }
                }
            }

            m_me->m_Events.AddEvent(new CombatPulseEvent(m_me), m_me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
            return true;
        }

    private:
        Creature* m_me;
};

class ExcludeTargetCheck
{
    public:
        ExcludeTargetCheck(WorldObject* excludeTarget)
            : m_excludeTarget(excludeTarget)
        { }

        bool operator()(WorldObject* object) const
        {
            return m_excludeTarget == object;
        }

    private:
        WorldObject* m_excludeTarget;
};

// SD2 grid searchers.
Creature* GetClosestCreatureWithEntry(WorldObject const *source, uint32 entry, float maxSearchRange, bool alive = true);
GameObject* GetClosestGameObjectWithEntry(WorldObject const *source, uint32 entry, float maxSearchRange);
void GetCreatureListWithEntryInGrid(std::list<Creature*>& list, WorldObject const *source, uint32 entry, float maxSearchRange);
void GetGameObjectListWithEntryInGrid(std::list<GameObject*>& list, WorldObject const *source, uint32 entry, float maxSearchRange);
void GetPlayerListInGrid(std::list<Player*>& list, WorldObject* source, float maxSearchRange);

#endif // SCRIPTEDCREATURE_H_

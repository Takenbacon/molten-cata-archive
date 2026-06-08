/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

#ifndef TRINITY_UNITAI_H
#define TRINITY_UNITAI_H

#include "Define.h"
#include "Unit.h"
#include "Containers.h"

#include <list>
#include <unordered_map>

class Player;
class Quest;

//Selection method used by SelectTarget
enum SelectAggroTarget
{
    SELECT_TARGET_RANDOM = 0,                               //Just selects a random target
    SELECT_TARGET_TOPAGGRO,                                 //Selects targes from top aggro to bottom
    SELECT_TARGET_BOTTOMAGGRO,                              //Selects targets from bottom aggro to top
    SELECT_TARGET_NEAREST,
    SELECT_TARGET_FARTHEST
};

// default predicate function to select target based on distance, player and/or aura criteria
struct DefaultTargetSelector : public std::unary_function<Unit*, bool>
{
    public:
        // unit: the reference unit
        // dist: if 0: ignored, if > 0: maximum distance to the reference unit, if < 0: minimum distance to the reference unit
        // playerOnly: self explaining
        // aura: if 0: ignored, if > 0: the target shall have the aura, if < 0, the target shall NOT have the aura
        DefaultTargetSelector(Unit const* unit, float dist = 0.f, float dist2 = 0.f, bool playerOnly = false, int32 aura = 0)
            : me(unit)
            , m_dist(dist)
            , m_playerOnly(playerOnly)
            , m_aura(aura)
            , m_dist2(dist2)
        { }

        bool operator()(Unit const* target) const
        {
            if (!me)
                return false;

            if (!target)
                return false;

            if (m_playerOnly && (target->GetTypeId() != TYPEID_PLAYER))
                return false;

            if (m_dist > 0.0f && !me->IsWithinCombatRange(target, m_dist))
                return false;

            if (m_dist < 0.0f && me->IsWithinCombatRange(target, -m_dist))
                return false;

            if (m_dist2 > 0.0f && !me->IsWithinCombatRange(target, m_dist2))
                return false;

            if (m_dist2 < 0.0f && me->IsWithinCombatRange(target, -m_dist2))
                return false;

            if (m_aura)
            {
                if (m_aura > 0)
                {
                    if (!target->HasAura(m_aura))
                        return false;
                }
                else
                {
                    if (target->HasAura(-m_aura))
                        return false;
                }
            }

            return true;
        }

    private:
        const Unit* me;
        float m_dist;
        float m_dist2;
        bool m_playerOnly;
        int32 m_aura;
};

// Target selector for spell casts checking range, auras and attributes
/// @todo Add more checks from Spell::CheckCast
struct SpellTargetSelector : public std::unary_function<Unit*, bool>
{
    public:
        SpellTargetSelector(Unit *caster, uint32 spellId);

        bool operator()(Unit const* target) const;

    private:
        Unit const* _caster;
        SpellInfo const* _spellInfo;
};

// Very simple target selector, will just skip main target
// NOTE: When passing to UnitAI::SelectTarget remember to use 0 as position for random selection
//       because tank will not be in the temporary list
struct NonTankTargetSelector : public std::unary_function<Unit*, bool>
{
public:
    NonTankTargetSelector(Unit* source, bool playerOnly = true)
        : m_source(source)
        , m_playerOnly(playerOnly)
    {
    }

    bool operator()(Unit const* target) const
    {
        if (!target)
            return false;

        if (m_playerOnly && target->GetTypeId() != TYPEID_PLAYER)
            return false;

        return target != m_source->GetVictim();
    }

private:
    Unit* m_source;
    bool m_playerOnly;
};

struct CreatureEntryTargetSelector : public std::unary_function<WorldObject*, bool>
{
    public:
        CreatureEntryTargetSelector(uint32 entry, bool positive = true)
            : m_entry(entry)
            , m_positive(positive)
        { }

        bool operator()(WorldObject* target) const
        {
            return (target->GetEntry() == m_entry) == m_positive;
        }

    private:
        uint32 m_entry;
        bool m_positive;
};

struct BehindTargetSelector : public std::unary_function<Unit*, bool>
{
    public:
        BehindTargetSelector(Unit* source)
            : m_source(source)
        { }

        bool operator()(Unit const* target) const
        {
            return !target->HasInArc(static_cast<float>(M_PI), m_source);
        }

    private:
        Unit* m_source;
};

struct PowersSelector : public std::unary_function<Unit*, bool>
{
    public:
        PowersSelector(Powers power)
            : m_power(power)
        { }

        bool operator()(Unit const* target) const
        {
            return target->getPowerType() == m_power;
        }

    private:
        Powers m_power;
};

struct UnitStateSelector : public std::unary_function<Unit*, bool>
{
    public:
        UnitStateSelector(uint32 state)
            : m_state(state)
        { }

        bool operator()(Unit const* target) const
        {
            return target->HasUnitState(m_state);
        }

    private:
        uint32 m_state;
};

struct AuraPresenceSelector : public std::unary_function<Unit*, bool>
{
    public:
        AuraPresenceSelector(int32 auraEntry)
            : m_auraEntry(auraEntry)
        { }

        bool operator()(Unit const* target) const
        {
            if (m_auraEntry > 0)
                return target->HasAura(m_auraEntry);
            else
                return !target->HasAura(-m_auraEntry);
        }

    private:
        int32 m_auraEntry;
};

template<class PREDICATE1, class PREDICATE2>
struct DoublePredicateSelector : public std::unary_function<Unit*, bool>
{
    public:
        DoublePredicateSelector(PREDICATE1 const& predicate1, PREDICATE2 const& predicate2)
            : m_predicate1(predicate1)
            , m_predicate2(predicate2)
        { }

        bool operator()(Unit const* target) const
        {
            return m_predicate1(target) && m_predicate2(target);
        }

    private:
        PREDICATE1 const& m_predicate1;
        PREDICATE2 const& m_predicate2;
};

enum AITarget
{
    AITARGET_SELF,
    AITARGET_VICTIM,
    AITARGET_ENEMY,
    AITARGET_ALLY,
    AITARGET_BUFF,
    AITARGET_DEBUFF
};

enum AICondition
{
    AICOND_AGGRO,
    AICOND_COMBAT,
    AICOND_DIE
};

#define AI_DEFAULT_COOLDOWN 5000

struct AISpellInfo
{
    AISpellInfo() :
        target(AITARGET_SELF), condition(AICOND_COMBAT),
        cooldown(AI_DEFAULT_COOLDOWN), realCooldown(0), maxRange(0.0f)
    { }

    AITarget target;
    AICondition condition;
    uint32 cooldown;
    uint32 realCooldown;
    float maxRange;
};

class UnitAI
{
    typedef std::unordered_map<uint32, AISpellInfo> AISpellInfoStore;

    protected:
        Unit* const me;

    public:
        explicit UnitAI(Unit* unit) : me(unit) { }
        virtual ~UnitAI() { }

        static AISpellInfo const * GetAISpellInfo(uint32 i);

        virtual bool CanAIAttack(Unit const* /*target*/) const { return true; }
        virtual void AttackStart(Unit* /*target*/);
        virtual void AttackStart(Unit* /*target*/, uint32 spellId);
        virtual void UpdateAI(uint32 diff) = 0;

        virtual void InitializeAI() { if (!me->isDead()) Reset(); }

        virtual void Reset() { }

        // Called when unit is charmed
        virtual void OnCharmed(bool apply) = 0;

        // Pass parameters between AI
        virtual void DoAction(int32 /*param*/) { }
        virtual uint32 GetData(uint32 /*id = 0*/) const { return 0; }
        virtual void SetData(uint32 /*id*/, uint32 /*value*/) { }
        virtual void SetGUID(ObjectGuid /*guid*/, int32 /*id*/ = 0) { }
        virtual ObjectGuid GetGUID(int32 /*id*/ = 0) const { return ObjectGuid::Empty; }

        Unit* SelectTarget(SelectAggroTarget targetType, uint32 position = 0, float dist = 0.0f, bool playerOnly = false, int32 aura = 0, float dist2 = 0.0f);

        // Select the targets satisfying the predicate.
        template <class Predicate>
        Unit* SelectTarget(SelectAggroTarget targetType, uint32 position, Predicate const& predicate)
        {
            ThreatContainer::StorageType const &threatlist = me->getThreatManager().getThreatList();
            if (position >= threatlist.size())
                return NULL;

            std::list<Unit*> targetList;
            for (auto itr = threatlist.cbegin(); itr != threatlist.cend(); ++itr)
            {
                Unit * const target = (*itr)->getTarget();
                if (target && me->CanSeeOrDetect(target) && predicate(target))
                    targetList.push_back(target);
            }

            if (position >= targetList.size())
                return NULL;

            if (targetType == SELECT_TARGET_NEAREST || targetType == SELECT_TARGET_FARTHEST)
                targetList.sort(Trinity::ObjectDistanceOrderPred(me));

            switch (targetType)
            {
                case SELECT_TARGET_NEAREST:
                case SELECT_TARGET_TOPAGGRO:
                {
                    auto itr = targetList.begin();
                    std::advance(itr, position);
                    return *itr;
                }
                case SELECT_TARGET_FARTHEST:
                case SELECT_TARGET_BOTTOMAGGRO:
                {
                    auto ritr = targetList.rbegin();
                    std::advance(ritr, position);
                    return *ritr;
                }
                case SELECT_TARGET_RANDOM:
                {
                    auto itr = targetList.begin();
                    std::advance(itr, urand(position, targetList.size() - 1));
                    return *itr;
                }
                default:
                    break;
            }

            return NULL;
        }

        void SelectTargetList(std::list<Unit*>& targetList, uint32 num, SelectAggroTarget targetType, float dist = 0.0f, bool playerOnly = false, int32 aura = 0, float dist2 = 0.0f);

        // Select the targets satisfying the predicate.
        template <class Predicate>
        void SelectTargetList(std::list<Unit*>& targetList, Predicate const& predicate, uint32 maxTargets, SelectAggroTarget targetType)
        {
            ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();
            if (threatlist.empty())
                return;

            for (auto itr = threatlist.cbegin(); itr != threatlist.cend(); ++itr)
            {
                Unit * const target = (*itr)->getTarget();
                if (target && predicate(target))
                    targetList.push_back(target);
            }

            if (targetList.size() < maxTargets)
                return;

            if (targetType == SELECT_TARGET_NEAREST || targetType == SELECT_TARGET_FARTHEST)
                targetList.sort(Trinity::ObjectDistanceOrderPred(me));

            if (targetType == SELECT_TARGET_FARTHEST || targetType == SELECT_TARGET_BOTTOMAGGRO)
                targetList.reverse();

            if (targetType == SELECT_TARGET_RANDOM)
                Trinity::Containers::RandomResizeList(targetList, maxTargets);
            else
                targetList.resize(maxTargets);
        }

        virtual void HandleReturnMovement() {}

        // Called at any Damage to any victim (after damage apply)
        virtual void DamageDealt(Unit* /*victim*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto*/ = NULL, uint32* logDamage = nullptr) { }

        // Called at any Damage from any attacker (after damage apply)
        // Note: it for recalculation damage or special reaction at damage
        // for attack reaction use AttackedBy called for not DOT damage in Unit::DealDamage also
        virtual void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto*/ = NULL, uint32* logDamage = nullptr) {}

        // Called when the creature receives heal
        virtual void HealReceived(Unit* /*done_by*/, uint32& /*addhealth*/) { }

        // Called when the unit heals
        virtual void HealDone(Unit* /*done_to*/, uint32& /*addhealth*/) { }

        /// Called when a spell is interrupted by Spell::EffectInterruptCast
        /// Use to reschedule next planned cast of spell.
        virtual void SpellInterrupted(uint32 /*spellId*/, uint32 /*unTimeMs*/) { }

        void AttackStartCaster(Unit* victim, float dist);

        void DoAddAuraToAllHostilePlayers(uint32 spellid);
        void DoCast(uint32 spellId, ObjectGuid ownerGuid = ObjectGuid::Empty);
        void DoCast(Unit* victim, uint32 spellId, bool triggered = false);
        void DoCast(SelectAggroTarget targetType, uint32 spellId, bool triggered = false, uint32 position = 0, float dist = 0.0f, bool playerOnly = true, int32 aura = 0, float dist2 = 0.0f);
        void DoCastToAllHostilePlayers(uint32 spellid, bool triggered = false);
        void DoCastVictim(uint32 spellId, bool triggered = false);
        void DoCastAOE(uint32 spellId, bool triggered = false);

        float DoGetSpellMaxRange(uint32 spellId, bool positive = false);

        virtual void DoMeleeAttackIfReady();
        bool DoSpellAttackIfReady(uint32 spell);

        static void FillAISpellInfo();

        virtual void sGossipHello(Player* /*player*/) { }
        virtual void sGossipSelect(Player* /*player*/, uint32 /*sender*/, uint32 /*action*/) { }
        virtual void sGossipSelectCode(Player* /*player*/, uint32 /*sender*/, uint32 /*action*/, char const* /*code*/) { }
        virtual void sQuestAccept(Player* /*player*/, Quest const* /*quest*/) { }
        virtual void sQuestSelect(Player* /*player*/, Quest const* /*quest*/) { }
        virtual void sQuestComplete(Player* /*player*/, Quest const* /*quest*/) { }
        virtual void sQuestReward(Player* /*player*/, Quest const* /*quest*/, uint32 /*opt*/) { }
        virtual bool sOnDummyEffect(Unit* /*caster*/, uint32 /*spellId*/, SpellEffIndex /*effIndex*/) { return false; }
        virtual void sOnGameEvent(bool /*start*/, uint16 /*eventId*/) { }

    private:
        static AISpellInfoStore aiSpellInfoStore_;
};

inline AISpellInfo const * UnitAI::GetAISpellInfo(uint32 spellId)
{
    AISpellInfoStore::const_iterator i = aiSpellInfoStore_.find(spellId);
    return (i != aiSpellInfoStore_.end()) ? &i->second : NULL;
}

class PlayerAI : public UnitAI
{
    protected:
        Player* const me;
    public:
        explicit PlayerAI(Player* player) : UnitAI((Unit*)player), me(player) { }

        void OnCharmed(bool apply);
};

class SimpleCharmedAI : public PlayerAI
{
    public:
        void UpdateAI(uint32 diff);
        SimpleCharmedAI(Player* player): PlayerAI(player) { }
};

#endif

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

#include "black_temple.h"

#define ACTION_CHECK_ATTRACTION 4

enum Texts
{
    //Speech'n'Sounds
    SAY_TAUNT    = 0,
    SAY_AGGRO    = 1,
    SAY_SPELL    = 2,
    SAY_SLAY     = 3,
    SAY_ENRAGE   = 4,
    SAY_DEATH    = 5
};

enum Spells
{
    SPELL_BEAM_SINISTER                 = 40859,
    SPELL_BEAM_VILE                     = 40860,
    SPELL_BEAM_WICKED                   = 40861,
    SPELL_BEAM_SINFUL                   = 40827,
    SPELL_SILENCING_SHRIEK              = 40823,
    SPELL_ENRAGE                        = 23537,
    SPELL_SABER_LASH_AURA               = 40816,
    SPELL_SABER_LASH_IMM                = 43690,
    SPELL_FATAL_ATTRACTION_TELEPORT     = 40869,
    SPELL_FATAL_ATTRACTION_DAMAGE       = 40871,
    SPELL_FATAL_ATTRACTION_AURA         = 41001,
    SPELL_FATAL_ATTRACTION_CHECK        = 40870,
    SPELL_BERSERK                       = 45078
};

enum Events
{
    EVENT_RANDOM_BEAM       = 1,
    EVENT_PRISMATIC_SHIELD,
    EVENT_FATAL_ATTRACTION,
    EVENT_SILENCING_SHRIEK,
    EVENT_RANDOM_TAUNT,
    EVENT_BERSERK
};

enum Beams
{
    SINISTER_BEAM,
    VILE_BEAM,
    WICKED_BEAM,
    SINFUL_BEAM
};

uint32 PrismaticAuras[6] =
{
    40897,                                                  // Holy
    40882,                                                  // Fire
    40883,                                                  // Nature
    40896,                                                  // Frost
    40880,                                                  // Shadow
    40891,                                                  // Arcane
};

static Position TeleportPoint[7]=
{
    {959.996f, 212.576f, 196.843f},
    {932.537f, 231.813f, 196.838f},
    {958.675f, 254.767f, 196.822f},
    {946.955f, 201.316f, 196.535f},
    {944.294f, 149.676f, 198.551f},
    {930.548f, 284.888f, 196.367f},
    {965.997f, 278.398f, 197.777f}
};

class boss_mother_shahraz : public CreatureScript
{
public:
    boss_mother_shahraz() : CreatureScript("boss_mother_shahraz") { }

    struct boss_shahrazAI : public BossAI
    {
        boss_shahrazAI(Creature* creature) : BossAI(creature, DATA_MOTHER_SHAHRAZ)
        {
            Initialize();
        }

        void Initialize()
        {
            BeamCount = 0;
            CurrentBeam = SINISTER_BEAM;   // 0 - Sinister, 1 - Vile, 2 - Wicked, 3 - Sinful
            Enraged = false;

            if (auraMap.empty())
            {
                for (int i = 0; i < 6; ++i)
                    auraMap.insert(std::make_pair(1 << (i + 1), 0));
            }
            else
                for (std::unordered_map<uint32, uint32>::iterator itr = auraMap.begin(); itr != auraMap.end(); ++itr)
                    itr->second = 0;
        }

        void Reset() override
        {
            Initialize();
            _Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            events.ScheduleEvent(EVENT_RANDOM_BEAM, 9000);
            events.ScheduleEvent(EVENT_FATAL_ATTRACTION, 20000);
            events.ScheduleEvent(EVENT_SILENCING_SHRIEK, 10000 + rand() % 10000);
            events.ScheduleEvent(EVENT_RANDOM_TAUNT, 25000 + rand() % 60000);
            events.ScheduleEvent(EVENT_PRISMATIC_SHIELD, 1000);
            events.ScheduleEvent(EVENT_BERSERK, 10*MINUTE*IN_MILLISECONDS);
            me->AddAura(40816, me);
            Talk(SAY_AGGRO);
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            Talk(SAY_DEATH);
        }

        void SpellHitTarget(Unit* pTarget, SpellInfo const* spellInfo) override
        {
            if (pTarget)
            {
                if (spellInfo->Id == SPELL_FATAL_ATTRACTION_TELEPORT)
                    m_fatalTargets.push_back(pTarget->GetGUID());
                else if (spellInfo->Id == 40810)
                    me->CastSpell(pTarget, SPELL_SABER_LASH_IMM, true);
            }
        }

        void TeleportPlayers()
        {
            m_fatalTargets.clear();

            DoCast(SPELL_FATAL_ATTRACTION_TELEPORT);
        }

        bool CheckAttraction()
        {
            bool remove = true;
            std::for_each(std::begin(m_fatalTargets), std::end(m_fatalTargets), [this, &remove](ObjectGuid n)
            {
                std::for_each(std::begin(m_fatalTargets), std::end(m_fatalTargets), [this, n, &remove](ObjectGuid b)
                {
                    if (b != n)
                    {
                        Unit* pTarget = ObjectAccessor::GetUnit(*me, n);
                        Unit* pOther = ObjectAccessor::GetUnit(*me, b);

                        if (pTarget && pOther)
                        {
                            if (remove)
                                remove = pTarget->GetExactDist2d(pOther) > 25.1f;                          
                        }

                    }
                });
            });

            return remove;
        }

        void DoAction(int32 iAction) override
        {
            if (iAction == ACTION_CHECK_ATTRACTION)
            {
                if (CheckAttraction())
                    std::for_each(std::begin(m_fatalTargets), std::end(m_fatalTargets), [this](ObjectGuid n)
                {
                    if (Unit* pTarget = ObjectAccessor::GetUnit(*me, n))
                        pTarget->RemoveAura(SPELL_FATAL_ATTRACTION_AURA);
                });
            }
        }

        void DoShieldOnPlayers()
        {
            for (std::unordered_map<uint32, uint32>::iterator itr = auraMap.begin(); itr != auraMap.cend(); ++itr)
            {
                if (itr->second)
                {
                    uint8 m_casts;
                    uint32 m_uiAura = GetFirstSchoolInMask((SpellSchoolMask)itr->first) - 1;

                    if (itr->second > 90000)
                        m_casts = 9;
                    else
                        m_casts = itr->second / 10000;

                    itr->second = 0;

                    ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();

                    for (auto m_ref : tList)
                    {
                        if (Unit* pTarget = ObjectAccessor::GetUnit(*me, m_ref->getUnitGuid()))
                        {
                            if (Aura* m_aura = me->AddAura(PrismaticAuras[m_uiAura], pTarget))
                                m_aura->SetStackAmount(m_casts);
                        }
                    }
                }
            }

        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* proto, uint32* /*logDamage = nullptr*/) override
        {
            if (!Enraged && me->HealthBelowPctDamaged(10, damage))
            {
                Enraged = true;
                DoCast(me, SPELL_ENRAGE, true);
                Talk(SAY_ENRAGE);
            }

            if (proto)
            {
                std::unordered_map<uint32, uint32>::iterator find = auraMap.find(proto->SchoolMask);
                if (find != auraMap.cend())
                    find->second += damage;
            }
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_RANDOM_BEAM:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                    {
                        switch (CurrentBeam)
                        {
                            case SINISTER_BEAM:
                                DoCast(target, SPELL_BEAM_SINISTER);
                                break;
                            case VILE_BEAM:
                                DoCast(target, SPELL_BEAM_VILE);
                                break;
                            case WICKED_BEAM:
                                DoCast(target, SPELL_BEAM_WICKED);
                                break;
                            case SINFUL_BEAM:
                                DoCast(target, SPELL_BEAM_SINFUL);
                                break;
                            default:
                                break;
                        }

                        ++BeamCount;
                        uint32 Beam = CurrentBeam;
                        if (BeamCount > 3)
                            while (CurrentBeam == Beam)
                                CurrentBeam = urand(0, 3);
                    }
                    events.ScheduleEvent(EVENT_RANDOM_BEAM, 9000);
                    break;
                case EVENT_PRISMATIC_SHIELD:
                    // PRENERF WOHOO
                    DoShieldOnPlayers();
                    events.ScheduleEvent(EVENT_PRISMATIC_SHIELD, 15000);
                    break;
                case EVENT_FATAL_ATTRACTION:
                    // Select 3 random targets teleport to a random location then make them cast explosions until they get away from each other.
                    TeleportPlayers();
                    Talk(SAY_SPELL);
                    events.ScheduleEvent(EVENT_FATAL_ATTRACTION, 35000 + rand() % 15000);
                    break;
                case EVENT_SILENCING_SHRIEK:
                    DoCastVictim(SPELL_SILENCING_SHRIEK);
                    events.ScheduleEvent(EVENT_SILENCING_SHRIEK, 14000 + rand() % 6000);
                    break;
                case EVENT_RANDOM_TAUNT:
                    Talk(SAY_TAUNT);
                    events.ScheduleEvent(EVENT_RANDOM_TAUNT, 25000 + rand() % 25000);
                    break;
                case EVENT_BERSERK:
                    DoCast(me, SPELL_BERSERK);
                    Talk(SAY_ENRAGE);
                    break;
                default:
                    break;
            }
        }

    private:
        uint32 BeamCount;
        uint32 CurrentBeam;
        bool Enraged;

        std::unordered_map<uint32, uint32> auraMap;
        GuidVector m_fatalTargets;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetBlackTempleAI<boss_shahrazAI>(creature);
    }
};

class spell_saber_lash : public SpellScriptLoader
{
public:
    spell_saber_lash() : SpellScriptLoader("spell_saber_lash") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        uint32 m_targets;

        bool Load() override
        {
            m_targets = 1;
            return true;
        }

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            m_targets = std::max((uint8)1, (uint8)targets.size());
        }

        void HandleEffectHitTarget(SpellEffIndex /*effIdx*/)
        {
            SetHitDamage(GetHitDamage() * m_targets);

            if (Unit* pTarget = GetHitUnit())
                pTarget->CastSpell(pTarget, SPELL_SABER_LASH_IMM, true);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_0, TARGET_UNIT_TARGET_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

// 40869
class spell_fatal_attraction_teleport : public SpellScriptLoader
{
public:
    spell_fatal_attraction_teleport() : SpellScriptLoader("spell_fatal_attraction_teleport") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void EmplaceTargets(std::list<WorldObject*>&targets)
        {
            targets.clear();
        }

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_SABER_LASH_IMM));
        }

        void HandleOnCast()
        {
            uint8 pos = urand(0, 6);
            WorldLocation loc(564, TeleportPoint[pos].GetPositionX(), TeleportPoint[pos].GetPositionY(), TeleportPoint[pos].GetPositionZ());
            SetExplTargetDest(loc);
        }

        void HandleEffectHitTarget(SpellEffIndex /*effIdx*/)
        {
            if (Unit* pCaster = GetCaster())
                pCaster->CastSpell(GetHitUnit(), SPELL_FATAL_ATTRACTION_AURA, true);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::EmplaceTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_1, SPELL_EFFECT_TELEPORT_UNITS);
            OnCast += SpellCastFn(spell_impl::HandleOnCast);
        }

    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_fatal_attraction_aura : public SpellScriptLoader
{
public:
    spell_fatal_attraction_aura() : SpellScriptLoader("spell_fatal_attraction_aura") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnPeriodic(AuraEffect const* /*aurEff*/)
        {
            if (Unit* pOwner = GetUnitOwner())
            {
                pOwner->CastSpell(pOwner, SPELL_FATAL_ATTRACTION_CHECK, true);
                pOwner->CastSpell(pOwner, SPELL_FATAL_ATTRACTION_DAMAGE, true, 0, 0, GetCaster() ? GetCaster()->GetGUID() : ObjectGuid::Empty);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleOnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_fatal_attraction_check : public SpellScriptLoader
{
public:
    spell_fatal_attraction_check() : SpellScriptLoader("spell_fatal_attraction_check") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        uint32 m_targets;

        bool Load() override
        {
            m_targets = 0;
            return true;
        }

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            targets.remove_if(Trinity::UnitAuraCheck(false, SPELL_FATAL_ATTRACTION_AURA));
            m_targets = targets.size();
        }

        void HandleAfterCast()
        {
            if (!m_targets)
            {
                if (Aura* pAura = GetCaster()->GetAura(SPELL_FATAL_ATTRACTION_AURA))
                    if (Unit* pCaster = pAura->GetCaster())
                        if (Creature* pMother = pCaster->ToCreature())
                            if (pMother->IsAIEnabled())
                                pMother->AI()->DoAction(ACTION_CHECK_ATTRACTION);
            }
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
            AfterCast += SpellCastFn(spell_impl::HandleAfterCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_mother_shahraz()
{
    new boss_mother_shahraz();

    new spell_saber_lash();
    new spell_fatal_attraction_teleport();
    new spell_fatal_attraction_aura();
    new spell_fatal_attraction_check();
}

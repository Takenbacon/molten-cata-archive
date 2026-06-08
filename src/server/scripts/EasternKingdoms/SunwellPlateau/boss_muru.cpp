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
#include "sunwell_plateau.h"

// Muru & Entropius's spells
enum Spells
{
    SPELL_ENRAGE                 = 26662,

    // Muru's spells
    SPELL_NEGATIVE_ENERGY           = 46009, //(this trigger 46008)
    SPELL_DARKNESS_PERIODIC         = 45998,
    SPELL_OPEN_ALL_PORTALS          = 46177,
    SPELL_TRANSFORM_MISSILE_VISUAL  = 46178,
    SPELL_OPEN_PORTAL               = 45977,
    SPELL_OPEN_PORTAL_2             = 45976,
    SPELL_SUMMON_BERSERKER_SOUTH    = 46037,
    SPELL_SUMMON_BERSERKER_NORTH    = 46040,
    SPELL_SUMMON_MAGE_SOUTH         = 46038,
    SPELL_SUMMON_MAGE_NORTH         = 46039,
    SPELL_VOID_ZONE_PREVISUAL       = 46265,
    SPELL_VOID_ZONE_PERIODIC        = 46262,
    SPELL_SUMMON_BLOODELF_PERIODIC  = 46041,
    SPELL_OPEN_PORTAL_PERIODIC      = 45994,
    SPELL_SUMMON_SUMMONER           = 45978,
    SPELL_SUMMON_VOID_SENTINEL      = 45988,
    SPELL_SUMMON_SUMMONER_VISUAL    = 45989,
    SPELL_SUMMON_ENTROPIUS          = 46217,
    SPELL_SUMMON_DARK_FIEND_START   = 46000,
    SPELL_SUMMON_DARK_FIEND_END     = SPELL_SUMMON_DARK_FIEND_START + 8,
    SPELL_SUMMON_DARK_FIEND         = 46263,

    // Entropius's spells
    SPELL_DARKNESS_E             = 46269,
    SPELL_BLACKHOLE              = 46282,
    SPELL_NEGATIVE_ENERGY_E      = 46284,
    SPELL_ENTROPIUS_SPAWN        = 46223,

    // Shadowsword Berserker's spells
    SPELL_FLURRY                 = 46160,
    SPELL_DUAL_WIELD             = 29651,

    // Shadowsword Fury Mage's spells
    SPELL_FEL_FIREBALL           = 46101,
    SPELL_SPELL_FURY             = 46102,

    // Void Sentinel's spells
    SPELL_SHADOW_PULSE           = 46087,
    SPELL_VOID_BLAST             = 46161,
    SPELL_SUMMON_VOID_SPAWN      = 46071,

    // Void Spawn's spells
    SPELL_SHADOW_BOLT_VOLLEY     = 46082,

    //Dark Fiend Spells
    SPELL_DARKFIEND_AOE          = 45944,
    SPELL_DARKFIEND_VISUAL       = 45936,
    SPELL_DARKFIEND_SKIN         = 45934,

    //Black Hole Spells
    SPELL_BLACKHOLE_SPAWN        = 46242,
    SPELL_BLACKHOLE_GROW         = 46228,
};

enum Events
{
    // M'uru
    EVENT_DARKNESS = 1,
    EVENT_SUMMON_HUMANOIDS,
    EVENT_SUMMON_SENTINEL,
    EVENT_PHASE_TRANSITION, // Delayed phase transition.
    EVENT_ENRAGE,

    // Entropius
    EVENT_SUMMON_BLACK_HOLE,
    EVENT_NEGATIVE_ENERGY,
    
    // Misc
    EVENT_VOID_BLAST,
    EVENT_REACT_STATE,
    EVENT_SPELL_FURY,
    EVENT_FEL_FIREBALL
};

static const Position aAddsPos[2] =
{
    { 1887.96f, 574.0f, 71.28f, 2.53f },
    { 1756.13f, 688.27f, 71.19f, 5.409f },
};

enum Phases
{
    PHASE_ONE = 1,
    PHASE_TWO,
};

enum eCreatures : uint32
{
    NPC_WORLD_TRIGGER           = 22515,
    NPC_SHADOWSWORD_BERSERKER   = 25798,
    NPC_SHADOWSWORD_FURY_MAGE   = 25799,
    NPC_SENTINEL_SUMMONER       = 25782,
};

class AggroEvent : public BasicEvent
{
public:
    AggroEvent(Creature* owner) : BasicEvent(), m_owner(owner) { }

    bool Execute(uint64, uint32) override
    {
        m_owner->SetReactState(REACT_AGGRESSIVE);
        if (m_owner->IsAIEnabled())
            m_owner->AI()->DoZoneInCombat(m_owner);

        return true;
    }

private:
    Creature* m_owner;
};

class PortalEvent : public BasicEvent
{
public:
    PortalEvent(Creature* owner, ObjectGuid target) : BasicEvent(), m_owner(owner), m_targetGuid(target) { }

    bool Execute(uint64, uint32) override
    {
        if (Creature* pTarget = ObjectAccessor::GetCreature(*m_owner, m_targetGuid))
            m_owner->CastSpell(pTarget, SPELL_SUMMON_SUMMONER_VISUAL, true);
            
        return true;
    }

private:
    Creature* m_owner;
    ObjectGuid m_targetGuid;
};

class OpenAllPortalsEvent : public BasicEvent
{
public:
    OpenAllPortalsEvent(Unit* caster, ObjectGuid targetGuid)
        : m_caster(caster)
        , m_targetGuid(targetGuid)
    { }

private:
    bool Execute(uint64 time, uint32 /*diff*/) override
    {
        Unit* target = ObjectAccessor::GetUnit(*m_caster, m_targetGuid);
        if (target || !m_targetGuid)
            m_caster->CastSpell(target, urand(0,1) ? 46208 : SPELL_TRANSFORM_MISSILE_VISUAL, true);

        if (m_caster->HasAura(SPELL_OPEN_PORTAL))
            m_caster->m_Events.AddEvent(this, time + (420 + rand32() % 250), true, DEFAULT_BASIC_EVENT_ID);

        return false;
    }

private:
    Unit* m_caster;
    ObjectGuid m_targetGuid;
};

class DarknessEvent : public BasicEvent
{
public:
    DarknessEvent(Creature* owner, ObjectGuid casterGuid) : BasicEvent(), m_owner(owner), m_casterGuid(casterGuid) {}

    bool Execute(uint64, uint32) override
    {
        m_owner->RemoveAura(SPELL_VOID_ZONE_PREVISUAL);
        m_owner->AddAura(SPELL_VOID_ZONE_PERIODIC, m_owner);

        if (Creature* pCreature = ObjectAccessor::GetCreature(*m_owner, m_casterGuid))
            pCreature->SummonCreature(NPC_DARK_FIENDS, *m_owner, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);

        return true;
    }

private:
    Creature* m_owner;
    ObjectGuid m_casterGuid;
};

class boss_entropius : public CreatureScript
{
public:
    boss_entropius() : CreatureScript("boss_entropius") { }

    class ai_impl : public BossAI
    {
    public:
        ai_impl(Creature* pCreature) : BossAI(pCreature, DATA_MURU), negativeEnergyCount(1)
        {
            me->SetReactState(REACT_DEFENSIVE);
            me->m_Events.AddEvent(new AggroEvent(me), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
            events.ScheduleEvent(EVENT_DARKNESS, 10000);
            events.ScheduleEvent(EVENT_SUMMON_BLACK_HOLE, 15000);
            events.ScheduleEvent(EVENT_NEGATIVE_ENERGY, 12000 + rand32() % 3000);
        }

        void Reset() override
        {
            DoCast(SPELL_ENTROPIUS_SPAWN);
            me->AddAura(SPELL_NEGATIVE_ENERGY_E, me);
            negativeEnergyCount = 1;
        }

        void EnterCombat(Unit*) override
        {
            _EnterCombat();
        }

        void JustDied(Unit* pKiller) override
        {
            if (Creature* pMuru = GetMuru())
                pKiller->Kill(pMuru);
        }

        void ScheduleEnrageTimer(uint32 m_time)
        {
            events.ScheduleEvent(EVENT_ENRAGE, m_time);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            if (Creature* pMuru = GetMuru())
                if (pMuru->IsAIEnabled())
                    pMuru->AI()->JustSummoned(pSummoned);

            switch (pSummoned->GetEntry())
            {
            case NPC_DARKNESS:
                pSummoned->m_Events.AddEvent(new DarknessEvent(pSummoned, me->GetGUID()), pSummoned->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                break;
            default:
                break;
            }
        }

        uint32 GetData(uint32) const override
        {
            return (uint32)negativeEnergyCount;
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
            case EVENT_ENRAGE:
                DoCast(SPELL_ENRAGE);
                break;
            case EVENT_SUMMON_BLACK_HOLE:
                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                    DoCast(pTarget, SPELL_BLACKHOLE);
                events.ScheduleEvent(EVENT_SUMMON_BLACK_HOLE, 25000 + rand32() % 5000);
                break;
            case EVENT_DARKNESS:
                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 1, 0, true))
                    DoCast(pTarget, SPELL_DARKNESS_E);
                events.ScheduleEvent(EVENT_DARKNESS, 20000);
                break;
            case EVENT_NEGATIVE_ENERGY:
                ++negativeEnergyCount;
                events.ScheduleEvent(EVENT_NEGATIVE_ENERGY, 12000 + rand32() % 3000);
                break;
            }
        }

    private:
        Creature* GetMuru() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_MURU)); }
        uint8 negativeEnergyCount;
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetSunwellPlateauAI<ai_impl>(pCreature);
    }
};

class boss_muru : public CreatureScript
{
public:
    boss_muru() : CreatureScript("boss_muru") {}

    class ai_impl : public BossAI
    {
    public:
        ai_impl(Creature* pCreature) : BossAI(pCreature, DATA_MURU)
        {
            SetCombatMovement(false);
        }

        void Reset() override
        {
            _Reset();

            me->SetDisplayId(me->GetNativeDisplayId());
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            m_portalGuid.Clear();
        }

        void EnterCombat(Unit*) override
        {
            _EnterCombat();

            me->AddAura(SPELL_NEGATIVE_ENERGY, me);
            me->AddAura(SPELL_DARKNESS_PERIODIC, me);
            me->AddAura(SPELL_OPEN_PORTAL_PERIODIC, me);
            events.ScheduleEvent(EVENT_SUMMON_HUMANOIDS, 8000);
            events.ScheduleEvent(EVENT_ENRAGE, 10 * MINUTE*IN_MILLISECONDS);
        }

        void JustDied(Unit*) override
        {
            summons.DespawnIf([this](ObjectGuid m) -> bool
            {
                if (Creature* pCreature = ObjectAccessor::GetCreature(*me, m))
                    return pCreature->GetEntry() != NPC_ENTROPIUS;

                return true;
            });

            instance->SetBossState(DATA_MURU, DONE);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth())
            {
                damage = 0;

                if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
                {
                    me->RemoveAllAurasOnEvade();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    events.Reset();
                    DoCast(me, SPELL_OPEN_ALL_PORTALS, true);
                    events.ScheduleEvent(EVENT_PHASE_TRANSITION, 6000);
                }
            }
        }

        void MoveCreatureToTrigger(Creature* pCreature)
        {
            if (Creature* pTrigger = GetClosestCreatureWithEntry(pCreature, NPC_WORLD_TRIGGER, 60.f))
                pCreature->GetMotionMaster()->MoveSplinePoint(*pTrigger, 10.f, false);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            summons.Summon(pSummoned);

            switch (pSummoned->GetEntry())
            {
            case NPC_ENTROPIUS:
                if (!me->HasAura(SPELL_ENRAGE))
                {
                    if (boss_entropius::ai_impl* pAI = dynamic_cast<boss_entropius::ai_impl*>(pSummoned->AI()))
                        pAI->ScheduleEnrageTimer(events.GetTimeUntilEvent(EVENT_ENRAGE));
                }
                else
                    pSummoned->AddAura(SPELL_ENRAGE, pSummoned);
                break;
            case NPC_SHADOWSWORD_BERSERKER:
            case NPC_SHADOWSWORD_FURY_MAGE:
                pSummoned->setActive(true);
                MoveCreatureToTrigger(pSummoned);
                pSummoned->SetReactState(REACT_DEFENSIVE);
                pSummoned->m_Events.AddEvent(new AggroEvent(pSummoned), pSummoned->m_Events.CalculateTime(pSummoned->GetSplineDuration() + 1500));
                break;
            case NPC_SENTINEL_SUMMONER:
                if (Creature* pPortal = ObjectAccessor::GetCreature(*me, m_portalGuid))
                    pPortal->m_Events.AddEvent(new DelayEventCastSpell(pPortal, SPELL_SUMMON_SUMMONER_VISUAL, pSummoned->GetGUID()), pPortal->m_Events.CalculateTime(5000));
                break;
            default:
                break;
            }
        }

        void SummonedCreatureDespawn(Creature* pSummoned) override
        {
            summons.Despawn(pSummoned);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SUMMON_HUMANOIDS:
                    DoCast(me, SPELL_SUMMON_BLOODELF_PERIODIC, true);
                    break;
                case EVENT_ENRAGE:
                    DoCast(me, SPELL_ENRAGE, true);
                    break;
                case EVENT_PHASE_TRANSITION:
                    DoCast(SPELL_SUMMON_ENTROPIUS);
                    events.ScheduleEvent(EVENT_DARKNESS, 3000);
                    break;
                case EVENT_DARKNESS:
                    me->SetDisplayId(11686);
                    break;
                }
            }
        }

        void SetGUID(ObjectGuid guid, int32) override { m_portalGuid = guid; }

    private:
        ObjectGuid m_portalGuid;
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetSunwellPlateauAI<ai_impl>(pCreature);
    }
};

class npc_dark_fiend : public CreatureScript
{
    public:
        npc_dark_fiend() : CreatureScript("npc_dark_fiend") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new ai_impl(creature);
        }

        class ai_impl : public ScriptedAI
        {
        public:
            ai_impl(Creature* creature) : ScriptedAI(creature)
            {
                me->SetReactState(REACT_PASSIVE);
                events.ScheduleEvent(EVENT_REACT_STATE, 2500);
                me->SetSpeed(MOVE_RUN, 0.5f);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->AddAura(34311, me);
                me->AddAura(39811, me);
            }

            void SpellHit(Unit* /*caster*/, const SpellInfo* Spell) override
            {
                for (uint8 i = 0; i < 3; ++i)
                    if (Spell->Effects[i].Effect == SPELL_EFFECT_DISPEL)
                    {
                        events.Reset();
                        me->StopMoving();
                        me->DespawnOrUnsummon(1500);
                        DoCast(me, SPELL_DARKFIEND_VISUAL);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                damage = 0;
            }

            void CheckDist()
            {
                ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();

                for (auto pRef : tList)
                {
                    if (Player* pVictim = ObjectAccessor::GetPlayer(*me, pRef->getUnitGuid()))
                    {
                        if (pVictim->IsWithinDist2d(me, 5.5f))
                        {
                            DoCast(me, SPELL_DARKFIEND_AOE, true);
                            events.Reset();
                            me->StopMoving();
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->DespawnOrUnsummon(1500);
                            return;
                        }
                    }
                }

                events.ScheduleEvent(EVENT_VOID_BLAST, 500);
            }

            void UpdateAI(uint32 uiDiff) override
            {
                events.Update(uiDiff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                    case EVENT_REACT_STATE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        DoZoneInCombat(me);
                        events.ScheduleEvent(EVENT_VOID_BLAST, 500);
                        break;
                    case EVENT_VOID_BLAST:
                        CheckDist();
                        break;
                    }
                }
            }

        private:
            EventMap events;
        };
};

class npc_void_sentinel : public CreatureScript
{
    public:
        npc_void_sentinel() : CreatureScript("npc_void_sentinel") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<ai_impl>(creature);
        }

        class ai_impl : public ScriptedAI
        {
        public:
            ai_impl(Creature* creature) : ScriptedAI(creature)
            {
                me->SetReactState(REACT_DEFENSIVE);
                events.ScheduleEvent(EVENT_REACT_STATE, 2500);
            }

            void EnterCombat(Unit*) override
            {
                events.ScheduleEvent(EVENT_VOID_BLAST, 10000 + rand32() % 5000);
            }

            void JustSummoned(Creature* pSummoned) override
            {
                if (Creature* pMuru = ObjectAccessor::GetCreature(*me, me->GetInstanceScript()->GetGuidData(NPC_MURU)))
                    if (pMuru->IsAIEnabled())
                        pMuru->AI()->JustSummoned(pSummoned);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    for (int i = 0; i < 8; ++i)
                        DoCast(me, SPELL_SUMMON_VOID_SPAWN, true);
                }
            }

            void UpdateAI(uint32 uiDiff) override
            {
                events.Update(uiDiff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                    case EVENT_REACT_STATE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        DoZoneInCombat(me);
                        break;
                    case EVENT_VOID_BLAST:
                        DoCastVictim(SPELL_VOID_BLAST);
                        events.ScheduleEvent(EVENT_VOID_BLAST, 12000 + rand32() % 8000);
                        break;
                    }
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }

        private:
            EventMap events;
        };
};

class npc_blackhole : public CreatureScript
{
    public:
        npc_blackhole() : CreatureScript("npc_blackhole") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_blackholeAI>(creature);
        }

        struct npc_blackholeAI : public ScriptedAI
        {
            npc_blackholeAI(Creature* creature) : ScriptedAI(creature)
            {
            }

            void Reset() override
            {
                me->SetReactState(REACT_PASSIVE);
                DoCast(me, 46242, true);
                events.ScheduleEvent(1, 2500);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                case 1:
                    me->GetMotionMaster()->MoveRandom(30.f);
                    DoCast(me, SPELL_BLACKHOLE_GROW, true);
                    break;
                }
            }
        
        private:
            EventMap events;
        };
};

class npc_shadowsword_fury_mage : public CreatureScript
{
public:
    npc_shadowsword_fury_mage() : CreatureScript("npc_shadowsword_fury_mage") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature) {}

        bool CanBolt(Unit* pVictim) const
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_FEL_FIREBALL);
            int32 mana = me->GetPower(POWER_MANA);

            if (me->GetDistance(*pVictim) > spellInfo->GetMaxRange(true) ||
                me->GetDistance(*pVictim) < spellInfo->GetMinRange(true) ||
                !me->IsWithinLOSInMap(pVictim) ||
                mana < spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask()))
                return false;

            return true;
        }

        void EnterCombat(Unit*) override
        {
            events.ScheduleEvent(EVENT_SPELL_FURY, 15000 + rand32() % 10000);
            events.ScheduleEvent(EVENT_FEL_FIREBALL, 1000);
        }

        void HandleLightningBolt(Unit* pVictim)
        {
            if (!CanBolt(pVictim))
            {
                if (me->HasAura(SPELL_SPELL_FURY))
                {
                    ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();

                    for (auto pRef : tList)
                    {
                        if (Unit* pTarget = ObjectAccessor::GetUnit(*me, pRef->getUnitGuid()))
                        {
                            if (CanBolt(pTarget))
                            {
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                                DoCast(pTarget, SPELL_FEL_FIREBALL);
                                events.ScheduleEvent(EVENT_FEL_FIREBALL, 1400);
                                return;
                            }
                        }
                    }
                }

                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->MoveChase(pVictim);
                }

                events.ScheduleEvent(EVENT_FEL_FIREBALL, 500);
            }
            else
            {
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                DoCast(pVictim, SPELL_FEL_FIREBALL);
                events.ScheduleEvent(EVENT_FEL_FIREBALL, 2200);
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_FEL_FIREBALL:
                    HandleLightningBolt(me->GetVictim());
                    break;
                case EVENT_SPELL_FURY:
                    DoCast(SPELL_SPELL_FURY);
                    events.ScheduleEvent(EVENT_SPELL_FURY, 20000 + rand32() % 15000);
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

class spell_bloodelf_periodic : public SpellScriptLoader
{
public:
    spell_bloodelf_periodic() : SpellScriptLoader("spell_bloodelf_periodic") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnPeriodic(AuraEffect const*)
        {
            if (Unit* pOwner = GetUnitOwner())
            {
                std::for_each(std::begin(aAddsPos), std::end(aAddsPos), [pOwner](Position pos)
                {
                    for (uint8 i = 0; i < 2; ++i)
                        pOwner->SummonCreature(NPC_SHADOWSWORD_BERSERKER, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 12000 + rand32() % 12000);

                    pOwner->SummonCreature(NPC_SHADOWSWORD_FURY_MAGE, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 12000 + rand32() % 12000);
                });
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleOnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_darkness_muru : public SpellScriptLoader
{
public:
    spell_darkness_muru() : SpellScriptLoader("spell_darkness_muru") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectLaunch(SpellEffIndex)
        {
            if (Unit* pCaster = GetCaster())
            {
                for (uint32 m_spell = SPELL_SUMMON_DARK_FIEND_START; m_spell < SPELL_SUMMON_DARK_FIEND_END; ++m_spell)
                    pCaster->CastSpell(pCaster, m_spell, true);
            }
        }

        void Register()
        {
            OnEffectLaunch += SpellEffectFn(spell_impl::HandleEffectLaunch, EFFECT_0, SPELL_EFFECT_PERSISTENT_AREA_AURA);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_open_portal : public SpellScriptLoader
{
public:
    spell_open_portal() : SpellScriptLoader("spell_open_portal") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex)
        {
            if (Unit* pUnit = GetHitUnit())
            {
                pUnit->CastSpell(pUnit, SPELL_OPEN_PORTAL, true);

                if (Unit* pCaster = GetCaster())
                {
                    if (Creature* pCreature = pCaster->ToCreature())
                        if (pCreature->AI())
                            pCreature->AI()->SetGUID(pUnit->GetGUID());

                    pUnit->CastSpell((Unit*)NULL, SPELL_SUMMON_SUMMONER, true, NULL, NULL, pCaster->GetGUID());
                }

            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_open_all_portals : public SpellScriptLoader
{
public:
    spell_open_all_portals() : SpellScriptLoader("spell_open_all_portals") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex)
        {
            if (Unit* pUnit = GetHitUnit())
            {
                pUnit->CastSpell(pUnit, SPELL_OPEN_PORTAL, true);

                if (Unit* pCaster = GetCaster())
                    pUnit->m_Events.AddEvent(new OpenAllPortalsEvent(pUnit, pCaster->GetGUID()), pUnit->m_Events.CalculateTime(200 + rand() % 1000), true, DEFAULT_BASIC_EVENT_ID);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_summon_summoner : public SpellScriptLoader
{
public:
    spell_summon_summoner() : SpellScriptLoader("spell_summon_summoner") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleOnCast()
        {
            if (Unit* pCaster = GetCaster())
            {
                float x, y, z;
                float ori = pCaster->GetOrientation();

                x = pCaster->GetPositionX() + frand(5.f, 7.f) * cos(ori);
                y = pCaster->GetPositionY() + frand(5.f, 7.f) * sin(ori);
                z = pCaster->GetMap()->GetHeight(x, y, pCaster->GetPositionZ()) + 1.2f;

                WorldLocation loc(580, x, y, z, ori);
                SetExplTargetDest(loc);
            }
        }

        void Register()
        {
            OnCast += SpellCastFn(spell_impl::HandleOnCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_summon_summoner_visual : public SpellScriptLoader
{
public:
    spell_summon_summoner_visual() : SpellScriptLoader("spell_summon_summoner_visual") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex)
        {
            if (Unit* pUnit = GetHitUnit())
            {
                if (InstanceScript* instance = pUnit->GetInstanceScript())
                {
                    if (instance->GetBossState(DATA_MURU) != IN_PROGRESS)
                        return;

                    if (Unit* pMuru = ObjectAccessor::GetCreature(*pUnit, instance->GetGuidData(NPC_MURU)))
                        pUnit->CastSpell(pUnit, SPELL_SUMMON_VOID_SENTINEL, true, NULL, NULL, pMuru->GetGUID());
                }

            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_negative_energy : public SpellScriptLoader
{
public:
    spell_negative_energy() : SpellScriptLoader("spell_negative_energy") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            if (Creature* pCaster = GetCreatureCaster())
            {
                if (!targets.empty())
                    if (pCaster->IsAIEnabled())
                        Trinity::Containers::RandomResizeList(targets, pCaster->AI()->GetData(0));
            }
        }

        void HandleEffectHitTarget(SpellEffIndex)
        {
            Unit* pCaster = GetCaster();
            Unit* pTarget = GetHitUnit();

            if (pCaster && pTarget)
                pCaster->CastSpell(pTarget, 46285, true);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_black_hole_muru : public SpellScriptLoader
{
public:
    spell_black_hole_muru() : SpellScriptLoader("spell_black_hole_muru") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex effIdx)
        {
            Unit* pUnit = GetHitUnit();
            Unit* pCaster = GetCaster();

            if (pCaster && pUnit)
            {
                PreventHitDefaultEffect(effIdx);
                Position pos = pCaster->GetPosition();
                Position offset(frand(-10.f, 10.f), frand(-10.f, 10.f), frand(2.f, 6.f));
                pos.RelocateOffset(offset);

                uint8 loopProt = 0;

                while (!pCaster->IsWithinLOS(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ()))
                {
                    Position offset(frand(-10.f, 10.f), frand(-10.f, 10.f), frand(2.f, 6.f));
                    pos.RelocateOffset(offset);
                    ++loopProt;

                    if (loopProt > 15)
                        return;
                }

                float speedXY = float(GetSpellInfo()->Effects[effIdx].MiscValue) * 0.1f;
                float speedZ = pUnit->GetDistance(pos) / speedXY * 0.5f * Movement::gravity;

                pUnit->GetMotionMaster()->MoveJump(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), speedXY, speedZ);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_PULL_TOWARDS_DEST);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_muru()
{
    new boss_muru();
    new boss_entropius();
    new npc_dark_fiend();
    new npc_void_sentinel();
    new npc_blackhole();
    new npc_shadowsword_fury_mage();

    new spell_bloodelf_periodic();
    new spell_darkness_muru();
    new spell_open_portal();
    new spell_open_all_portals();
    new spell_summon_summoner();
    new spell_summon_summoner_visual();
    new spell_negative_energy();
    new spell_black_hole_muru();
}

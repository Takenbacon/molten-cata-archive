/*
 * Copyright (C) 2011-2012 Project SkyFire <http://www.projectskyfire.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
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

#include "ScriptPCH.h"
#include "throne_of_the_tides.h"

enum eNazjarYells
{
    SAY_AGGRO       = 0,
    SAY_66_PRECENT,
    SAY_33_PRECENT,
    SAY_DEATH,
    SAY_KILL
};

enum eNazjarSpells
{
    SPELL_WATERSPOUT            = 75683,

    SPELL_FUNGAL_SPORE          = 76001,
    SPELL_SHOCK_BLAST           = 76008,
    SPELL_SUMMON_GEYSER         = 75722,
    SPELL_GEYSER_ERUPTION       = 75700,
    SPELL_GEYSER_DOT            = 91349,

    // Heroic
    SPELL_WATERSPOUT_SUMMON     = 90495,
    SPELL_WATERSPOUT_TORNADO    = 90479,
    SPELL_SHOCK_BLAST_H         = 91477,
    SPELL_GEYSER_ERUPTION_H     = 91469,
    SPELL_FAITHFUL_CREDIT       = 94042
};

enum
{
    SUMMON_COUNT                = 3,
    NPC_GEYSER_OUTER_RING       = 48983,
};

struct Coords
{
    uint32 entry;
    const Position pos;
};

static Coords Info[SUMMON_COUNT] =
{
    {NPC_SUMMONED_GUARD, {245.5326f, 802.2247f, 827.077f,  3.147335f} },
    {NPC_SUMMONED_WITCH, {191.3464f, 749.5135f, 829.2922f, 1.532863f} },
    {NPC_SUMMONED_WITCH, {191.8492f, 855.9581f, 829.4203f, 4.705678f} }
};

static const float centerPos[4] = {192.056f, 802.527f, 807.638f, 3.13f};

class boss_lady_nazjar : public CreatureScript
{
    class AggroEvent : public BasicEvent
    {
    public:
        AggroEvent(Creature* creature) : me(creature) { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->RemoveAurasDueToSpell(SPELL_WINDOW_BREAK_EFFECT);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetDisableGravity(false);
            me->SetInCombatWithZone();
            return true;
        }

    private:
        Creature* me;
    };

    struct boss_lady_nazjarAI : public TottBossAI
    {
        enum
        {
            EVENT_GEYSER        = 1,
            EVENT_FUNGAL_SPORES,
            EVENT_SHOCK_BLAST,
            EVENT_WATERSPOUT_END,
        };

        boss_lady_nazjarAI(Creature* creature) : TottBossAI(creature, DATA_LADY_NAZJAR_EVENT)
        {
        }

        uint8 SummonCount;
        uint8 WaterSpoutCounter;
        bool waterSpout;

        void Reset()
        {
            WaterSpoutCounter = 0;
            SummonCount = 0;
            waterSpout = false;

            SetOuterGeysers(false);

            instance->HandleGameObject(instance->GetGuidData(GO_LADY_NAZJAR_DOOR), true);

            TottBossAI::Reset();
        }

        void JustDied(Unit* /*killer*/)
        {
            Talk(SAY_DEATH);
            SetOuterGeysers(false);

            _JustDied();
        }

        void EnterCombat(Unit* /*Ent*/)
        {
            instance->HandleGameObject(instance->GetGuidData(GO_LADY_NAZJAR_DOOR), false);
            events.ScheduleEvent(EVENT_FUNGAL_SPORES, 10000);
            events.ScheduleEvent(EVENT_SHOCK_BLAST, 13000);
            events.ScheduleEvent(EVENT_GEYSER, 12000);
            Talk(SAY_AGGRO);
            _EnterCombat();
        }

        void KilledUnit(Unit* victim)
        {
            if (me->IsAlive() && victim->ToPlayer())
                Talk(SAY_KILL);
        }

        void SummonedCreatureDies (Creature* summon, Unit* /*killer*/)
        {
            switch(summon->GetEntry())
            {
                case NPC_SUMMONED_WITCH:
                case NPC_SUMMONED_GUARD:
                    --SummonCount;
                    if (!SummonCount && waterSpout)
                        events.RescheduleEvent(EVENT_WATERSPOUT_END, 1000);
                    break;
            }
        }

        void JustSummoned(Creature* creature)
        {
            if (creature->GetEntry() == NPC_SUMMONED_WATERSPOUT)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.0f, true))
                {
                    Position pos;
                    float angle = me->GetRelativeAngle(target);
                    me->GetFirstCollisionPosition(pos, 60.0f, angle, me->GetObjectSize());

                    creature->GetMotionMaster()->MovePoint(1, pos);
                    creature->ForcedDespawn(creature->GetSplineDuration());
                }
            }

            summons.Summon(creature);
        }

        void SetOuterGeysers(bool enable)
        {
            std::list<Creature*> cList;
            GetCreatureListWithEntryInGrid(cList, me, NPC_GEYSER_OUTER_RING, 100.0f);
            for (std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
            {
                if (enable)
                    (*itr)->CastSpell(*itr, SPELL_GEYSER_DOT, true);
                else
                    (*itr)->RemoveAurasDueToSpell(SPELL_GEYSER_DOT);
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (WaterSpoutCounter < 2 && me->HealthBelowPctDamaged(WaterSpoutCounter ? 31 : 61, damage))
            {
                me->InterruptNonMeleeSpells(true);
                ++WaterSpoutCounter;
                waterSpout = true;
                events.Reset();
                Talk(WaterSpoutCounter ? SAY_33_PRECENT : SAY_66_PRECENT);
                events.ScheduleEvent(EVENT_WATERSPOUT_END, 60000);

                // Stop movement
                SetCombatMovement(false);
                me->StopMoving();
                SetOuterGeysers(true);

                if (IsHeroic())
                    DoTeleportTo(centerPos);

                for(uint8 i = 0; i < SUMMON_COUNT; ++i)
                    if (Creature* creature = me->SummonCreature(Info[i].entry, Info[i].pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10000))
                    {
                        creature->SetDisableGravity(true);
                        creature->SetReactState(REACT_PASSIVE);
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        creature->CastSpell(creature, SPELL_WATER_WINDOW_VISUAL);
                        creature->GetMotionMaster()->MoveSplinePath(i, true, true, 15.0f, false, false, true);
                        creature->m_Events.AddEvent(new AggroEvent(creature), creature->m_Events.CalculateTime(creature->GetSplineDuration()));
                    }

                SummonCount = SUMMON_COUNT;

                if (IsHeroic())
                    DoCast(me, SPELL_WATERSPOUT_SUMMON, true);
                DoCast(me, SPELL_WATERSPOUT, false);
            }
        }

        void UpdateAI(uint32 Diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(Diff);

            if (me->HasUnitState(UNIT_STATE_CASTING) && !waterSpout)
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_GEYSER:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_SUMMON_GEYSER, true, 0, 50.0f);
                    events.ScheduleEvent(EVENT_GEYSER, urand(12000, 13000));
                    break;
                case EVENT_FUNGAL_SPORES:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_FUNGAL_SPORE, false);
                    events.ScheduleEvent(EVENT_FUNGAL_SPORES, urand(12000, 16000));
                    break;
                case EVENT_SHOCK_BLAST:
                    DoCast(me->GetVictim(), SPELL_SHOCK_BLAST);
                    events.ScheduleEvent(EVENT_SHOCK_BLAST, 13000);
                    break;
                case EVENT_WATERSPOUT_END:
                    waterSpout = false;
                    me->RemoveAurasDueToSpell(SPELL_WATERSPOUT);
                    me->RemoveAurasDueToSpell(SPELL_WATERSPOUT_SUMMON);
                    SetOuterGeysers(false);
                    SetCombatMovement(true);
                    if (Unit* victim = me->GetVictim())
                        AttackStart(victim);
                    events.ScheduleEvent(EVENT_FUNGAL_SPORES, urand(9000, 12000));
                    events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(14000, 15000));
                    events.ScheduleEvent(EVENT_GEYSER, urand(6000, 10000));
                    break;
                default:
                    break;
                }
            }

            if (!waterSpout)
            {
                DoMeleeAttackIfReady();
                CheckCurrentArea(Diff);
            }
        }
    };

public:
    boss_lady_nazjar() : CreatureScript("boss_lady_nazjar") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_lady_nazjarAI (creature);
    }
};

class npc_nazjar_geyser : public CreatureScript
{
    enum
    {
        SPELL_KNOCKBACK         = 75700
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            knockbackTimer = 6000;
        }

        void KilledUnit(Unit* victim)
        {
            if (!IsHeroic())
                return;

            if (victim->GetEntry() == NPC_SUMMONED_GUARD || victim->GetEntry() == NPC_SUMMONED_WITCH)
                me->GetInstanceScript()->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_FAITHFUL_CREDIT);
        }

        void UpdateAI(uint32 diff)
        {
            if (!knockbackTimer)
                return;

            if (knockbackTimer <= diff)
            {
                DoCast(me, SPELL_KNOCKBACK, true);
                knockbackTimer = 0;
            } else knockbackTimer -= diff;
        }
    private:
        uint32 knockbackTimer;
    };
public:
    npc_nazjar_geyser() : CreatureScript("npc_nazjar_geyser") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class spell_waterspout_periodic : public SpellScriptLoader
{
    enum
    {
        SPELL_ENTER_VEHICLE         = 90479
    };

    struct spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

        void SpellHitTarget()
        {
            if (Unit* target = GetHitUnit())
                target->CastSpell(GetCaster(), SPELL_ENTER_VEHICLE, true);
        }

        void Register()
        {
            OnHit += SpellHitFn(spell_impl::SpellHitTarget);
        }
    };
public:
    spell_waterspout_periodic() : SpellScriptLoader("spell_waterspout_periodic") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

void AddSC_boss_nazjar()
{
    new boss_lady_nazjar();
    new spell_waterspout_periodic();
    new npc_nazjar_geyser();
}

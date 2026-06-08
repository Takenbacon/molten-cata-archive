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
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "temple_of_ahnqiraj.h"

enum Spells
{
    SPELL_POISON_SHOCK          = 25993,
    SPELL_POISONBOLT_VOLLEY     = 25991,
    SPELL_TOXIN                 = 26575,
    SPELL_VISCIDUS_SLOWED       = 26034,
    SPELL_VISCIDUS_SLOWED_MORE  = 26036,
    SPELL_VISCIDUS_FREEZE       = 25937,
    SPELL_REJOIN_VISCIDUS       = 25896,
    SPELL_VISCIDUS_EXPLODE      = 25938,
    SPELL_VISCIDUS_SUICIDE      = 26003,
    SPELL_VISCIDUS_SHRINKS      = 25893,                   // Removed from client, in world.spell_dbc

    SPELL_MEMBRANE_VISCIDUS     = 25994,                   // damage reduction spell - removed from DBC
    SPELL_VISCIDUS_WEAKNESS     = 25926,                   // aura which procs at damage - should trigger the slow spells - removed from DBC
    SPELL_VISCIDUS_GROWS        = 25897,                   // removed from DBC
    SPELL_SUMMON_GLOBS          = 25885,                   // summons npc 15667 using spells from 25865 to 25884; All spells have target coords - removed from DBC
    SPELL_VISCIDUS_TELEPORT     = 25904,                   // removed from DBC
};

enum Events
{
    EVENT_POISONBOLT_VOLLEY     = 1,
    EVENT_POISON_SHOCK          = 2,
    EVENT_RESET_PHASE           = 3,
    EVENT_MOVE,
    EVENT_INVIS_AND_TP,
    EVENT_INIT_GLOBS
};

enum Phases
{
    PHASE_FROST                 = 1,
    PHASE_MELEE                 = 2,
    PHASE_GLOB                  = 3,
    PHASE_TRANS
};

enum Emotes
{
    EMOTE_SLOW                  = 0,
    EMOTE_FREEZE                = 1,
    EMOTE_FROZEN                = 2,

    EMOTE_CRACK                 = 3,
    EMOTE_SHATTER               = 4,
    EMOTE_EXPLODE               = 5
};

enum HitCounter
{
    HITCOUNTER_SLOW             = 100,
    HITCOUNTER_SLOW_MORE        = 150,
    HITCOUNTER_FREEZE           = 200,

    HITCOUNTER_CRACK            = 35,
    HITCOUNTER_SHATTER          = 70,
    HITCOUNTER_EXPLODE          = 100,
};

static const uint32 aGlobSpells[20] =
{
    25865,
    25866,
    25867,
    25868,
    25869,
    25870,
    25871,
    25872,
    25873,
    25874,
    25875,
    25876,
    25877,
    25878,
    25879,
    25880,
    25881,
    25882,
    25883,
    25884,
};

enum MovePoints
{
    ROOM_CENTER                 = 1
};

Position const ViscidusCoord = { -7992.36f, 908.19f, -52.62f, 1.68f }; /// @todo Visci isn't in room middle
float const RoomRadius = 40.0f; /// @todo Not sure if its correct

class boss_viscidus : public CreatureScript
{
    public:
        boss_viscidus() : CreatureScript("boss_viscidus") { }

        struct boss_viscidusAI : public BossAI
        {
            boss_viscidusAI(Creature* creature) : BossAI(creature, DATA_VISCIDUS) { }

            void Reset() override
            {
                _Reset();
                _hitcounter = 0;
                globsRejoined = 0;
                rejoinCount = 0;
                auraStacks = 0;
                _phase = PHASE_FROST;
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetObjectScale(1.f);

                me->AddAura(SPELL_MEMBRANE_VISCIDUS, me);
            }

            void SummonedCreatureDespawn(Creature* pSummoned) override
            {
                ++rejoinCount;
            }

            void EnterEvadeMode()
            {
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);

                BossAI::EnterEvadeMode();
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    me->SetHealth(1);
                    damage = 0;
                }

                if (_phase != PHASE_MELEE)
                    return;

                ++_hitcounter;

                if (attacker->HasUnitState(UNIT_STATE_MELEE_ATTACKING) && _hitcounter >= HITCOUNTER_EXPLODE)
                {
                    if (me->GetHealthPct() < 5.0f)
                    {
                        attacker->Kill(me);
                        return;
                    }

                    Talk(EMOTE_EXPLODE);
                    events.Reset();
                    events.ScheduleEvent(EVENT_INIT_GLOBS, 2500);
                    events.ScheduleEvent(EVENT_INVIS_AND_TP, 3400);
                    DoCast(me, SPELL_VISCIDUS_EXPLODE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->Clear(false);
                    me->GetMotionMaster()->MoveIdle();
                    _phase = PHASE_TRANS;
                    me->SetStandState(UNIT_STAND_STATE_DEAD);
                    me->RemoveAura(SPELL_TOXIN);
                    me->RemoveAura(SPELL_VISCIDUS_FREEZE);

                    auraStacks = 20;
                }
                else if (_hitcounter == HITCOUNTER_SHATTER)
                    Talk(EMOTE_SHATTER);
                else if (_hitcounter == HITCOUNTER_CRACK)
                    Talk(EMOTE_CRACK);
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                if ((spell->GetSchoolMask() & SPELL_SCHOOL_MASK_FROST) && _phase == PHASE_FROST)
                {
                    ++_hitcounter;

                    if (_hitcounter >= HITCOUNTER_FREEZE)
                    {
                        _hitcounter = 0;
                        Talk(EMOTE_FROZEN);
                        _phase = PHASE_MELEE;
                        DoCast(me, SPELL_VISCIDUS_FREEZE);
                        me->RemoveAura(SPELL_VISCIDUS_SLOWED_MORE);
                        events.ScheduleEvent(EVENT_RESET_PHASE, 15000);
                    }
                    else if (_hitcounter >= HITCOUNTER_SLOW_MORE && !me->HasAura(SPELL_VISCIDUS_SLOWED_MORE))
                    {
                        Talk(EMOTE_FREEZE);
                        me->RemoveAura(SPELL_VISCIDUS_SLOWED);
                        DoCast(me, SPELL_VISCIDUS_SLOWED_MORE);
                    }
                    else if (_hitcounter >= HITCOUNTER_SLOW && !me->HasAura(SPELL_VISCIDUS_SLOWED) && !me->HasAura(SPELL_VISCIDUS_SLOWED_MORE))
                    {
                        Talk(EMOTE_SLOW);
                        DoCast(me, SPELL_VISCIDUS_SLOWED);
                    }
                }
                else if (_phase == PHASE_MELEE && spell->GetSchoolMask() & SPELL_SCHOOL_MASK_NORMAL && (spell->DmgClass == SPELL_DAMAGE_CLASS_MELEE || spell->DmgClass == SPELL_DAMAGE_CLASS_RANGED))
                {
                    ++_hitcounter;

                if (_hitcounter == HITCOUNTER_SHATTER)
                    Talk(EMOTE_SHATTER);
                else if (_hitcounter == HITCOUNTER_CRACK)
                    Talk(EMOTE_CRACK);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.Reset();
                InitSpells();
            }

            void InitSpells()
            {
                DoCast(me, SPELL_TOXIN);
                events.ScheduleEvent(EVENT_POISONBOLT_VOLLEY, urand(10000, 15000));
                events.ScheduleEvent(EVENT_POISON_SHOCK, urand(7000, 12000));

                if (!me->HasAura(SPELL_MEMBRANE_VISCIDUS))
                    me->AddAura(SPELL_MEMBRANE_VISCIDUS, me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                DoCast(me, SPELL_VISCIDUS_SUICIDE);
                summons.DespawnAll();
            }

            bool IsTimeForVisibility() const
            {
                if (Aura* pAura = me->GetAura(SPELL_VISCIDUS_SHRINKS))
                {
                    return auraStacks == globsRejoined - 1;                    
                }

                return true;
            }

            void ModAuraStacks(int32 integer)
            {
                auraStacks += integer;
                me->SetObjectScale(1.f - (0.05f * auraStacks));
                ++rejoinCount;
            }

            void InitGlobes()
            {
                uint32 globSpells[20];
                std::copy(std::begin(aGlobSpells), std::end(aGlobSpells), globSpells);

                std::random_shuffle(std::begin(globSpells), std::end(globSpells));

                uint8 NumGlobes = std::max((uint32)1, (uint32)me->GetHealthPct() / 5);
                globsRejoined = NumGlobes;

                TC_LOG_ERROR("scripts", "globsRejoined %u, auraStacks %u", globsRejoined, auraStacks);
                for (uint8 i = 0; i < NumGlobes; ++i)
                {
                    DoCast(me, globSpells[i], true);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (_phase == PHASE_GLOB && rejoinCount >= globsRejoined)
                {
                    DoResetThreat();

                    _hitcounter = 0;
                    globsRejoined = 0;
                    rejoinCount = 0;
                    _phase = PHASE_FROST;
                    events.Reset();
                    InitSpells();
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);

                    if (Unit* pVictim = me->GetVictim())
                        me->GetMotionMaster()->MoveChase(pVictim);
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INIT_GLOBS:
                            InitGlobes();
                            break;
                        case EVENT_INVIS_AND_TP:
                            me->SetVisible(false);
                            me->NearTeleportTo(ViscidusCoord.GetPositionX(), ViscidusCoord.GetPositionY(), ViscidusCoord.GetPositionZ(), ViscidusCoord.GetOrientation());
                            me->SetObjectScale(0.05f);

                            _phase = PHASE_GLOB;
                            break;
                        case EVENT_POISONBOLT_VOLLEY:
                            DoCast(me, SPELL_POISONBOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_POISONBOLT_VOLLEY, urand(10000, 15000));
                            break;
                        case EVENT_POISON_SHOCK:
                            DoCast(me, SPELL_POISON_SHOCK);
                            events.ScheduleEvent(EVENT_POISON_SHOCK, urand(7000, 12000));
                            break;
                        case EVENT_RESET_PHASE:
                            _hitcounter = 0;
                            _phase = PHASE_FROST;
                            break;
                        default:
                            break;
                    }
                }

                if (_phase != PHASE_GLOB)
                    DoMeleeAttackIfReady();
            }

        private:
            uint8 _hitcounter;
            uint8 globsRejoined;
            uint8 rejoinCount;
            uint8 auraStacks;
            Phases _phase;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_viscidusAI(creature);
        }
};

class npc_glob_of_viscidus : public CreatureScript
{
    public:
        npc_glob_of_viscidus() : CreatureScript("boss_glob_of_viscidus") { }

        struct npc_glob_of_viscidusAI : public ScriptedAI
        {
            npc_glob_of_viscidusAI(Creature* creature) : ScriptedAI(creature)
            {
                events.ScheduleEvent(EVENT_MOVE, 1400);
                me->SetReactState(REACT_PASSIVE);
            }

            EventMap events;

            void JustDied(Unit* /*killer*/) override
            {
                InstanceScript* Instance = me->GetInstanceScript();

                if (Creature* Viscidus = me->GetMap()->GetCreature(Instance->GetGuidData(DATA_VISCIDUS)))
                {
                    if (BossAI* ViscidusAI = dynamic_cast<BossAI*>(Viscidus->GetAI()))
                        ViscidusAI->SummonedCreatureDespawn(me);

                    Viscidus->SetHealth(std::max((uint32)Viscidus->GetHealth() - Viscidus->GetMaxHealth() / 20, (uint32)1));

                }
            }

            
            void MovementInform(uint32 type, uint32 id) override
            {
                if (id == ROOM_CENTER)
                {
                    events.Reset();
                    me->StopMoving();

                    if (Creature* pViscidus = GetClosestCreatureWithEntry(me, NPC_VISCIDUS, 100.f))
                    {
                        if (boss_viscidus::boss_viscidusAI* pAI = dynamic_cast<boss_viscidus::boss_viscidusAI*>(pViscidus->AI()))
                        {
                            pAI->ModAuraStacks(-1);
                            if (pAI->IsTimeForVisibility())
                            {
                                pViscidus->SetStandState(UNIT_STAND_STATE_STAND);
                                pViscidus->SetVisible(true);
                            }
                        }
                        me->DisappearAndDie();
                    }
                }
            }
            

            void UpdateAI(uint32 uiDiff) override
            {
                events.Update(uiDiff);

                switch (events.ExecuteEvent())
                {
                case EVENT_MOVE:
                    DoZoneInCombat(me, 100.f);

                    if (!me->isMoving())
                        me->GetMotionMaster()->MovePoint(ROOM_CENTER, ViscidusCoord);

                    /*if (me->GetDistance(ViscidusCoord) < 8.f)
                    {
                        if (Creature* pViscidus = GetClosestCreatureWithEntry(me, NPC_VISCIDUS, 100.f))
                        {
                            if (boss_viscidus::boss_viscidusAI* pAI = dynamic_cast<boss_viscidus::boss_viscidusAI*>(pViscidus->AI()))
                            {
                                pAI->ModAuraStacks(-1);
                                if (pAI->IsTimeForVisibility())
                                {
                                    pViscidus->SetStandState(UNIT_STAND_STATE_STAND);
                                    pViscidus->SetVisible(true);
                                }
                            }
                            me->DisappearAndDie();
                        }
                    }
                    */
                    //me->SetSpeed(MOVE_WALK, me->GetSpeed(MOVE_WALK) * 1.1f, true);
                    //me->SetSpeed(MOVE_RUN, me->GetSpeed(MOVE_RUN) * 1.1f, true);
                    events.ScheduleEvent(EVENT_MOVE, 500);
                    break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_glob_of_viscidusAI>(creature);
        }
};

// Rejoin Viscidus 25896
class spell_rejoin_viscidus : public SpellScriptLoader
{
public:
    spell_rejoin_viscidus() : SpellScriptLoader("spell_rejoin_viscidus") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex /*effIdx*/)
        {
            if (Creature* pCreature = GetHitCreature())
            {
                if (boss_viscidus::boss_viscidusAI* pAI = dynamic_cast<boss_viscidus::boss_viscidusAI*>(pCreature->AI()))
                {
                    pAI->ModAuraStacks(-1);
                    if (pAI->IsTimeForVisibility())
                        pCreature->SetVisible(true);
                }

                if (Creature* pCaster = GetCreatureCaster())
                {
                    pCaster->DisappearAndDie();
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };
    
    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_viscidus()
{
    new boss_viscidus();
    new npc_glob_of_viscidus();
    new spell_rejoin_viscidus();
}

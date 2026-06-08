/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptedCreature.h"
#include "blood_furnace.h"

enum Kelidan
{
    SAY_WAKE                    = 0,
    SAY_ADD_AGGRO               = 1,
    SAY_KILL                    = 2,
    SAY_NOVA                    = 3,
    SAY_DIE                     = 4,

    SPELL_EVOCATION             = 30935,
    SPELL_CHANNELING            = 39123,

    SPELL_CORRUPTION            = 30938,
    SPELL_BURNING_NOVA          = 30940,
    SPELL_FIRE_NOVA             = 33132,
    H_SPELL_FIRE_NOVA           = 37371,
    SPELL_SHADOW_BOLT_VOLLEY    = 28599,
    H_SPELL_SHADOW_BOLT_VOLLEY  = 40070,
    SPELL_VORTEX                = 37370,

    EVENT_SHADOW_BOLT_VOLLEY    = 1,
    EVENT_CORRUPTION            = 2,
    EVENT_BURNING_NOVA          = 3,
    EVENT_FIRE_NOVA             = 4,

    ENTRY_KELIDAN               = 17377,
    ENTRY_CHANNELER             = 17653
};

Position const ShadowmoonChannelers[5]=
{
    {302.0f, -87.0f, -24.4f, 0.157f},
    {321.0f, -63.5f, -24.6f, 4.887f},
    {346.0f, -74.5f, -24.6f, 3.595f},
    {344.0f, -103.5f, -24.5f, 2.356f},
    {316.0f, -109.0f, -24.6f, 1.257f}
};

class boss_kelidan_the_breaker : public CreatureScript
{
    public:
        boss_kelidan_the_breaker() : CreatureScript("boss_kelidan_the_breaker") { }

        struct boss_kelidan_the_breakerAI : public BossAI
        {
            boss_kelidan_the_breakerAI(Creature* creature) : BossAI(creature, DATA_KELIDAN_THE_BREAKER) { }

            GuidVector Channelers;

            void JustSummoned(Creature* /*summon*/) override { }

            void Reset() override
            {
                DoCast(me, SPELL_EVOCATION);

                _Reset();
                RespawnChannelers();

                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, 1000);
                events.ScheduleEvent(EVENT_CORRUPTION, 5000);
                events.ScheduleEvent(EVENT_BURNING_NOVA, 15000);

                Talk(SAY_WAKE);

                if (me->IsNonMeleeSpellCasted(false))
                    me->InterruptNonMeleeSpells(true);

                _EnterCombat();
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                if (rand32() % 2)
                    return;

                Talk(SAY_KILL);
            }

            void ChannelerEngaged(Unit* who)
            {
                if (instance->GetBossState(DATA_KELIDAN_THE_BREAKER) != NOT_STARTED)
                    return;

                instance->SetBossState(DATA_KELIDAN_THE_BREAKER, IN_PROGRESS);

                Talk(SAY_ADD_AGGRO);

                for (auto& i : Channelers)
                {
                    Creature* channeler = ObjectAccessor::GetCreature(*me, i);
                    if (who && channeler && !channeler->IsInCombat())
                        channeler->AI()->AttackStart(who);
                }
            }

            void ChannelerDied(Unit* killer)
            {
                for (auto& i : Channelers)
                {
                    Creature* channeler = ObjectAccessor::GetCreature(*me, i);
                    if (channeler && channeler->IsAlive())
                        return;
                }

                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
                
                if (killer)
                    AttackStart(killer);
            }

            void RespawnChannelers()
            {
                for (auto& i : Channelers)
                {
                    if (Creature* channeler = ObjectAccessor::GetCreature(*me, i))
                        channeler->DespawnOrUnsummon();
                }

                Channelers.clear();

                for (uint8 i = 0; i < 5; i++)
                {
                    if (Creature* channeler = me->SummonCreature(ENTRY_CHANNELER, ShadowmoonChannelers[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 300000))
                        Channelers.push_back(channeler->GetGUID());
                }

                uint8 j = 0;
                for (auto& i : Channelers)
                {                    
                    if (Creature* channeler = ObjectAccessor::GetCreature(*me, i))
                        if (Creature* altChanneler = ObjectAccessor::GetCreature(*me, Channelers[(j + 2) % 5]))
                            channeler->CastSpell(altChanneler, SPELL_CHANNELING);

                    j++;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DIE);
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_SHADOW_BOLT_VOLLEY:
                            DoCast(IsHeroic() ? H_SPELL_SHADOW_BOLT_VOLLEY : SPELL_SHADOW_BOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(5000, 12000));
                            break;
                        case EVENT_CORRUPTION:
                            DoCast(SPELL_CORRUPTION);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(15000, 35000));
                            break;
                        case EVENT_BURNING_NOVA:
                            Talk(SAY_NOVA);
                            if (IsHeroic()) DoCast(SPELL_VORTEX);
                            DoCast(me, SPELL_BURNING_NOVA, true);
                            events.ScheduleEvent(EVENT_FIRE_NOVA, 5100);
                            events.ScheduleEvent(EVENT_BURNING_NOVA, urand(20000, 30000));
                            break;
                        case EVENT_FIRE_NOVA:
                            DoCast(IsHeroic() ? H_SPELL_FIRE_NOVA : SPELL_FIRE_NOVA);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetBloodFurnaceAI<boss_kelidan_the_breakerAI>(creature);
        }
};

/*######
## npc_shadowmoon_channeler
######*/

enum Shadowmoon
{
    SPELL_SHADOW_BOLT       = 12739,
    H_SPELL_SHADOW_BOLT     = 15472,

    SPELL_MARK_OF_SHADOW    = 30937
};

class npc_shadowmoon_channeler : public CreatureScript
{
    public:
        npc_shadowmoon_channeler() : CreatureScript("npc_shadowmoon_channeler") { }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            uint32 ShadowBolt_Timer;
            uint32 MarkOfShadow_Timer;

            void Reset() override
            {
                ShadowBolt_Timer = 1000 + rand32() % 1000;
                MarkOfShadow_Timer = 5000 + rand32() % 2000;
            }

            void JustReachedHome() override
            {
                if (Creature* Kelidan = me->FindNearestCreature(ENTRY_KELIDAN, 100.0f))
                    ENSURE_AI(boss_kelidan_the_breaker::boss_kelidan_the_breakerAI, Kelidan->AI())->Reset();
            }

            void EnterCombat(Unit* who) override
            {
                if (Creature* Kelidan = me->FindNearestCreature(ENTRY_KELIDAN, 100.0f))
                    ENSURE_AI(boss_kelidan_the_breaker::boss_kelidan_the_breakerAI, Kelidan->AI())->ChannelerEngaged(who);

                if (me->IsNonMeleeSpellCasted(false))
                    me->InterruptNonMeleeSpells(true);
            }

            void JustDied(Unit* killer) override
            {
                if (Creature* Kelidan = me->FindNearestCreature(ENTRY_KELIDAN, 100.0f))
                    ENSURE_AI(boss_kelidan_the_breaker::boss_kelidan_the_breakerAI, Kelidan->AI())->ChannelerDied(killer);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (MarkOfShadow_Timer <= diff)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                        DoCast(target, SPELL_MARK_OF_SHADOW);
                    MarkOfShadow_Timer = 15000 + rand32() % 5000;
                }
                else
                    MarkOfShadow_Timer -=diff;

                if (ShadowBolt_Timer <= diff)
                {
                    DoCastVictim(IsHeroic() ? H_SPELL_SHADOW_BOLT : SPELL_SHADOW_BOLT);
                    ShadowBolt_Timer = 5000 + rand32() % 1000;
                }
                else
                    ShadowBolt_Timer -=diff;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetBloodFurnaceAI<creature_script_impl>(creature);
        }
};

enum Magtheridon
{
    SPELL_SHADOW_CAGE       = 30205,
    SPELL_SHADOW_GRASP_C    = 30207,

    SAY_RANDOM              = 0
};

class npc_bfurnace_magtheridon : public CreatureScript
{
public:
    npc_bfurnace_magtheridon() : CreatureScript("npc_bfurnace_magtheridon") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        uint32 RandChat_Timer;

        void InitializeAI() override
        {
            RandChat_Timer = 90000;
            DoCast(me, SPELL_SHADOW_CAGE, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (RandChat_Timer <= diff)
            {
                Talk(SAY_RANDOM);
                RandChat_Timer = 90000;
            }
            else RandChat_Timer -= diff;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetBloodFurnaceAI<creature_script_impl>(creature);
    }
};

class npc_bfurnace_hellfire_channelers : public CreatureScript
{
public:
    npc_bfurnace_hellfire_channelers() : CreatureScript("npc_bfurnace_hellfire_channelers") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            DoCast(me, SPELL_SHADOW_GRASP_C, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetBloodFurnaceAI<creature_script_impl>(creature);
    }
};

class npc_bfurnace_speed_trig : public CreatureScript
{
public:
    npc_bfurnace_speed_trig() : CreatureScript("npc_bfurnace_speed_trig") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) 
        {
            me->SetVisible(false);
        }
        
        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDist(who, 10.0f) && !who->HasAura(32720))
                me->AddAura(32720, who);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetBloodFurnaceAI<creature_script_impl>(creature);
    }
};

void AddSC_boss_kelidan_the_breaker()
{
    new boss_kelidan_the_breaker();
    new npc_shadowmoon_channeler();
    new npc_bfurnace_magtheridon();
    new npc_bfurnace_hellfire_channelers();
    new npc_bfurnace_speed_trig();
}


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
#include "magtheridons_lair.h"

enum Creatures
{
    NPC_MAGTHERIDON            = 17257,
    NPC_ROOM                   = 17516,
    NPC_CHANNELLER             = 17256,
    NPC_ABYSSAL                = 17454,
};

enum Channeler
{
    SPELL_SHADOW_CAGE_C         = 30205,
    SPELL_SHADOW_GRASP_C        = 30207,
    SPELL_SHADOW_BOLT_VOLLEY    = 30510,
    SPELL_DARK_MENDING          = 30528,
    SPELL_FEAR                  = 30530,
    SPELL_BURNING_ABYSSAL       = 30511,
    SPELL_SOUL_TRANSFER         = 30531,
    SPELL_FIRE_BLAST            = 37110,

    EVENT_SHADOWBOLT_VOLLEY     = 1,
    EVENT_DARKMENDING           = 2,
    EVENT_FEAR                  = 3,
    EVENT_INFERNAL              = 4
};

enum Magtheridon
{
    SAY_TAUNT                  = 0,
    SAY_AGGRO                  = 1,
    SAY_DRAINED                = 2,
    SAY_FREED                  = 3,
    SAY_PLAYER_KILLED          = 4,
    SAY_PHASE3                 = 5,
    SAY_DEATH                  = 6,
    EMOTE_BEGIN                = 7,

    SPELL_BLASTNOVA            = 30616,
    SPELL_CLEAVE               = 30619,
    SPELL_QUAKE_TRIGGER        = 30657,
    SPELL_QUAKE_KNOCKBACK      = 30571,
    ENTRY_QUAKE_TRIGGER        = 21252,
    SPELL_BLAZE_TARGET         = 30541,
    SPELL_BLAZE_TRAP           = 30542,
    SPELL_DEBRIS_KNOCKDOWN     = 36449,
    SPELL_DEBRIS_VISUAL        = 30632,
    SPELL_DEBRIS_DAMAGE        = 30631,
    SPELL_CAMERA_SHAKE         = 36455,
    SPELL_BERSERK              = 27680,

    EVENT_BLASTNOVA            = 1,
    EVENT_CLEAVE               = 2,
    EVENT_QUAKE                = 3,
    EVENT_BLAZE                = 4,
    EVENT_DEBRIS               = 5,
    EVENT_BERSERK              = 6,
    EVENT_CHAT                 = 7
};

enum Cube
{
    // Manticron Cube
    SPELL_SHADOW_CAGE          = 30168,
    SPELL_SHADOW_GRASP         = 30410,
    SPELL_SHADOW_GRASP_VISUAL  = 30166,
    SPELL_MIND_EXHAUSTION      = 44032  //Cast by the cubes when channeling ends
};

//count of clickers needed to interrupt blast nova
#define CLICKERS_COUNT              5

typedef std::map<ObjectGuid, ObjectGuid> CubeMap;

class npc_abyssal : public CreatureScript
{
public:

    npc_abyssal() : CreatureScript("npc_abyssal") { }

    struct npc_abyssalAI : public ScriptedAI
    {
        npc_abyssalAI(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI()
        {
            trigger = 0;
            Despawn_Timer = 60000;

            Reset();
        }

        uint32 FireBlast_Timer;
        uint32 Despawn_Timer;
        uint32 trigger;

        void Reset() override
        {
            FireBlast_Timer = 6000;
        }

        void SpellHit(Unit*, const SpellInfo* spell) override
        {
            if (trigger == 2 && spell->Id == SPELL_BLAZE_TARGET)
            {
                DoCast(me, SPELL_BLAZE_TRAP, true);
                me->SetVisible(false);
                Despawn_Timer = 130000;
            }
        }

        void SetTrigger(uint32 _trigger)
        {
            trigger = _trigger;
            me->SetDisplayId(11686);
            if (trigger == 1) //debris
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                DoCast(me, SPELL_DEBRIS_VISUAL, true);
                FireBlast_Timer = 5000;
                Despawn_Timer = 10000;
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            DoZoneInCombat();
        }

        void AttackStart(Unit* who) override
        {
            if (!trigger)
                ScriptedAI::AttackStart(who);
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!trigger)
                ScriptedAI::MoveInLineOfSight(who);
        }

        void UpdateAI(uint32 diff) override
        {
            if (trigger)
            {
                if (trigger == 1)
                {
                    if (FireBlast_Timer <= diff)
                    {
                        DoCast(me, SPELL_DEBRIS_DAMAGE, true);
                        trigger = 3;
                    }
                    else FireBlast_Timer -= diff;
                }
                return;
            }

            if (Despawn_Timer <= diff)
            {
                me->DespawnOrUnsummon();
            }
            else Despawn_Timer -= diff;

            if (!UpdateVictim())
                return;

            if (FireBlast_Timer <= diff)
            {
                DoCastVictim(SPELL_FIRE_BLAST);
                FireBlast_Timer = 5000 + rand32() % 10000;
            }
            else FireBlast_Timer -= diff;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_abyssalAI(creature);
    }
};

class boss_magtheridon : public CreatureScript
{
    public:

        boss_magtheridon() : CreatureScript("boss_magtheridon") {}

        struct boss_magtheridonAI : public BossAI
        {
            boss_magtheridonAI(Creature* creature) : BossAI(creature, DATA_MAGTHERIDON) { }

            CubeMap Cube;
            EventMap events;

            uint32 RandChat_Timer;

            bool Phase3;
            bool NeedCheckCube;

            void DoAction(int32 param) override
            {
                if (param == ACTION_START_TIMER)
                {
                    Talk(EMOTE_BEGIN);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREED), me->m_Events.CalculateTime(120000));
                }
                else if (param == ACTION_FREED)
                {
                    me->ClearUnitState(UNIT_STATE_STUNNED);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);

                    if (Unit* target = me->SelectNearestTarget(100.0f))
                        AttackStart(target);
                }
            }

            void Reset() override
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->AddUnitState(UNIT_STATE_STUNNED);

                RandChat_Timer = 90000;
                Phase3 = false;
                NeedCheckCube = false;
                DoCast(me, SPELL_SHADOW_CAGE_C, true);
                instance->SetData(DATA_COLLAPSE, NOT_STARTED);
                instance->SetData(DATA_MAGTHERIDON_EVENT, NOT_STARTED);
                _Reset();
            }

            void SetClicker(ObjectGuid cubeGUID, ObjectGuid clickerGUID)
            {
                // to avoid multiclicks from 1 cube
                if (ObjectGuid guid = Cube[cubeGUID])
                    DebuffClicker(ObjectAccessor::GetUnit(*me, guid));

                Cube[cubeGUID] = clickerGUID;
                NeedCheckCube = true;
            }

            void DispelQuake()
            {
                std::list<Creature*> quakeTriggers;
                me->GetCreatureListWithEntryInGrid(quakeTriggers, ENTRY_QUAKE_TRIGGER, 200.0f);
                if (!quakeTriggers.empty())
                {
                    for (auto& trig : quakeTriggers)
                        trig->DespawnOrUnsummon();
                }
            }

            void DebuffClicker(Unit* clicker)
            {
                if (!clicker || !clicker->IsAlive())
                    return;

                clicker->RemoveAurasDueToSpell(SPELL_SHADOW_GRASP); // cannot interrupt triggered spells
                clicker->InterruptNonMeleeSpells(false);
                clicker->CastSpell(clicker, SPELL_MIND_EXHAUSTION, true);
            }

            void NeedCheckCubeStatus()
            {
                uint32 ClickerNum = 0;
                // Checking if every clicker still has the Shadow Grasp aura
                // if not - apply mind exhaustion and delete from clickers' map
                for (CubeMap::iterator i = Cube.begin(); i != Cube.end(); ++i)
                {
                    Unit* clicker = ObjectAccessor::GetUnit(*me, (*i).second);
                    if (!clicker || !clicker->HasAura(SPELL_SHADOW_GRASP))
                    {
                        DebuffClicker(clicker);
                        (*i).second.Clear();
                    }
                    else
                        ++ClickerNum;
                }
                // If there's a total of 5 clickers, apply Shadow Cage and stop Blast Nova cast
                if (ClickerNum >= CLICKERS_COUNT && !me->HasAura(SPELL_SHADOW_CAGE))
                {
                    Talk(SAY_DRAINED);
                    DoCast(me, SPELL_SHADOW_CAGE, true);
                    me->InterruptNonMeleeSpells(false, SPELL_BLASTNOVA);
                }
                // If not, remove the Shadow Cage Aura
                else if (ClickerNum < CLICKERS_COUNT && me->HasAura(SPELL_SHADOW_CAGE))
                {
                    Talk(SAY_FREED);
                    me->RemoveAurasDueToSpell(SPELL_SHADOW_CAGE);
                }

                if (!ClickerNum)
                    NeedCheckCube = false;
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(SAY_PLAYER_KILLED);
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_DEATH);
                instance->SetData(DATA_MAGTHERIDON_EVENT, DONE);
                _JustDied();
            }

            void AttackStart(Unit* who) override
            {
                if (me->HasUnitState(UNIT_STATE_STUNNED))
                    return;

                ScriptedAI::AttackStart(who);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_BERSERK, 1320000);
                events.ScheduleEvent(EVENT_QUAKE, 40000);
                events.ScheduleEvent(EVENT_BLAZE, urand(10000, 30000));
                events.ScheduleEvent(EVENT_BLASTNOVA, 60000);

                Talk(SAY_AGGRO);
                instance->SetData(DATA_MAGTHERIDON_EVENT, IN_PROGRESS);
                _EnterCombat();
           }

            void UpdateAI(uint32 diff) override
            {
                if (!me->IsInCombat())
                {
                    if (RandChat_Timer <= diff)
                    {
                        Talk(SAY_TAUNT);
                        RandChat_Timer = 90000;
                    }
                    else
                        RandChat_Timer -= diff;
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (NeedCheckCube)
                    NeedCheckCubeStatus();

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!Phase3 && HealthBelowPct(30) && !me->HasUnitState(UNIT_STATE_STUNNED))
                {
                    Phase3 = true;
                     
                    Talk(SAY_PHASE3);

                    DoCast(SPELL_CAMERA_SHAKE);
                    DoCast(SPELL_DEBRIS_KNOCKDOWN);

                    events.ScheduleEvent(EVENT_DEBRIS, 10000);

                    instance->SetData(DATA_COLLAPSE, IN_PROGRESS);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            events.ScheduleEvent(EVENT_BERSERK, 60000);
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, 10000);
                            break;
                        case EVENT_BLASTNOVA:
                            DispelQuake();
                            DoCast(SPELL_BLASTNOVA);
                            events.ScheduleEvent(EVENT_BLASTNOVA, 60000);
                            break;
                        case EVENT_QUAKE:
                            {
                                for (uint8 i = 0; i < 30; i++)
                                    me->SummonCreature(ENTRY_QUAKE_TRIGGER, me->GetRandomNearPosition(100.0f), TEMPSUMMON_TIMED_DESPAWN, 2000);
                            }
                            DoCast(SPELL_QUAKE_TRIGGER);
                            events.ScheduleEvent(EVENT_QUAKE, 50000);
                            break;
                        case EVENT_BLAZE:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            {
                                if (Creature* summon = me->SummonCreature(NPC_ABYSSAL, target->GetPosition(), TEMPSUMMON_CORPSE_DESPAWN))
                                {
                                    ENSURE_AI(npc_abyssal::npc_abyssalAI, summon->AI())->SetTrigger(2);
                                    DoCast(summon, SPELL_BLAZE_TARGET);
                                    summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                }
                            }
                            events.ScheduleEvent(EVENT_BLAZE, urand(20000, 40000));
                            break;
                        case EVENT_DEBRIS:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            {
                                float x, y, z;
                                target->GetPosition(x, y, z);
                                if (Creature* summon = me->SummonCreature(NPC_ABYSSAL, x, y, z, 0, TEMPSUMMON_CORPSE_DESPAWN, 0)) 
                                    ENSURE_AI(npc_abyssal::npc_abyssalAI, summon->AI())->SetTrigger(1);
                            }
                            events.ScheduleEvent(EVENT_DEBRIS, 10000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_magtheridonAI>(creature);
        }
};

class npc_hellfire_channeler : public CreatureScript
{
    public:

        npc_hellfire_channeler() : CreatureScript("npc_hellfire_channeler") { }

        struct npc_hellfire_channelerAI : public ScriptedAI
        {
            npc_hellfire_channelerAI(Creature* creature) : ScriptedAI(creature)
            {
                instance = creature->GetInstanceScript();
            }

            InstanceScript* instance;
            EventMap events;

            void JustRespawned()
            {
                JustReachedHome();
            }

            void Reset() override
            {
                me->SetReactState(REACT_DEFENSIVE);
            }

            void JustReachedHome() override
            {
                instance->SetData(DATA_CHANNELER_EVENT, NOT_STARTED);
                DoCast(me, SPELL_SHADOW_GRASP_C, true);
            }

            void JustSummoned(Creature* summon) override
            {
                summon->AI()->AttackStart(me->GetVictim());
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, urand(8000, 10000));
                events.ScheduleEvent(EVENT_DARKMENDING, 10000);
                events.ScheduleEvent(EVENT_FEAR, urand(15000, 20000));
                events.ScheduleEvent(EVENT_INFERNAL, urand(10000, 50000));

                instance->SetData(DATA_CHANNELER_EVENT, IN_PROGRESS);
                me->InterruptNonMeleeSpells(false);
                DoZoneInCombat();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                    DoCast(me, SPELL_SOUL_TRANSFER, true);
            }

            void JustDied(Unit* /*killer*/) override
            {
                instance->SetData(DATA_CHANNELER_EVENT, DONE);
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
                    case EVENT_SHADOWBOLT_VOLLEY:
                        DoCast(SPELL_SHADOW_BOLT_VOLLEY);
                        events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, urand(10000, 20000));
                        break;
                    case EVENT_DARKMENDING:
                        if (HealthBelowPct(50))
                            DoCast(me, SPELL_DARK_MENDING);
                        events.ScheduleEvent(EVENT_DARKMENDING, urand(10000, 20000));
                        break;
                    case EVENT_FEAR:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                            DoCast(target, SPELL_FEAR);
                        events.ScheduleEvent(EVENT_FEAR, urand(25000, 40000));
                        break;
                    case EVENT_INFERNAL:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            DoCast(target, SPELL_BURNING_ABYSSAL);
                        events.ScheduleEvent(EVENT_FEAR, urand(30000, 40000));
                        break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_hellfire_channelerAI>(creature);
        }
};

//Manticron Cube
class go_manticron_cube : public GameObjectScript
{
public:
    go_manticron_cube() : GameObjectScript("go_manticron_cube") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        InstanceScript* instance = go->GetInstanceScript();

        if (!instance)
            return true;
        
        if (instance->GetData(DATA_MAGTHERIDON_EVENT) != IN_PROGRESS)
            return true;

        Creature* Magtheridon = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_MAGTHERIDON));

        if (!Magtheridon || !Magtheridon->IsAlive())
            return true;

        // if exhausted or already channeling return
        if (player->HasAura(SPELL_MIND_EXHAUSTION) || player->HasAura(SPELL_SHADOW_GRASP))
            return true;

        player->InterruptNonMeleeSpells(false);
        player->CastSpell(Magtheridon, SPELL_SHADOW_GRASP_VISUAL, true);
        player->CastSpell(Magtheridon, SPELL_SHADOW_GRASP, true);
        ENSURE_AI(boss_magtheridon::boss_magtheridonAI, Magtheridon->AI())->SetClicker(go->GetGUID(), player->GetGUID());
        return true;
    }
};

class spell_magtheridon_quake : public SpellScriptLoader
{
public:
    spell_magtheridon_quake() : SpellScriptLoader("spell_magtheridon_quake") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleDummy(SpellEffIndex effIndex)
        {
            Unit* caster = GetCaster();
            
            if (!caster)
                return;

            std::list<Player*> playersList;
            caster->GetPlayerListInGrid(playersList, 15.0f);
            if (!playersList.empty())
                for (auto& player : playersList)
                    player->KnockbackFrom(caster->GetPositionX(), caster->GetPositionY(), 10.0f, urand(66, 84) * 0.1f);

            caster->SummonCreature(ENTRY_QUAKE_TRIGGER, caster->GetRandomNearPosition(10), TEMPSUMMON_TIMED_DESPAWN, 2000);
        };

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_magtheridon()
{
    new npc_abyssal();
    new boss_magtheridon();
    new npc_hellfire_channeler();
    new go_manticron_cube();
    new spell_magtheridon_quake();
}


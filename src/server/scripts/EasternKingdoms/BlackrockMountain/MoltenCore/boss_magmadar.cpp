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

/* ScriptData
SDName: Boss_Magmadar
SD%Complete: 75
SDComment: Conflag on ground nyi
SDCategory: Molten Core
EndScriptData */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "molten_core.h"

enum Texts
{
    EMOTE_FRENZY        = 0
};

enum Spells
{
    SPELL_FRENZY        = 19451,
    SPELL_MAGMA_SPIT    = 19449,
    SPELL_PANIC         = 19408,
    SPELL_LAVA_BOMB     = 19411
};

enum Events
{
    EVENT_FRENZY        = 1,
    EVENT_PANIC         = 2,
    EVENT_LAVA_BOMB     = 3
};

class boss_magmadar : public CreatureScript
{
    public:
        boss_magmadar() : CreatureScript("boss_magmadar") { }

        struct boss_magmadarAI : public BossAI
        {
            boss_magmadarAI(Creature* creature) : BossAI(creature, BOSS_MAGMADAR)
            {
            }

            void Reset() override
            {
                BossAI::Reset();
                DoCast(me, SPELL_MAGMA_SPIT, true);
            }

            void EnterCombat(Unit* victim) override
            {
                BossAI::EnterCombat(victim);
                events.ScheduleEvent(EVENT_FRENZY, 30000);
                events.ScheduleEvent(EVENT_PANIC, 20000);
                events.ScheduleEvent(EVENT_LAVA_BOMB, 12000);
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
                        case EVENT_FRENZY:
                            Talk(EMOTE_FRENZY);
                            DoCast(me, SPELL_FRENZY);
                            events.ScheduleEvent(EVENT_FRENZY, 15000);
                            break;
                        case EVENT_PANIC:
                            DoCastVictim(SPELL_PANIC);
                            events.ScheduleEvent(EVENT_PANIC, 35000);
                            break;
                        case EVENT_LAVA_BOMB:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100.0f, true))
                                DoCast(target, SPELL_LAVA_BOMB);
                            events.ScheduleEvent(EVENT_LAVA_BOMB, 12000);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_magmadarAI(creature);
        }
};

// Core Hound Packs' Mechanics

enum HoundSpells
{
    SPELL_SERRATED_BITE         = 19771,
    SPELL_FEIGN_DEATH           = 31261
};

enum HoundEvents
{
    EVENT_CHECK_PACK_DEATH      = 1,
    EVENT_RESURRECT_TIMER       = 2,
    EVENT_SERRATED_BITE         = 3
};

class npc_magmadar_core_hound : public CreatureScript
{
public:
    npc_magmadar_core_hound() : CreatureScript("npc_magmadar_core_hound") { }

    struct npc_magmadar_core_houndAI : public ScriptedAI
    {
        npc_magmadar_core_houndAI(Creature* creature) : ScriptedAI(creature)
        {
            initilize();
            instance = me->GetInstanceScript();
            FakeDeath = false;
        }

        void initilize()
        {
        }

        void Reset() override
        {
            initilize();

            if (FakeDeath)
            {
                me->NearTeleportTo(DeathPos.GetPositionX(), DeathPos.GetPositionY(), DeathPos.GetPositionZ(), DeathPos.GetOrientation());
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                me->RemoveAllAurasOnEvade();
                FakeDeath = false;
            }
        }

        bool FakeDeath;
        InstanceScript* instance;
        EventMap events;
        Position DeathPos;

        void EnterCombat(Unit* victim) override
        {   
            if (instance)
            {
                instance->SetData(DATA_MAGMADAR_PACKS, IN_PROGRESS);
            }
            events.ScheduleEvent(EVENT_SERRATED_BITE, urand(5000, 7000));
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if ((damage >= me->GetHealth()) && !FakeDeath && instance)
            {
                damage = me->GetHealth() - me->CountPctFromMaxHealth(1);
                DeathPos = me->GetPosition();
                instance->SetData(DATA_MAGMADAR_PACKS, SPECIAL);
                me->RemoveAllAurasOnEvade();
                DoCast(me, SPELL_FEIGN_DEATH, true);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                FakeDeath = true;
                events.ScheduleEvent(EVENT_RESURRECT_TIMER, 10000);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_RESURRECT_TIMER:
                    if (instance->GetData(DATA_MAGMADAR_PACKS) == IN_PROGRESS)
                    {
                        me->Respawn(true);
                        FakeDeath = false;
                    }
                    else me->DespawnOrUnsummon();
                    break;
                case EVENT_SERRATED_BITE:
                    if (!FakeDeath)
                    {
                        DoCastVictim(SPELL_SERRATED_BITE);
                        events.ScheduleEvent(EVENT_SERRATED_BITE, urand(5000, 7000));
                    }
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_magmadar_core_houndAI(creature);
    }
};

class spell_magmadar_lava_bomb : public SpellScriptLoader
{
public:
    spell_magmadar_lava_bomb() : SpellScriptLoader("spell_magmadar_lava_bomb") { }

    class spell_magmadar_lava_bomb_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_magmadar_lava_bomb_SpellScript);

        void HandleEffect(SpellEffIndex effIndex)
        {
            if (Unit* hit = GetHitUnit())
                hit->SummonGameObject(GO_LAVA_BOMB, hit->GetPositionX(), hit->GetPositionY(), hit->GetPositionZ(), hit->GetOrientation(), 0, 0, 0, 0, 8);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_magmadar_lava_bomb_SpellScript::HandleEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_magmadar_lava_bomb_SpellScript();
    }
};

void AddSC_boss_magmadar()
{
    new boss_magmadar();
    new npc_magmadar_core_hound();
    new spell_magmadar_lava_bomb();
}

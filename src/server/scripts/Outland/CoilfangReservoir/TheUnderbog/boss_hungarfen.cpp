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
#include "the_underbog.h"

enum Hungarfen
{
    SPELL_FOUL_SPORES           = 31673,
    SPELL_ACID_GEYSER_H         = 38739,

    EVENT_MUSHROOM              = 0,
    EVENT_ACID_GEYSER           = 1,

    NPC_MUSHROOM                = 17990,

    SPELL_SPORE_CLOUD           = 34168,
    SPELL_PUTRID_MUSHROOM       = 31690,
    SPELL_GROW                  = 31698,
};

class boss_hungarfen : public CreatureScript
{
public:
    boss_hungarfen() : CreatureScript("boss_hungarfen") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_hungarfenAI(creature);
    }

    struct boss_hungarfenAI : public BossAI
    {
        boss_hungarfenAI(Creature* creature) : BossAI(creature, DATA_HUNGARFEN) 
        {
            bSpores = false;
            mushroomCount = 0;
        }

        bool bSpores;
        uint8 mushroomCount;

        void Reset() override
        {
            bSpores = false;
            mushroomCount = 0;
            _Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!bSpores && me->HealthBelowPctDamaged(20, damage))
            {
                DoCast(me, SPELL_FOUL_SPORES);
                bSpores = true;
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_MUSHROOM, IsHeroic() ? 1000 : 5000);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_ACID_GEYSER, 10000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_MUSHROOM:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                        me->SummonCreature(NPC_MUSHROOM, target->GetRandomNearPosition(8.0f), TEMPSUMMON_TIMED_DESPAWN, 22000);
                    if (IsHeroic() && mushroomCount++ < 15)
                        events.ScheduleEvent(EVENT_MUSHROOM, 1000);
                    else
                        events.ScheduleEvent(EVENT_MUSHROOM, 10000);
                    break;
                case EVENT_ACID_GEYSER:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                        DoCast(target, SPELL_ACID_GEYSER_H);
                    events.ScheduleEvent(EVENT_ACID_GEYSER, urand(10000, 17500));
                    break;
            }
        }
    };
};

class npc_underbog_mushroom : public CreatureScript
{
public:
    npc_underbog_mushroom() : CreatureScript("npc_underbog_mushroom") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_underbog_mushroomAI(creature);
    }

    struct npc_underbog_mushroomAI : public ScriptedAI
    {
        npc_underbog_mushroomAI(Creature* creature) : ScriptedAI(creature)
        {
            Grow_Timer = 0;
            DoCast(me, SPELL_PUTRID_MUSHROOM, true);
            DoCast(SPELL_SPORE_CLOUD);
        }

        uint32 Grow_Timer;
        
        void MoveInLineOfSight(Unit* /*who*/) override { }

        void AttackStart(Unit* /*who*/) override { }

        void EnterCombat(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            if (Grow_Timer <= diff)
            {
                DoCast(me, SPELL_GROW);
                Grow_Timer = 3000;
            }
            else Grow_Timer -= diff;
        }
    };

};

void AddSC_boss_hungarfen()
{
    new boss_hungarfen();
    new npc_underbog_mushroom();
}

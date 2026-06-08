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
#include "blackrock_caverns.h"

enum Spells
{
    SPELL_BERSKER           = 82395,
    SPELL_BERSERKER_CHARGE  = 76030,
    SPELL_FLAMEBREAKER      = 76032,
    SPELL_MAGMA_SPIT        = 76031,
    SPELL_TERRIFYING_ROAR   = 76028,
};

enum Events
{
    EVENT_BERSERKER_CHARGE  = 1,
    EVENT_TERRIFYING_ROAR,
    EVENT_MAGMA_SPIT,
    EVENT_FLAMEBREAKER
};

class boss_beauty: public CreatureScript
{
public:
    boss_beauty() : CreatureScript("boss_beauty") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_beautyAI (creature);
    }

    struct boss_beautyAI : public BossAI
    {
        boss_beautyAI(Creature* creature) : BossAI(creature, DATA_BEAUTY) { }

        void Reset()
        {
            if (IsHeroic())
            {
                if (Creature* first = GetClosestCreatureWithEntry(me, NPC_BUSTER, 100.0f))
                    if (first->isDead())
                        first->Respawn();

                if (Creature* second = GetClosestCreatureWithEntry(me, NPC_LUCKY, 100.0f))
                    if (second->isDead())
                        second->Respawn();
            }

            _Reset();
        }

        void EnterCombat(Unit* /*target*/)
        {
            if (IsHeroic()) // Put pups in combat on heroic mode.
            {
                if (Creature* first = GetClosestCreatureWithEntry(me, NPC_BUSTER, 100.0f))
                    DoZoneInCombat(first);

                if (Creature* second = GetClosestCreatureWithEntry(me, NPC_LUCKY, 100.0f))
                    DoZoneInCombat(second);
            }

            events.ScheduleEvent(EVENT_BERSERKER_CHARGE, 1000);
            events.ScheduleEvent(EVENT_TERRIFYING_ROAR, 30000);
            events.ScheduleEvent(EVENT_MAGMA_SPIT, urand(8000, 10000));
            events.ScheduleEvent(EVENT_FLAMEBREAKER, urand(12000, 15000));
            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
            case EVENT_BERSERKER_CHARGE:
                DoCast(SELECT_TARGET_FARTHEST, SPELL_BERSERKER_CHARGE, false, 0, 60.0f);
                events.ScheduleEvent(EVENT_BERSERKER_CHARGE, urand(20000, 25000));
                break;
            case EVENT_TERRIFYING_ROAR:
                DoCast(me, SPELL_TERRIFYING_ROAR);
                events.ScheduleEvent(EVENT_TERRIFYING_ROAR, urand(20000, 30000));
                break;
            case EVENT_MAGMA_SPIT:
                DoCast(SELECT_TARGET_RANDOM, SPELL_MAGMA_SPIT, false, 0, 60.0f);
                events.ScheduleEvent(EVENT_MAGMA_SPIT, urand(10000, 16000));
                break;
            case EVENT_FLAMEBREAKER:
                DoCast(me, SPELL_FLAMEBREAKER);
                events.ScheduleEvent(EVENT_FLAMEBREAKER, urand(15000, 25000));
                break;
            default:
                break;
            }
        }
    };
};

class boss_beauty_pup: public CreatureScript
{
    enum
    {
    SPELL_LAVA_DROOL                = 76628,
    SPELL_LITTLE_BIG_FLAME_BREATH   = 76665,
    };

public:
    boss_beauty_pup() : CreatureScript("boss_beauty_pup") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_beauty_pupAI (creature);
    }

    struct boss_beauty_pupAI : public ScriptedAI
    {
        boss_beauty_pupAI(Creature* creature) : ScriptedAI(creature)
        {
        }

        uint32 LavaDroolTimer;
        uint32 LittleBigFlameBreathTimer;

        void Reset()
        {
            LavaDroolTimer = urand(15000, 25000);
            LittleBigFlameBreathTimer = urand(10000, 20000);
        }

        void EnterCombat(Unit* /*who*/)
        {
            if(IsHeroic())
                if (Creature* beauty = GetClosestCreatureWithEntry(me, BOSS_BEAUTY, 100.0f))
                    DoZoneInCombat(beauty);
        }

        void JustDied(Unit* /*Kill*/)
        {
            // Apply berserker aura if Runty was killed before boss
            if (me->GetEntry() == NPC_RUNTY)
                if (Creature* beauty = GetClosestCreatureWithEntry(me, BOSS_BEAUTY, 100.0f))
                    beauty->CastSpell(beauty, SPELL_BERSKER, true);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (LavaDroolTimer <= diff)
            {
                if (me->IsNonMeleeSpellCasted(false))
                    return;

                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true))
                    me->CastSpell(pTarget, SPELL_LAVA_DROOL, false);

                LavaDroolTimer = urand(15000, 25000);
            }
            else
                LavaDroolTimer -= diff;

            if (LittleBigFlameBreathTimer <= diff)
            {
                if (me->IsNonMeleeSpellCasted(false))
                    return;

                DoCastVictim(SPELL_LITTLE_BIG_FLAME_BREATH);

                LittleBigFlameBreathTimer = urand(12000, 18000);
            }
            else
                LittleBigFlameBreathTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };
};

void AddSC_boss_beauty()
{
    new boss_beauty();
    new boss_beauty_pup();
}

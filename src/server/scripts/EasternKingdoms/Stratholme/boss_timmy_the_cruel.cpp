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
SDName: boss_timmy_the_cruel
SD%Complete: 100
SDComment:
SDCategory: Stratholme
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "stratholme.h"

enum Says
{
    SAY_SPAWN                   = 0
};

enum Spells
{
    SPELL_RAVENOUSCLAW          = 17470,
    SPELL_ENRAGE                = 8599,
    SPELL_LASH_OF_PAIN          = 11779
};

class at_crusaders_square : public AreaTriggerScript
{
public:
    at_crusaders_square() : AreaTriggerScript("at_crusaders_square") { }

private:
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
        {
            instance->SetData(DATA_TIMMY, 1);
        }
        return false;
    }
};

class boss_timmy_the_cruel : public CreatureScript
{
public:
    boss_timmy_the_cruel() : CreatureScript("boss_timmy_the_cruel") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_timmy_the_cruelAI(creature);
    }

    struct boss_timmy_the_cruelAI : public ScriptedAI
    {
        boss_timmy_the_cruelAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            RavenousClaw_Timer = 10000;
            LashOfPain_Timer = 5000;
            Enraged = false;
        }

        uint32 RavenousClaw_Timer;
        uint32 LashOfPain_Timer;
        
        bool Enraged;

        void Reset() override
        {
            Initialize();
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (id == 0)
            {
                Talk(SAY_SPAWN);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            //Return since we have no target
            if (!UpdateVictim())
                return;

            if (HealthBelowPct(20) && !Enraged)
            {
                DoCast(SPELL_ENRAGE);
                Enraged = true;
            }

            //RavenousClaw
            if (RavenousClaw_Timer <= diff)
            {
                //Cast
                DoCastVictim(SPELL_RAVENOUSCLAW);
                //15 seconds until we should cast this again
                RavenousClaw_Timer = 15000;
            } else RavenousClaw_Timer -= diff;
            
            if (LashOfPain_Timer <= diff)
            {
                //Cast
                DoCastVictim(SPELL_LASH_OF_PAIN);
                //5 seconds until we should cast this again
                LashOfPain_Timer = 5000;
            } else LashOfPain_Timer -= diff;

            DoMeleeAttackIfReady();
        }
    };

};

void AddSC_boss_timmy_the_cruel()
{
    new at_crusaders_square();
    new boss_timmy_the_cruel();
}

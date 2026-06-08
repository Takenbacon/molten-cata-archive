#include "BattlefieldTB.h"

enum SiegeEnginerTurret
{
    SPELL_RIDE_VEHICLE_HARDCODED        = 46598,
    SPELL_SIEGE_CANNON                  = 85167
};

class npc_siege_engine_turret : public CreatureScript
{
public:
    npc_siege_engine_turret() : CreatureScript("npc_siege_engine_turret") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            if (summoner->GetEntry() != BATTLEFIELD_TB_NPC_ABANDONED_SIEGE_ENGINE)
            {
                me->DespawnOrUnsummon();
                return;
            }

            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_RIDE_VEHICLE_HARDCODED, summoner->GetGUID()), me->m_Events.CalculateTime(100));
            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SIEGE_CANNON, me->GetGUID()), me->m_Events.CalculateTime(4000));
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_tol_barad()
{
    new npc_siege_engine_turret();
}
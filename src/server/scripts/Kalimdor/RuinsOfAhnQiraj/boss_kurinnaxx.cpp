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

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ruins_of_ahnqiraj.h"
#include "CreatureTextMgr.h"

enum Spells
{
    SPELL_MORTALWOUND       = 25646,
    SPELL_SANDTRAP          = 25648,
    SPELL_ENRAGE            = 26527,
    SPELL_SUMMON_PLAYER     = 26446,
    SPELL_THRASH            =  3417,
    SPELL_WIDE_SLASH        = 25814
};

enum Events
{
    EVENT_MORTAL_WOUND      = 1,
    EVENT_SANDTRAP          = 2,
    EVENT_SUMMON_PLAYER     = 3,
    EVENT_WIDE_SLASH        = 4
};

enum Texts
{
    SAY_KURINAXX_DEATH      = 5, // Yelled by Ossirian the Unscarred
};

class boss_kurinnaxx : public CreatureScript
{
    public:
        boss_kurinnaxx() : CreatureScript("boss_kurinnaxx") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_KURINNAXX) { }

            bool _enraged;
            std::unordered_map<ObjectGuid, uint32> sandTrapMap;
            std::unordered_map<ObjectGuid, uint32> sandTrapRemoveMap;

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                _enraged = false;

                CleanTraps();

                sandTrapMap.clear();
                sandTrapRemoveMap.clear();
            }

            void EnterCombat(Unit* /*victim*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_MORTAL_WOUND, 8000);
                events.ScheduleEvent(EVENT_SANDTRAP, 10000 + rand() % 5000);
                events.ScheduleEvent(EVENT_WIDE_SLASH, 11000);
                events.ScheduleEvent(EVENT_SUMMON_PLAYER, 20000);
                DoCast(me, SPELL_THRASH);
            }

            void CleanTraps()
            {
                for (std::unordered_map<ObjectGuid, uint32>::const_iterator itr = sandTrapMap.cbegin(); itr != sandTrapMap.cend(); ++itr)
                {
                    if (GameObject* pGo = ObjectAccessor::GetGameObject(*me, itr->first))
                    {
                        pGo->AddObjectToRemoveList();
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!_enraged && HealthBelowPct(30))
                {
                    DoCast(me, SPELL_ENRAGE);
                    _enraged = true;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();

                if (Creature* Ossirian = me->GetMap()->GetCreature(instance->GetGuidData(DATA_OSSIRIAN)))
                    sCreatureTextMgr->SendChat(Ossirian, SAY_KURINAXX_DEATH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
            }

            void SandTrap(Unit* pVictim)
            {
                if (GameObject* pGo = me->SummonGameObject(180647, pVictim->GetPositionX(), pVictim->GetPositionY(), pVictim->GetPositionZ(), pVictim->GetOrientation(), 0, 0, 0, 0, 0))
                {
                    sandTrapMap.insert(std::make_pair(ObjectGuid(pGo->GetGUID()), 4000));
                }
            }

            void UpdateSandTraps(uint32 uiDiff)
            {
                for (std::unordered_map<ObjectGuid, uint32>::iterator itr = sandTrapMap.begin(); itr != sandTrapMap.end();)
                {
                    if (itr->second <= uiDiff)
                    {
                        if (GameObject* pGo = ObjectAccessor::GetGameObject(*me, itr->first))
                        {
                            pGo->SendObjectDeSpawnAnim(itr->first);
                            me->CastSpell(pGo->GetPositionX(), pGo->GetPositionY(), pGo->GetPositionZ(), 25656, true);
                            sandTrapRemoveMap.insert(std::make_pair(itr->first, 500));
                        }

                        itr = sandTrapMap.erase(itr);
                    }
                    else
                    {
                        itr->second -= uiDiff;
                        ++itr;
                    }
                }

                for (std::unordered_map<ObjectGuid, uint32>::iterator ritr = sandTrapRemoveMap.begin(); ritr != sandTrapRemoveMap.end();)
                {
                    if (ritr->second <= uiDiff)
                    {
                        if (GameObject* pGo = ObjectAccessor::GetGameObject(*me, ritr->first))
                        {
                            pGo->AddObjectToRemoveList();
                        }

                        ritr = sandTrapRemoveMap.erase(ritr);
                    }
                    else
                    {
                        ritr->second -= uiDiff;
                        ++ritr;
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                UpdateSandTraps(diff);

                if (me->GetVictim() && me->GetVictim()->GetDistance(me) > 50.f)
                    DoCastVictim(SPELL_SUMMON_PLAYER, true);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MORTAL_WOUND:
                            DoCastVictim(SPELL_MORTALWOUND);
                            events.ScheduleEvent(EVENT_MORTAL_WOUND, 8000);
                            break;
                        case EVENT_SANDTRAP:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                SandTrap(target);
                            else if (Unit* victim = me->GetVictim())
                                SandTrap(victim);
                            events.ScheduleEvent(EVENT_SANDTRAP, 5000 + rand () % 5000);
                            break;
                        case EVENT_SUMMON_PLAYER:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
                                DoCast(target, SPELL_SUMMON_PLAYER);
                            events.ScheduleEvent(EVENT_SUMMON_PLAYER, 40000);
                            break;
                        case EVENT_WIDE_SLASH:
                            DoCast(me, SPELL_WIDE_SLASH);
                            events.ScheduleEvent(EVENT_WIDE_SLASH, 11000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_kurinnaxx()
{
    new boss_kurinnaxx();
}

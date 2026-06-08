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
#include "GameObjectAI.h"
#include "ruins_of_ahnqiraj.h"
#include "Player.h"
#include "SpellInfo.h"
#include "WorldPacket.h"
#include "Opcodes.h"
#include "Map.h"
#include "MapManager.h"
#include "ZoneScript.h"

enum Texts
{
    SAY_SUPREME             = 0,
    SAY_INTRO               = 1,
    SAY_AGGRO               = 2,
    SAY_SLAY                = 3,
    SAY_DEATH               = 4
};

enum Spells
{
    SPELL_SILENCE           = 25195,
    SPELL_CYCLONE           = 25189,
    SPELL_STOMP             = 25188,
    SPELL_SUPREME           = 25176,
    SPELL_SUMMON            = 20477,
    SPELL_SAND_STORM        = 25160,
    SPELL_SUMMON_CRYSTAL    = 25192
};

enum Actions
{
    ACTION_TRIGGER_WEAKNESS = 1
};

enum Events
{
    EVENT_SILENCE           = 1,
    EVENT_CYCLONE           = 2,
    EVENT_STOMP             = 3
};

Position CrystalCoordinates[9] =
{
    { -9394.230469f, 1951.808594f, 85.97733f, 0.0f },
    { -9357.931641f, 1930.596802f, 85.556198f, 0.0f },
    { -9383.113281f, 2011.042725f, 85.556389f, 0.0f },
    { -9243.36f, 1979.04f, 85.556f, 0.0f },
    { -9281.68f, 1886.66f, 85.5558f, 0.0f },
    { -9241.8f, 1806.39f, 85.5557f, 0.0f },
    { -9366.78f, 1781.76f, 85.5561f, 0.0f },
    { -9430.37f, 1786.86f, 85.557f, 0.0f },
    { -9406.73f, 1863.13f, 85.5558f, 0.0f }
};

uint32 const SpellWeakness[5] = { 25177, 25178, 25180, 25181, 25183 };

const Position VortexSP[30]=
{
    { -9410.32f, 1965.73f, 85.6374f, 0.36460f },
    { -9385.09f, 1994.12f, 85.5560f, 1.70764f },
    { -9338.25f, 2019.61f, 85.5569f, 6.23546f },
    { -9309.98f, 1958.72f, 85.5569f, 4.78640f },
    { -9253.66f, 1952.28f, 85.5569f, 0.72981f },
    { -9249.81f, 1998.89f, 85.5569f, 5.91737f },
    { -9226.65f, 1927.86f, 85.5569f, 6.07837f },
    { -9186.39f, 1936.26f, 85.5569f, 5.83882f },
    { -9177.09f, 1876.24f, 85.5564f, 4.06383f },
    { -9204.71f, 1847.51f, 85.5564f, 4.05205f },
    { -9245.69f, 1806.92f, 85.5564f, 3.87533f },
    { -9255.57f, 1782.82f, 85.5564f, 4.03241f },
    { -9300.00f, 1749.07f, 85.5564f, 2.85824f },
    { -9379.02f, 1742.55f, 85.5565f, 3.30985f },
    { -9365.71f, 1772.98f, 85.5565f, 1.64873f },
    { -9386.15f, 1797.36f, 85.5577f, 2.32417f },
    { -9415.74f, 1789.86f, 85.5562f, 3.27450f },
    { -9447.26f, 1794.54f, 85.5562f, 2.35951f },
    { -9444.48f, 1841.20f, 85.5870f, 1.38169f },
    { -9459.36f, 1868.06f, 85.5560f, 2.23778f },
    { -9492.68f, 1861.36f, 85.5938f, 3.74182f },
    { -9517.54f, 1878.43f, 85.5560f, 2.29668f },
    { -9518.95f, 1908.45f, 85.5560f, 1.22461f },
    { -9364.24f, 1914.46f, 85.5569f, 5.44613f },
    { -9386.42f, 1875.88f, 85.6566f, 4.03634f },
    { -9350.40f, 1840.01f, 85.5543f, 3.83999f },
    { -9288.92f, 1886.79f, 85.5558f, 6.13335f },
    { -9283.56f, 1851.75f, 85.5568f, 6.08623f },
    { -9251.63f, 1881.55f, 85.5561f, 0.68268f },
    { -9302.62f, 1998.54f, 85.5557f, 3.71825f },
};

class boss_ossirian : public CreatureScript
{
    public:
        boss_ossirian() : CreatureScript("boss_ossirian") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_ossirianAI>(creature);
        }

        struct boss_ossirianAI : public BossAI
        {
            boss_ossirianAI(Creature* creature)
                : BossAI(creature, DATA_OSSIRIAN)
                , storm(false)
                , intro(true)
            { }

            ObjectGuid triggerGUID;
            GuidList crystals;
            uint8 crystalIterator;
            bool storm;
            bool intro;

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                crystalIterator = 0;
                DespawnGOContainer(crystals);
                triggerGUID.Clear();
            }

            void SpellHit(Unit* caster, SpellInfo const* spell) override
            {
                for (uint8 i = 0; i < 5; ++i)
                {
                    if (spell->Id == SpellWeakness[i])
                    {
                        me->RemoveAurasDueToSpell(SPELL_SUPREME);
                        ((TempSummon*)caster)->UnSummon();
                        SpawnNextCrystal();
                    }
                }
            }

            void SpawnNextCrystal()
            {
                if (crystalIterator == 9)
                    crystalIterator = 0;

                if (Creature* Trigger = me->GetMap()->SummonCreature(NPC_OSSIRIAN_TRIGGER, CrystalCoordinates[crystalIterator]))
                {
                    triggerGUID = Trigger->GetGUID();
                    if (GameObject* crystal = Trigger->GetMap()->SummonGameObject(GO_OSSIRIAN_CRYSTAL,
                        CrystalCoordinates[crystalIterator].GetPositionX(),
                        CrystalCoordinates[crystalIterator].GetPositionY(),
                        CrystalCoordinates[crystalIterator].GetPositionZ(),
                        0, 0, 0, 0, 0, uint32(-1)))
                    {
                        crystals.push_back(crystal->GetGUID());
                        ++crystalIterator;
                    }
                }
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (intro)
                {
                    Talk(SAY_INTRO);
                    intro = false;
                }

                BossAI::MoveInLineOfSight(who);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.Reset();
                events.ScheduleEvent(EVENT_SILENCE, 30000);
                events.ScheduleEvent(EVENT_CYCLONE, 20000);
                events.ScheduleEvent(EVENT_STOMP, 30000);

                DoCast(me, SPELL_SUPREME);
                Talk(SAY_AGGRO);

                if (!storm)
                {
                    storm = true;

                    Map* map = me->GetMap();

                    if (!map->IsDungeon())
                        return;

                    me->GetMap()->SetAreaOrZoneWeather(me->GetZoneId(), WEATHER_STATE_HEAVY_SANDSTORM, 0.99f);

                    for (uint8 i = 0; i < 30; ++i)
                    {
                        if (Creature* tornado = me->GetMap()->SummonCreature(NPC_SAND_VORTEX, VortexSP[i]))
                        {
                            tornado->SetInCombatWithZone();
                            tornado->GetMotionMaster()->MoveRandom(50.f);
                        }
                    }
                }

                SpawnNextCrystal();
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                DespawnGOContainer(crystals);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                // No kiting!
                if (me->GetDistance(me->GetVictim()) > 60.00f && me->GetDistance(me->GetVictim()) < 120.00f)
                    DoCastVictim(SPELL_SUMMON);

                bool ApplySupreme = true;

                if (me->HasAura(SPELL_SUPREME))
                    ApplySupreme = false;
                else
                {
                    for (uint8 i = 0; i < 5; ++i)
                    {
                        if (me->HasAura(SpellWeakness[i]))
                        {
                            ApplySupreme = false;
                            break;
                        }
                    }
                }

                if (ApplySupreme)
                {
                    DoCast(me, SPELL_SUPREME);
                    Talk(SAY_SUPREME);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SILENCE:
                            DoCast(me, SPELL_SILENCE);
                            events.ScheduleEvent(EVENT_SILENCE, urand(20000, 30000));
                            break;
                        case EVENT_CYCLONE:
                            DoCastVictim(SPELL_CYCLONE);
                            events.ScheduleEvent(EVENT_CYCLONE, 20000);
                            break;
                        case EVENT_STOMP:
                            DoCast(me, SPELL_STOMP);
                            events.ScheduleEvent(EVENT_STOMP, 30000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_ossirian_crystal : public GameObjectScript
{
    public:
        go_ossirian_crystal() : GameObjectScript("go_ossirian_crystal") { }

        GameObjectAI* GetAI(GameObject* go) const override
        {
            return new go_ossirian_crystalAI(go);
        }

        struct go_ossirian_crystalAI : public GameObjectAI
        {
            go_ossirian_crystalAI(GameObject* go) : GameObjectAI(go)
            {
                DespawnFlag = false;
                Timer = 8000;
            }

            bool DespawnFlag;
            uint32 Timer;

            void OnStateChanged(uint32 state, Unit* unit) override
            {
                if (state == GO_ACTIVATED)
                    if (Creature* Ossirian = go->FindNearestCreature(NPC_OSSIRIAN, 30.0f))
                        go->CastSpell(Ossirian, SpellWeakness[urand(0, 4)]);
                    DespawnFlag = true;
            }

            void UpdateAI(uint32 diff) override
            {
                if (DespawnFlag)
                    if (Timer <= diff)
                        go->SetLootState(GO_JUST_DEACTIVATED);
                    else Timer -= diff;
            }
        };
};

class wtr_ossirian : public WeatherScript
{
    public:
        wtr_ossirian() : WeatherScript("wtr_ossirian") {}

        void OnUpdate(Weather* weather, uint32 diff) override
        {
            weather->SetWeather(WEATHER_TYPE_STORM, 0.99f);
        }
};

void AddSC_boss_ossirian()
{
    new boss_ossirian();
    new go_ossirian_crystal();

    new wtr_ossirian();
}

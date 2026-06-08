#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "vortex_pinnacle.h"

const float TwisterSP[30][3] =
{
    { -1210.28f, 80.680f, 734.25f },
    { -1202.80f, 68.467f, 734.25f },
    { -1224.18f, 76.046f, 734.25f },
    { -1226.94f, 58.039f, 734.25f },
    { -1211.16f, 53.777f, 734.25f },
    { -1215.41f, 65.885f, 734.25f },
    { -1236.72f, 48.663f, 734.25f },
    { -1214.66f, 26.817f, 734.25f },
    { -1242.74f, 37.725f, 734.25f },
    { -1229.77f, 29.552f, 734.25f },
    { -1222.62f, 40.865f, 734.17f },
    { -1211.02f, 105.43f, 740.84f },
    { -1203.60f, 93.052f, 738.50f },
    { -1219.64f, 93.822f, 737.88f },
    { -1198.33f, 106.11f, 740.78f },
    { -1193.10f, 82.774f, 737.74f },
    { -1189.57f, 95.776f, 740.86f },
    { -1244.07f, 92.119f, 729.04f },
    { -1250.60f, 78.479f, 729.88f },
    { -1255.61f, 63.031f, 729.05f },
    { -1235.37f, 85.269f, 732.74f },
    { -1245.06f, 61.333f, 732.60f },
    { -1237.84f, 72.699f, 734.27f },
    { -1190.68f, 69.166f, 734.25f },
    { -1194.17f, 54.206f, 734.25f },
    { -1204.86f, 40.498f, 734.25f },
    { -1177.64f, 64.758f, 734.25f },
    { -1189.85f, 36.199f, 734.25f },
    { -1180.02f, 49.326f, 734.25f },
    { -1202.86f, 45.498f, 734.25f },
};

const float WindPos[4][2] =
{
    { -1271.69f, 87.2951f },
    { -1239.14f, 8.40625f },
    { -1159.61f, 40.6719f },
    { -1192.89f, 119.983f },
};

#define GROUND_POS_Z    740.0833f

const Position StalkerSP = {-1216.12f, 64.026f, 734.2573f, 0.0f};

class boss_altairus : public CreatureScript
{
    public:
        boss_altairus() : CreatureScript("boss_altairus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_ALTAIRUS) { }

            enum
            {
                EVENT_CHANGE_WIND               = 1,
                EVENT_PRE_WIND                  = 2,
                EVENT_CHECK_PLAYER_POSITION     = 3,
                EVENT_CHILLING_BREATH           = 4,
                EVENT_CHILLING_AFTER_CAST       = 5,

                NPC_TWISTER                     = 47342,
                NPC_AIR_CURRENT                 = 47305,
                NPC_INVISIBLE_STALKER           = 42844,

                SPELL_CHILLING_BREATH           = 88308,
                SPELL_CALL_THE_WIND             = 88772,
                SPELL_SAFE_AREA                 = 88350,
                SPELL_LIGHTNING_BLAST           = 88357,
                SPELL_DOWNWIND_OF_ALTAIRUS      = 88286,
                SPELL_UPWIND_OF_ALTAIRUS        = 88282,

                ALTAIRUS_EMOTE_WIND             = 0,
            };

            uint8 currentWindId;
            ObjectGuid stalkerGUID;
            ObjectGuid windGUID[4];
            bool isWind;

            void Reset()
            {
                _Reset();
                isWind = false;
                stalkerGUID.Clear();
                currentWindId = 0;
                memset(&windGUID, 0 , sizeof(windGUID));
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();

                if (IsHeroic())
                    for (int i = 0; i < 30; ++i)
                        if (Creature* twister = me->SummonCreature(NPC_TWISTER, TwisterSP[i][0], TwisterSP[i][1], TwisterSP[i][2]))
                            twister->GetMotionMaster()->MoveRandom(10.0f);

                for (int i = 0; i < 4; ++i)
                {
                    if (Creature* wind = me->SummonCreature(NPC_AIR_CURRENT, WindPos[i][0], WindPos[i][1], GROUND_POS_Z))
                    {
                        windGUID[i] = wind->GetGUID();
                        wind->SetCanFly(true);
                    }
                }

                if (Creature* stalker = me->SummonCreature(NPC_INVISIBLE_STALKER, StalkerSP))
                {
                    stalkerGUID = stalker->GetGUID();
                    stalker->CastSpell(stalker, SPELL_SAFE_AREA, false);
                }

                events.ScheduleEvent(EVENT_CHECK_PLAYER_POSITION, 1000);
                events.ScheduleEvent(EVENT_CHANGE_WIND, 2000);
                events.ScheduleEvent(EVENT_CHILLING_BREATH, urand(10000, 40000));
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void JustDied(Unit* /*Killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_CHILLING_BREATH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                    me->CastSpell(target, SPELL_CHILLING_BREATH, false);

                                events.ScheduleEvent(EVENT_CHILLING_BREATH, urand(10000, 40000));
                            }
                            break;
                        case EVENT_CHANGE_WIND:
                            {
                                if (Creature* stalker = Unit::GetCreature(*me, stalkerGUID))
                                    stalker->CastStop();

                                Talk(ALTAIRUS_EMOTE_WIND);
                                isWind = false;
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_UPWIND_OF_ALTAIRUS);
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DOWNWIND_OF_ALTAIRUS);
                                events.ScheduleEvent(EVENT_PRE_WIND, 2000);
                            }
                            break;
                        case EVENT_PRE_WIND:
                            {
                                isWind = true;
                                uint8 newWindId = urand(0, 3);

                                if (newWindId == currentWindId)
                                {
                                    ++newWindId;

                                    if (newWindId > 3)
                                        newWindId = urand(0, 2);
                                }

                                if (Creature* stalker = Unit::GetCreature(*me, stalkerGUID))
                                {
                                    if (Creature* wind = Unit::GetCreature(*stalker, windGUID[newWindId]))
                                    {
                                        stalker->CastSpell(wind, SPELL_CALL_THE_WIND, false);
                                        currentWindId = newWindId;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHANGE_WIND, 30000);
                            }
                            break;
                        case EVENT_CHECK_PLAYER_POSITION:
                            {
                                events.ScheduleEvent(EVENT_CHECK_PLAYER_POSITION, 1000);

                                if (isWind)
                                {
                                    Map::PlayerList const &players = me->GetMap()->GetPlayers();

                                    if (players.isEmpty())
                                        return;

                                    for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                    {
                                        if (Player* player = itr->GetSource())
                                        {
                                            if (!player->HasAura(SPELL_SAFE_AREA))
                                                me->CastSpell(player, SPELL_LIGHTNING_BLAST, false);

                                            float dist, _dist, x, _x, y, _y;
                                            me->GetPosition(x, y);
                                            player->GetPosition(_x, _y);
                                            dist = sqrt(pow(x - WindPos[currentWindId][0], 2) + pow(y - WindPos[currentWindId][1], 2));
                                            _dist = sqrt(pow(_x - WindPos[currentWindId][0], 2) + pow(_y - WindPos[currentWindId][1], 2));

                                            if (dist < _dist)
                                            {
                                                player->AddAura(SPELL_DOWNWIND_OF_ALTAIRUS, player);
                                                player->RemoveAura(SPELL_UPWIND_OF_ALTAIRUS);
                                            }
                                            else
                                            {
                                                player->AddAura(SPELL_UPWIND_OF_ALTAIRUS, player);
                                                player->RemoveAura(SPELL_DOWNWIND_OF_ALTAIRUS);
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_altairus()
{
    new boss_altairus();
}

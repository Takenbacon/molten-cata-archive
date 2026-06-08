#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"
#include "deadmines.h"

enum
{
    TYPE_ROPE_ID        = 1,

    ACTION_DESPAWN_ROPE = -1,
};

const Position FireLevel1SP[6] =
{
    { -38.1145f, -795.295f, 39.4513f, 3.92699f }, { -64.0225f, -797.432f, 39.1230f, 3.92699f },
    { -46.4843f, -791.807f, 39.1209f, 3.92699f }, { -75.5069f, -787.159f, 39.1632f, 3.92699f },
    { -66.1822f, -789.277f, 39.7883f, 3.92699f }, { -70.9809f, -795.500f, 39.1444f, 3.92699f },
};

const Position FireLevel2SP[48] =
{
    { -79.61111f, -794.7726f, 38.50275f, 3.926991f }, { -54.19097f, -789.9566f, 38.85344f, 3.926991f },
    { -59.27778f, -787.6597f, 39.37201f, 3.926991f }, { -44.94792f, -801.1077f, 40.70300f, 3.926991f },
    { -83.51563f, -847.0851f, 18.62521f, 3.926991f }, { -77.33160f, -848.7101f, 16.88625f, 3.926991f },
    { -47.97917f, -851.7882f, 18.46356f, 3.926991f }, { -54.41667f, -846.2222f, 22.62641f, 3.926991f },
    { -46.15799f, -843.5104f, 23.03055f, 3.926991f }, { -32.24479f, -844.8195f, 19.15213f, 3.926991f },
    { -28.87847f, -840.0226f, 19.30344f, 3.926991f }, { -31.54861f, -830.5191f, 23.84564f, 3.926991f },
    { -17.43924f, -821.8785f, 19.89213f, 3.926991f }, { -17.77431f, -814.7327f, 19.87694f, 3.926991f },
    { -22.31250f, -807.7292f, 19.61356f, 3.926991f }, { -126.0694f, -787.8212f, 17.43893f, 3.926991f },
    { -59.65799f, -786.8472f, 18.00813f, 3.926991f }, { -51.85590f, -788.4774f, 18.27221f, 3.926991f },
    { -65.53993f, -768.6545f, 28.01228f, 3.926991f }, { -122.8872f, -816.6580f, 17.01834f, 3.926991f },
    { -123.3351f, -807.2153f, 16.98381f, 3.926991f }, { -81.68750f, -791.7795f, 25.86889f, 3.926991f },
    { -75.52952f, -788.3438f, 26.06530f, 3.926991f }, { -46.44965f, -809.7448f, 42.93429f, 3.926991f },
    { -54.49479f, -826.5833f, 42.19642f, 3.926991f }, { -85.18403f, -822.6042f, 39.48589f, 3.926991f },
    { -74.00000f, -813.6320f, 40.37197f, 3.926991f }, { -37.77257f, -824.4930f, 43.78171f, 3.926991f },
    { -38.67708f, -816.1389f, 43.68202f, 3.926991f }, { -68.94444f, -805.1528f, 40.82362f, 3.926991f },
    { -76.88889f, -806.1927f, 40.12347f, 3.926991f }, { -53.39583f, -808.4184f, 42.27031f, 2.757620f },
    { -93.49653f, -809.6979f, 38.80095f, 3.926991f }, { -101.7240f, -815.1875f, 38.20302f, 3.926991f },
    { -101.6024f, -822.2257f, 38.22025f, 3.926991f }, { -95.20313f, -826.7986f, 38.69661f, 3.926991f },
    { -92.31250f, -835.5712f, 31.01794f, 3.926991f }, { -54.32118f, -840.3108f, 33.48670f, 3.926991f },
    { -34.31597f, -825.7864f, 35.14482f, 3.926991f }, { -41.65799f, -834.1059f, 34.51352f, 3.926991f },
    { -106.7882f, -827.8351f, 30.36550f, 3.926991f }, { -110.0000f, -821.9080f, 30.27846f, 3.926991f },
    { -108.5208f, -840.7136f, 17.11709f, 3.926991f }, { -116.1042f, -835.6597f, 17.07181f, 3.926991f },
    { -109.6736f, -832.7049f, 20.99191f, 3.926991f }, { -82.74479f, -853.8368f, 17.44633f, 3.926991f },
    { -115.3142f, -827.2327f, 20.94427f, 3.926991f }, { -92.09202f, -843.8507f, 21.32712f, 3.926991f },
};

const Position FireLevel3SP[7] =
{
    { -54.53820f, -833.9739f, 42.20368f, 2.75762f }, { -81.48264f, -832.3143f, 39.79344f, 2.75762f },
    { -76.38541f, -821.6371f, 40.15092f, 2.75762f }, { -84.03125f, -817.4323f, 39.54358f, 2.75762f },
    { -60.28472f, -806.1979f, 41.61631f, 2.75762f }, { -46.09722f, -830.2518f, 43.00029f, 2.75762f },
    { -104.3299f, -806.0121f, 30.58083f, 3.92699f },
};

const Position FireLevel4SP[10] =
{
    { -87.68750f, -830.8108f, 39.29154f, 2.757620f }, { -46.73611f, -821.1771f, 52.58150f, 3.193953f },
    { -62.43750f, -825.9114f, 41.42738f, 3.193953f }, { -75.33681f, -833.4340f, 40.29444f, 3.193953f },
    { -69.06944f, -834.3680f, 40.86119f, 3.193953f }, { -62.18924f, -834.6563f, 41.49004f, 3.193953f },
    { -70.38889f, -824.9722f, 40.70635f, 3.193953f }, { -66.54514f, -815.1180f, 41.03350f, 3.193953f },
    { -57.90972f, -816.8611f, 41.85588f, 2.757620f }, { -85.05209f, -808.5243f, 39.47224f, 3.926991f },
};

const float VanessaJP[4] = { -52.1371f, -820.155f, 51.5868f, 3.0688f };

const float VanessaFP[4] = { -64.8153f, -820.049f, 41.0983f, 3.0688f };

struct VanessasRope
{
    Position RopePos;
    Position AnchorPos;
};

const VanessasRope Rope[5] =
{
    { { -62.170f, -839.844f, 41.4851f, 5.0440f }, { -63.605f, -862.786f, 202.730f, 4.6076f } },
    { { -64.970f, -840.009f, 41.2267f, 4.8345f }, { -64.217f, -866.182f, 195.395f, 4.6076f } },
    { { -67.791f, -840.174f, 40.9666f, 4.7123f }, { -69.154f, -868.964f, 195.248f, 4.6076f } },
    { { -70.621f, -840.010f, 40.7185f, 4.5378f }, { -71.114f, -868.464f, 200.771f, 4.6076f } },
    { { -73.423f, -839.865f, 40.4726f, 4.3458f }, { -74.296f, -877.101f, 195.044f, 4.6076f } },
};

class boss_vanessa_vancleef : public CreatureScript
{
    public:
        boss_vanessa_vancleef() : CreatureScript("boss_vanessa_vancleef") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_vanessa_vancleefAI (creature);
        }

        struct boss_vanessa_vancleefAI : public BossAI
        {
            boss_vanessa_vancleefAI(Creature* creature) : BossAI(creature, TYPE_VANESSA_VANCLEEF) { }

            enum
            {
                EVENT_JUMP_ROOF                     = 1,
                EVENT_YELL_SHIP_EXPLOSIVE           = 3,
                EVENT_EMOTE_SHIP_EXPLOSIVE          = 4,
                EVENT_SUMMON_ROPE                   = 5,
                EVENT_SUMMON_FIRE                   = 6,
                EVENT_DISABLE_FIRE_LEVEL_3          = 7,
                EVENT_DISABLE_FIRE_LEVEL_4          = 8,
                EVENT_BACK_TO_FLOOR                 = 9,
                EVENT_CHECK_ATTACKERS               = 10,
                EVENT_YELL_MORE_SHIP_EXPLOSIVE      = 11,
                EVENT_EMOTE_MORE_SHIP_EXPLOSIVE     = 12,
                EVENT_ENABLE_FIRE                   = 13,
                EVENT_VANESSA_DIED_YELL             = 14,
                EVENT_VANESSA_DIED_CAST_VISUAL      = 15,
                EVENT_VANESSA_DIED_EMOTE            = 16,
                EVENT_VANESSA_DIED                  = 17,
                EVENT_BACKSLASH                     = 18,
                EVENT_BACKSLASH_DONE                = 19,
                EVENT_SUMMON_ENFORCER               = 20,
                EVENT_SUMMON_BLOOD_WIZARD           = 21,
                EVENT_SUMMON_SHADOWGUARD            = 22,
                EVENT_DEFLECTION                    = 23,
                EVENT_VENGEANCE_OF_VANCLEEF         = 24,
                EVENT_CHECK_ATTACKERS_ON_SHIP       = 25,
                EVENT_VANESSA_JUMP_DONE             = 26,

                SPELL_CLEARALLDEBUFFS               = 34098,
                SPELL_FIERY_BLAZE                   = 93484,
                SPELL_VANESSA_COSMETIC_BOMB_STATE   = 96280,
                SPELL_POWDER_EXPLOSION              = 96283,
                SPELL_DEADLY_BLADES                 = 92622,
                SPELL_SUMMON_ENFORCER               = 92616,
                SPELL_SUMMON_BLOOD_WIZARD           = 92617,
                SPELL_SUMMON_SHADOWGUARD            = 92618,
                SPELL_DEFLECTION                    = 92614,
                SPELL_VENGEANCE_OF_VANCLEEF         = 95542,

                NPC_GPB_JMF                         = 45979,
                NPC_ROPE                            = 49550,
                NPC_GLUBTOK_NIGHTMARE_FIRE_BUNNY    = 51594,

                YELL_START                          = 1,
                YELL_SHIP_EXPLOSIVE                 = 2,
                YELL_SHIP_MORE_EXPLOSIVE            = 3,
                YELL_DIED_1                         = 4,
                YELL_DIED_2                         = 5,
                YELL_DIED_3                         = 6,
                YELL_SUMMON_MINION                  = 7,
                YELL_KILL_PLAYER                    = 8,
                INFORM_EXPLOSIVE                    = 9,
                INFORM_MORE_EXPLOSIVE               = 10,
                INFORM_DIED                         = 11,

                ENCOUNTER_STATE_NONE                = 0x0,
                ENCOUNTER_STATE_DYING               = 0x1,
                ENCOUNTER_STATE_DIED                = 0x2,
                ENCOUNTER_STATE_BACKSLASH           = 0x4,
            };

            ObjectGuid fireLevel3GUID[7];
            ObjectGuid fireLevel4GUID[10];
            uint8 eventHealthPct;
            uint8 encounterState;

            void Reset()
            {
                _Reset();
                encounterState = ENCOUNTER_STATE_NONE;
                events.Reset();
                eventHealthPct = 75;
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void ClearEncounterState(uint32 state)
            {
                encounterState &= ~state;
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_GLUBTOK_NIGHTMARE_FIRE_BUNNY:
                    case NPC_GPB_JMF:
                        summoned->CastSpell(summoned, SPELL_FIERY_BLAZE, false);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_START);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                me->CastSpell(me, 95654, true);
                me->setActive(true);
                events.ScheduleEvent(EVENT_BACKSLASH, urand(5000, 25000));
                events.ScheduleEvent(EVENT_SUMMON_ENFORCER, urand(10000, 20000));
                events.ScheduleEvent(EVENT_DEFLECTION, urand(10000, 20000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() > damage)
                {
                    if (me->HealthBelowPctDamaged(eventHealthPct, damage))
                    {
                        switch (eventHealthPct)
                        {
                            case 75:
                                {
                                    Talk(YELL_START);
                                    eventHealthPct = 50;

                                    for (int i = 0; i < 6; ++i)
                                        me->SummonCreature(NPC_GPB_JMF, FireLevel1SP[i]);
                                }
                                break;
                            case 50:
                                eventHealthPct = 25;
                                events.ScheduleEvent(EVENT_JUMP_ROOF, 0);
                                break;
                            case 25:
                                eventHealthPct = 0;
                                events.ScheduleEvent(EVENT_JUMP_ROOF, 0);
                                break;
                        }
                    }
                }
                else if (!HasEncounterState(ENCOUNTER_STATE_DIED))
                {
                    if (!HasEncounterState(ENCOUNTER_STATE_DYING))
                    {
                        AddEncounterState(ENCOUNTER_STATE_DYING);
                        Talk(YELL_DIED_1);
                        damage = me->GetHealth() - 1;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->RemoveAllAuras();
                        events.Reset();
                        events.ScheduleEvent(EVENT_VANESSA_DIED_CAST_VISUAL, 3000);
                    }
                    else
                        damage = 0;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff)
            {
                if (!(HasEncounterState(ENCOUNTER_STATE_BACKSLASH) || UpdatePlayerVictim()))
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_JUMP_ROOF:
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell(me, SPELL_CLEARALLDEBUFFS, false);
                            me->RemoveAura(SPELL_DEADLY_BLADES);
                            events.Reset();
                            me->GetMotionMaster()->MoveJump(VanessaJP[0], VanessaJP[1], VanessaJP[2], 10.0f, 15.0f, 0, VanessaJP[3]);
                            events.ScheduleEvent(EVENT_VANESSA_JUMP_DONE, me->GetSplineDuration());
                            break;
                        case EVENT_VANESSA_JUMP_DONE:
                            {
                                switch (eventHealthPct)
                                {
                                    case 25:
                                        events.ScheduleEvent(EVENT_YELL_SHIP_EXPLOSIVE, 1000);
                                        events.ScheduleEvent(EVENT_DISABLE_FIRE_LEVEL_3, 16000);
                                        break;
                                    case 0:
                                        events.ScheduleEvent(EVENT_YELL_MORE_SHIP_EXPLOSIVE, 1000);
                                        break;
                                }

                                events.ScheduleEvent(EVENT_DISABLE_FIRE_LEVEL_4, 16000);
                                events.ScheduleEvent(EVENT_BACK_TO_FLOOR, 17000);
                            }
                            break;
                        case EVENT_YELL_SHIP_EXPLOSIVE:
                            Talk(YELL_SHIP_EXPLOSIVE);
                            events.ScheduleEvent(EVENT_EMOTE_SHIP_EXPLOSIVE, 4000);
                            events.ScheduleEvent(EVENT_SUMMON_FIRE, 10000);
                            break;
                        case EVENT_EMOTE_SHIP_EXPLOSIVE:
                            Talk(INFORM_EXPLOSIVE);
                            events.ScheduleEvent(EVENT_SUMMON_ROPE, 2000);
                            break;
                        case EVENT_YELL_MORE_SHIP_EXPLOSIVE:
                            Talk(YELL_SHIP_MORE_EXPLOSIVE);
                            events.ScheduleEvent(EVENT_EMOTE_MORE_SHIP_EXPLOSIVE, 4000);
                            events.ScheduleEvent(EVENT_ENABLE_FIRE, 10000);
                            break;
                        case EVENT_EMOTE_MORE_SHIP_EXPLOSIVE:
                            Talk(INFORM_MORE_EXPLOSIVE);
                            events.ScheduleEvent(EVENT_SUMMON_ROPE, 2000);
                            break;
                        case EVENT_SUMMON_ROPE:
                            {
                                for (int i = 0; i < 5; ++i)
                                    if (Creature* rope = me->SummonCreature(NPC_ROPE, Rope[i].RopePos))
                                        if (rope->IsAIEnabled())
                                            rope->AI()->SetData(TYPE_ROPE_ID, i);

                                summons.DespawnEntry(49850);
                                summons.DespawnEntry(49852);
                                summons.DespawnEntry(49854);
                            }
                            break;
                        case EVENT_SUMMON_FIRE:
                            {
                                for (int i = 0; i < 48; ++i)
                                    me->SummonCreature(NPC_GLUBTOK_NIGHTMARE_FIRE_BUNNY, FireLevel2SP[i]);

                                for (int i = 0; i < 7; ++i)
                                    if (Creature* fire = me->SummonCreature(NPC_GLUBTOK_NIGHTMARE_FIRE_BUNNY, FireLevel3SP[i]))
                                        fireLevel3GUID[i] = fire->GetGUID();

                                for (int i = 0; i < 10; ++i)
                                    if (Creature* fire = me->SummonCreature(NPC_GLUBTOK_NIGHTMARE_FIRE_BUNNY, FireLevel4SP[i]))
                                        fireLevel4GUID[i] = fire->GetGUID();
                            }
                            break;
                        case EVENT_DISABLE_FIRE_LEVEL_3:
                            {
                                for (int i = 0; i < 7; ++i)
                                    if (Creature* fire = ObjectAccessor::GetCreature(*me, fireLevel3GUID[i]))
                                        fire->RemoveAllAuras();
                            }
                            break;
                        case EVENT_DISABLE_FIRE_LEVEL_4:
                            {
                                for (int i = 0; i < 10; ++i)
                                    if (Creature* fire = ObjectAccessor::GetCreature(*me, fireLevel4GUID[i]))
                                        fire->RemoveAllAuras();
                            }
                            break;
                        case EVENT_BACK_TO_FLOOR:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->GetMotionMaster()->MoveJump(VanessaFP[0], VanessaFP[1], VanessaFP[2], 10.0f, 15.0f, 0, VanessaFP[3]);
                            events.ScheduleEvent(EVENT_CHECK_ATTACKERS_ON_SHIP, 2000);
                            events.ScheduleEvent(EVENT_CHECK_ATTACKERS, 15000);
                            break;
                        case EVENT_CHECK_ATTACKERS_ON_SHIP:
                            {
                                Map::PlayerList const &players = me->GetMap()->GetPlayers();

                                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (!player->GetVehicle() && me->GetDistance2d(player) <= 30.0f && me->IsWithinLOSInMap(player))
                                        {
                                            me->SetReactState(REACT_AGGRESSIVE);
                                            AttackStart(player);
                                            me->CastSpell(me, SPELL_VENGEANCE_OF_VANCLEEF, false);
                                            events.ScheduleEvent(EVENT_BACKSLASH, urand(10000, 30000));

                                            if (eventHealthPct != 0)
                                            {
                                                events.ScheduleEvent(EVENT_DEFLECTION, urand(10000, 20000));
                                                events.ScheduleEvent(EVENT_SUMMON_ENFORCER, urand(10000, 30000));
                                            }
                                            else
                                                events.ScheduleEvent(EVENT_VENGEANCE_OF_VANCLEEF, urand(5000, 10000));

                                            EntryCheckPredicate pred(NPC_ROPE);
                                            summons.DoAction(ACTION_DESPAWN_ROPE, pred);
                                            return;
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_ATTACKERS_ON_SHIP, 500);
                            }
                            break;
                        case EVENT_CHECK_ATTACKERS:
                            {
                                if (me->GetReactState() == REACT_PASSIVE)
                                    EnterEvadeMode();
                            }
                            break;
                        case EVENT_BACKSLASH:
                            AddEncounterState(ENCOUNTER_STATE_BACKSLASH);
                            me->CastSpell(me, SPELL_DEADLY_BLADES, false);
                            events.ScheduleEvent(EVENT_BACKSLASH_DONE, 5000);
                            events.ScheduleEvent(EVENT_BACKSLASH, urand(30000, 40000));
                            break;
                        case EVENT_BACKSLASH_DONE:
                            ClearEncounterState(ENCOUNTER_STATE_BACKSLASH);
                            break;
                        case EVENT_SUMMON_ENFORCER:
                            me->CastSpell(me, SPELL_SUMMON_ENFORCER, false);
                            Talk(YELL_SUMMON_MINION);
                            events.ScheduleEvent(EVENT_SUMMON_BLOOD_WIZARD, 11000);
                            break;
                        case EVENT_SUMMON_BLOOD_WIZARD:
                            me->CastSpell(me, SPELL_SUMMON_BLOOD_WIZARD, false);
                            events.ScheduleEvent(EVENT_SUMMON_SHADOWGUARD, 11000);
                            break;
                        case EVENT_SUMMON_SHADOWGUARD:
                            me->CastSpell(me, SPELL_SUMMON_SHADOWGUARD, false);
                            events.ScheduleEvent(EVENT_SUMMON_ENFORCER, urand(25000, 50000));
                            break;
                        case EVENT_DEFLECTION:
                            me->CastSpell(me, SPELL_DEFLECTION, false);
                            events.ScheduleEvent(EVENT_DEFLECTION, urand(20000, 40000));
                            break;
                        case EVENT_VENGEANCE_OF_VANCLEEF:
                            me->CastSpell(me, SPELL_VENGEANCE_OF_VANCLEEF, false);
                            events.ScheduleEvent(EVENT_VENGEANCE_OF_VANCLEEF, urand(5000, 10000));
                            break;
                        case EVENT_ENABLE_FIRE:
                            {
                                for (int i = 0; i < 7; ++i)
                                    if (Creature* fire = ObjectAccessor::GetCreature(*me, fireLevel3GUID[i]))
                                        fire->CastSpell(fire, SPELL_FIERY_BLAZE, false);

                                for (int i = 0; i < 10; ++i)
                                    if (Creature* fire = ObjectAccessor::GetCreature(*me, fireLevel4GUID[i]))
                                        fire->CastSpell(fire, SPELL_FIERY_BLAZE, false);
                            }
                            break;
                        case EVENT_VANESSA_DIED_CAST_VISUAL:
                            Talk(YELL_DIED_2);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
                            me->CastSpell(me, SPELL_VANESSA_COSMETIC_BOMB_STATE, false);
                            events.ScheduleEvent(EVENT_VANESSA_DIED_EMOTE, 2000);
                            break;
                        case EVENT_VANESSA_DIED_EMOTE:
                            Talk(INFORM_DIED);
                            events.ScheduleEvent(EVENT_VANESSA_DIED_YELL, 4000);
                            break;
                        case EVENT_VANESSA_DIED_YELL:
                            Talk(YELL_DIED_3);
                            events.ScheduleEvent(EVENT_VANESSA_DIED, 1000);
                            break;
                        case EVENT_VANESSA_DIED:
                            AddEncounterState(ENCOUNTER_STATE_DIED);
                            me->CastSpell(me, SPELL_POWDER_EXPLOSION, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_vancleef_rope : public CreatureScript
{
    public:
        npc_vancleef_rope() : CreatureScript("npc_vancleef_rope") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_vancleef_ropeAI(creature);
        }

        struct npc_vancleef_ropeAI : public ScriptedAI
        {
            npc_vancleef_ropeAI(Creature* creature)
                : ScriptedAI(creature)
                , anchorGUID()
                , ropeId(0)
            { }

            enum
            {
                ACTION_START_MOVEMENT       = 1,
                ACTION_DONE_MOVEMENT        = 2,

                SPELL_ROPE_BEAM             = 43785,
                SPELL_CLICK_ME              = 95527,

                npc_vancleef_rope_ANCHOR    = 49552,
            };

            ObjectGuid anchorGUID;
            uint8 ropeId;

            void SetData(uint32 data, uint32 value)
            {
                if (data == TYPE_ROPE_ID)
                {
                    ropeId = value;

                    if (Creature* anchor = me->SummonCreature(npc_vancleef_rope_ANCHOR, Rope[ropeId].AnchorPos))
                    {
                        anchorGUID = anchor->GetGUID();
                        anchor->setActive(true);
                        anchor->CastSpell(me, SPELL_ROPE_BEAM, false);
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_DESPAWN_ROPE:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                            {
                                if (!vehicle->GetPassenger(0))
                                {
                                    me->DespawnOrUnsummon();

                                    if (Creature* anchor = Unit::GetCreature(*me, anchorGUID))
                                        anchor->DespawnOrUnsummon();
                                }
                            }
                        }
                        break;
                    case ACTION_START_MOVEMENT:
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->SetDisplayId(11686);
                        me->GetMotionMaster()->MoveSplinePath(ropeId, true, false, 20.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE_MOVEMENT), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_DONE_MOVEMENT:
                        {
                            me->RemoveAllAuras();
                            me->DespawnOrUnsummon();

                            if (Creature* anchor = Unit::GetCreature(*me, anchorGUID))
                                anchor->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool apply)
            {
                if (apply)
                {
                    me->RemoveAura(SPELL_CLICK_ME);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVEMENT), me->m_Events.CalculateTime(1000));
                }
            }
        };
};

class npc_vancleef_defias_enforcer : public CreatureScript
{
    public:
        npc_vancleef_defias_enforcer() : CreatureScript("npc_vancleef_defias_enforcer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BLOODBATH     = 1,

                SPELL_CHARGE        = 90928,
                SPELL_BLOODBATH     = 90925,
                SPELL_RECKLESSNESS  = 90929,
            };

            EventMap events;
            bool enrage;

            void Reset()
            {
                events.Reset();
                enrage = false;
            }

            void EnterCombat(Unit* who)
            {
                me->CastSpell(who, SPELL_CHARGE, false);
                events.ScheduleEvent(EVENT_BLOODBATH, urand(3000, 10000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= 25.0f && !enrage && !me->IsInEvadeMode())
                {
                    enrage = true;
                    me->CastSpell(me, SPELL_RECKLESSNESS, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_BLOODBATH)
                {
                    me->CastSpell(me->GetVictim(), SPELL_BLOODBATH, false);
                    events.ScheduleEvent(EVENT_BLOODBATH, urand(4000, 8000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_vancleef_defias_shadowguard : public CreatureScript
{
    public:
        npc_vancleef_defias_shadowguard() : CreatureScript("npc_vancleef_defias_shadowguard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SINISTER_STRIKE   = 1,
                EVENT_SHADOWSTEP        = 2,
                EVENT_WHIRLING_BLADES   = 3,

                SPELL_CAMOUFLAGE        = 90954,
                SPELL_EVASION           = 90958,
                SPELL_SINISTER_STRIKE   = 90951,
                SPELL_SHADOWSTEP        = 90956,
                SPELL_WHIRLING_BLADES   = 90960,
            };

            EventMap events;
            bool enrage;

            void Reset()
            {
                me->AddAura(SPELL_CAMOUFLAGE, me);
                events.Reset();
                enrage = false;
            }

            void EnterCombat(Unit* who)
            {
                me->AddThreat(who, 100500.0f);
                events.ScheduleEvent(EVENT_SHADOWSTEP, 1000);
                events.ScheduleEvent(EVENT_WHIRLING_BLADES, urand(3000, 5000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= 30.0f && !enrage && !me->IsInEvadeMode())
                {
                    enrage = true;
                    me->CastSpell(me, SPELL_EVASION, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SINISTER_STRIKE:
                            me->CastSpell(me->GetVictim(), SPELL_SINISTER_STRIKE, false);
                            events.ScheduleEvent(EVENT_SHADOWSTEP, urand(5000, 10000));
                            break;
                        case EVENT_SHADOWSTEP:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.f))
                                {
                                    me->CastSpell(target, SPELL_SHADOWSTEP, false);
                                    me->getThreatManager().resetAllAggro();
                                    AttackStart(target);
                                }

                                events.ScheduleEvent(EVENT_SINISTER_STRIKE, 500);
                            }
                            break;
                        case EVENT_WHIRLING_BLADES:
                            me->CastSpell(me->GetVictim(), SPELL_WHIRLING_BLADES, false);
                            events.ScheduleEvent(EVENT_WHIRLING_BLADES, urand(3000, 5000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_vancleef_defias_blood_wizard : public CreatureScript
{
    public:
        npc_vancleef_defias_blood_wizard() : CreatureScript("npc_vancleef_defias_blood_wizard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BLOODBOLT = 1,
                EVENT_BLOODWASH = 2,

                SPELL_RAGEZONE  = 90932,
                SPELL_BLOODBOLT = 90938,
                spell_vancleef_bloodwash = 90946,
            };

            EventMap events;
            bool enrage;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void Reset()
            {
                events.Reset();
                enrage = false;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_BLOODBOLT, urand(3000, 5000));
                events.ScheduleEvent(EVENT_BLOODWASH, urand(5000, 10000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!enrage && me->HealthBelowPctDamaged(30, damage))
                {
                    enrage = true;
                    me->CastSpell(me->GetVictim(), SPELL_RAGEZONE, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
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
                        case EVENT_BLOODBOLT:
                            me->CastSpell(me->GetVictim(), SPELL_BLOODBOLT, false);
                            events.ScheduleEvent(EVENT_BLOODBOLT, urand(3000, 5000));
                            break;
                        case EVENT_BLOODWASH:
                            me->CastSpell(me->ToTempSummon()->GetSummoner(), spell_vancleef_bloodwash, false);
                            events.ScheduleEvent(EVENT_BLOODWASH, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

//  TODO: hack!
class spell_vancleef_bloodwash : public SpellScriptLoader
{
    public:
        spell_vancleef_bloodwash() : SpellScriptLoader("spell_vancleef_bloodwash") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            enum
            {
                SPELL_BLOODBATH_TRIGGER = 90923,
            };

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster->GetVictim(), SPELL_BLOODBATH_TRIGGER, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_vancleef_backslash_targeting : public SpellScriptLoader
{
    public:
        spell_vancleef_backslash_targeting() : SpellScriptLoader("spell_vancleef_backslash_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
                    caster->Attack(target, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};


void AddSC_boss_vanessa_vancleef()
{
    new boss_vanessa_vancleef();
    new npc_vancleef_rope();
    new npc_vancleef_defias_enforcer();
    new npc_vancleef_defias_shadowguard();
    new npc_vancleef_defias_blood_wizard();

    new spell_vancleef_bloodwash();
    new spell_vancleef_backslash_targeting();
}

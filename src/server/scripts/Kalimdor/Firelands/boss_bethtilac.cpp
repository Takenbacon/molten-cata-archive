#include "firelands.h"
#include "MoveSplineInit.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "Vehicle.h"

enum eEvents
{
    // AI
    EVENT_CHASE_PLAYER                              = 1,
    // Beth'tilac
    EVENT_BETHTILAC_MOVE_TO_WEB                     = 10,
    EVENT_BETHTILAC_SUMMON_SPINNER_INFORM           = 11,
    EVENT_BETHTILAC_SUMMON_SPINNER                  = 12,
    EVENT_BETHTILAC_VENOM_RAIN                      = 13,
    EVENT_BETHTILAC_EMBER_FLARE                     = 14,
    EVENT_BETHTILAC_CHECK_ENERGY                    = 15,
    EVENT_BETHTILAC_SMOLDERING_DEVASTATION          = 16,
    EVENT_BETHTILAC_SMOLDERING_DEVASTATION_DONE     = 17,
    EVENT_BETHTILAC_REMOVE_DEVASTATION_FLAME        = 18,
    EVENT_BETHTILAC_MOVE_TO_DESCEND_LOCALE          = 19,
    EVENT_BETHTILAC_SUMMON_DESCEND_LOCALE           = 20,
    EVENT_BETHTILAC_REACH_DESCEND_LOCALE            = 21,
    EVENT_BETHTILAC_SUMMON_DRONE                    = 22,
    EVENT_BETHTILAC_SUMMON_SPIDERLING               = 23,
    EVENT_BETHTILAC_RESET_CONSUME                   = 24,
    EVENT_BETHTILAC_SET_VALID_HOST                  = 25,
    EVENT_BETHTILAC_FRENZY                          = 26,
    EVENT_BETHTILAC_THE_WIDOWS_KISS                 = 27,
    EVENT_BETHTILAC_CHECK_PLAYERS_AREA              = 28,
    // Cinderweb Spinner
    EVENT_SPINNER_BURNING_ACID                      = 10,
    EVENT_SPINNER_SUMMON_DESCEND_LOCALE             = 11,
    EVENT_SPINNER_MOVE_TO_DESCEND_LOCALE            = 12,
    EVENT_SPINNER_REACH_DESCEND_LOCALE              = 13,
    EVENT_SPINNER_REACH_GROUND                      = 14,
    EVENT_SPINNER_FIERY_WEB_SPIN                    = 15,
    // Cinderweb Drone
    EVENT_DRONE_SUMMON_RISE_LOCALE                  = 10,
    EVENT_DRONE_MOVE_RISE_LOCALE                    = 11,
    EVENT_DRONE_BOILING_SPATTER                     = 12,
    EVENT_DRONE_REACH_WEB                           = 13,
    EVENT_DRONE_SUMMON_DESCEND_LOCALE               = 14,
    EVENT_DRONE_MOVE_DOWN                           = 15,
    EVENT_DRONE_MOVE_RISE_LOCALE_SUMMON_POSITION    = 16,
    EVENT_DRONE_BURNING_ACID                        = 17,
    EVENT_DRONE_RESET_CONSUME                       = 18,
    EVENT_DRONE_CHECK_ENERGY                        = 19,
    EVENT_DRONE_FIXATE                              = 20,
    // Cinderweb Spiderling
    EVENT_SPIDERLING_JUMP_TO_BATTLE                 = 10,
    EVENT_SPIDERLING_START_BATTLE                   = 11,
    EVENT_SPIDERLING_CHASE                          = 12,
    EVENT_SPIDERLING_SEEPING_VENOM                  = 13,
    // Spiderweb Filament
    EVENT_FILAMENT_MOVE_TO_WEB_START                = 10,
    EVENT_FILAMENT_MOVE_TO_WEB_DONE                 = 11,
    // Web Rip
    EVENT_RIP_FIERY_WEB_SILK                        = 10,
    EVENT_RIP_METEOR_BURN                           = 11,
};

enum eSpells
{
    // Beth'tilac
    SPELL_BETHTILAC_WEB                             = 98570,
    SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL       = 100535,
    SPELL_BETHTILAC_RIDE_VEHICLE_TO_WEB             = 99372,
    SPELL_BETHTILAC_VALID_HOST_1                    = 97021,
    SPELL_BETHTILAC_VALID_HOST_2                    = 101043,
    SPELL_BETHTILAC_VALID_HOST_3                    = 101039,
    SPELL_BETHTILAC_VALID_HOST_4                    = 101046,
    SPELL_BETHTILAC_VALID_HOST_5                    = 101513,
    SPELL_BETHTILAC_ENERGIZE_POWER_BURN             = 99191,
    SPELL_BETHTILAC_ZERO_MANA_REGEN                 = 96301,
    SPELL_BETHTILAC_SUMMON_DRONE                    = 98878,
    SPELL_BETHTILAC_SUMMON_SPINNER                  = 98872,
    SPELL_BETHTILAC_SUMMON_SPIDERLING               = 98895,
    SPELL_BETHTILAC_SUMMON_BANELING                 = 100053,
    SPELL_BETHTILAC_CONSUME                         = 99857,
    SPELL_BETHTILAC_DESCEND                         = 99097,
    SPELL_BETHTILAC_SMOLDERING_DEVASTATION          = 99052,
    SPELL_BETHTILAC_SMOLDERING_DEVASTATION_DUMMY    = 99048,
    SPELL_BETHTILAC_SUMMON_DESCEND_LOCALE           = 99095,
    SPELL_BETHTILAC_VENOM_RAIN                      = 99333,
    SPELL_BETHTILAC_EMBER_FLARE_GROUND              = 99859,
    SPELL_BETHTILAC_EMBER_FLARE_WEB                 = 98934,
    SPELL_BETHTILAC_FRENZY                          = 99497,
    SPELL_BETHTILAC_THE_WIDOWS_KISS                 = 99476,
    SPELL_BETHTILAC_FLAME_1                         = 99039,
    SPELL_BETHTILAC_FLAME_2                         = 99042,
    SPELL_BETHTILAC_FLAME_3                         = 99043,
    SPELL_BETHTILAC_CHEATER_BURNING                 = 98950,
    // Cinderweb Drone
    SPELL_DRONE_CONSUME                             = 99304,
    SPELL_DRONE_LIFT_OFF                            = 98737,
    SPELL_DRONE_DESCEND_LOCALE_RIDE_VEHICLE         = 99444,
    SPELL_DRONE_POUNCE                              = 99273,
    SPELL_DRONE_SUMMON_RISE_LOCALE                  = 98738,
    SPELL_DRONE_RISE_LOCALE_RID_VEHICLE             = 98691,
    SPELL_DRONE_LEECH_VENOM                         = 99411,
    SPELL_DRONE_SUMMON_DESCEND_LOCALE               = 99437,
    SPELL_DRONE_SPIDERWEB_FILAMENT                  = 98623,
    SPELL_DRONE_ENERGIZE_POWER_BURN                 = 99211,
    SPELL_DRONE_BOILING_SPATTER                     = 99463,
    SPELL_DRONE_BURNING_ACID                        = 99934,
    SPELL_DRONE_FIXATE                              = 99559,
    // Cinderweb Spinner
    SPELL_SPINNER_INVIS                             = 98929,
    SPELL_SPINNER_SUMMON_EGG_SATCHEL                = 97118,
    SPELL_SPINNER_CREEPER                           = 98858,
    SPELL_SPINNER_TEMPERAMENT                       = 98958,
    SPELL_SPINNER_VISUAL_EGG_SATCHEL                = 98924,
    SPELL_SPINNER_VISUAL_SPIDERWEB_FILAMENT         = 97182,
    SPELL_SPINNER_SUMMON_DESCEND_LOCALE             = 98850,
    SPELL_SPINNER_RIDE_VEHICLE_DESCEND_LOCALE       = 98853,
    SPELL_SPINNER_CLEAR_SPIDERWEB_FILAMENT          = 98997,
    SPELL_SPINNER_SUMMON_SPIDERWEB_FILAMENT         = 98148,
    SPELL_SPINNER_BURNING_ACID                      = 98471,
    SPELL_SATCHEL_VISUAL_SPIDERWEB_FILAMENT         = 97196,
    SPELL_SPINNER_FIERY_WEB_SPIN                    = 97202,
    // Cinderweb Spiderling
    SPELL_SPIDERLING_SEEPING_VENOM                  = 99130,
    // Spiderweb Filament
    SPELL_FILAMENT_VISUAL_SPIDERWEB_FILAMENT        = 98149,
    SPELL_FILAMENT_VISUAL_WEB                       = 98153,
    // Web Rip
    SPELL_RIP_QUAKE                                 = 99591,
    SPELL_RIP_FIERY_WEB_SILK                        = 100048,
    SPELL_RIP_METEOR_BURN                           = 99133,
    SPELL_RIP_PERMISSION                            = 99594,
};

enum eCreatures
{
    NPC_LIFT_OFF                                    = 53529,
    NPC_CRACKLING_FLAME                             = 53433,
    NPC_SPIDERLING_STALKER                          = 53178,
    NPC_EGG_SATCHEL                                 = 52528,
    NPC_SPINNER_DESCEND_LOCALE                      = 53361,
    NPC_SPIDERWEB_FILAMENT                          = 53082,
    NPC_WEB_RIP                                     = 53474,
    NPC_BETHTILAC_DESCEND_LOCALE                    = 53467,
    NPC_CINDERWEB_SPIDERLING                        = 52447,
    NPC_ENGORGED_BROODLING                          = 53745,
    NPC_DRONE_RISE_LOCALE                           = 53281,
    NPC_DRONE_DESCEND_LOCALE                        = 53552,
};

enum eTexts
{
    BETHTILAC_EMOTE_SUMMON_SPIDERLINGS              = 0,
    BETHTILAC_EMOTE_SUMMON_SPINNERS                 = 1,
    BETHTILAC_EMOTE_SUMMON_DRONE                    = 2,
    BETHTILAC_EMOTE_SMOLDERING_DEVASTATION          = 3,
    BETHTILAC_EMOTE_KILL_CHEATER                    = 4,
};

enum eMisc
{
    ACTION_RESPAWN                                  = 1,
    ACTION_INFORM_CONSUME                           = 2,
    ACTION_DEATH_FROM_ABOVE_FAIL                    = 3,

    TYPE_DESPAWN_DRONE_GUID                         = 1,
    TYPE_SPAWN_DRONE_GUID                           = 2,
    TYPE_SPIDERLING_ID                              = 3,
    TYPE_PHASE_ID                                   = 4,
    TYPE_DEATH_FROM_ABOVE                           = 5,

    DATA_PHASE_WEB                                  = 0,
    DATA_PHASE_GROUND                               = 1,
};

#define POSITION_GOUND_Z_MIN                        75.0f
#define POSITION_GOUND_Z                            80.0f
#define POSITION_WEB_Z_LOW                          108.0f
#define POSITION_WEB_Z_HIGH                         115.0f

const Position LiftOffSP                            = {58.0035f, 379.474f, 110.161f, 3.94444f};

const Position WebSP                                = {64.5955f, 388.533f, 112.169f, 1.36136f};

const Position FilamentSP                           = {57.8592f, 384.181f, 109.49f, 1.36136f};

const Position WebRipSP                             = {61.8056f, 389.51f, 144.631f, 0.0f};

const Position MoveToDescent                        = {57.8592f, 384.181f, 110.19f, 0.5199f};

const Position BethtilacDescentSP                   = {64.5955f, 388.533f, 90.0f, 3.735f};

const Position BethtilacDescentExit                 = {64.5955f, 388.533f, 75.128f, 3.735f};

const Position BethtilacDroneSummoner               = {4.66146f, 484.189f, 79.1088f, 5.65487f};

const Position BethtilacSpiderlingSummonerSP[3]=
{
    { 134.87f, 359.465f, 85.5022f, 3.50811f   },
    { 97.9861f, 451.188f, 86.2171f, 3.735f    },
    { 23.1198f, 296.748f, 82.7261f, 0.855211f },
};

const Position BethtilacSpinnerSummonerSP[5]=
{
    { 45.1719f, 406.601f, 110.723f, 3.49066f },
    { 73.276f, 372.05f, 110.493f, 3.49066f   },
    { 61.0295f, 405.193f, 110.31f, 3.49066f  },
    { 56.7691f, 368.255f, 110.758f, 3.49066f },
    { 43.1927f, 379.504f, 110.86f, 3.49066f  },
};

const Position SpiderlingJumpSP[2]=
{
    {109.548f, 366.415f, 76.5473f, 0.0f},
    {84.6825f, 441.42f, 76.4981f, 0.0f},
};

const Position DroneRiseLocale[31]=
{
    { 38.7891f, 357.248f, 74.421f, 0.0f },
    {  31.017f, 377.44f,  74.168f, 0.0f },
    { 17.3014f, 374.747f, 74.073f, 0.0f },
    { 34.0887f, 430.416f, 74.601f, 0.0f },
    {  25.361f, 435.151f, 74.198f, 0.0f },
    { 33.8345f, 440.704f, 74.013f, 0.0f },
    { 33.5604f, 426.648f, 74.48f,  0.0f },
    { 40.9769f, 423.076f, 74.991f, 0.0f },
    { 61.1486f, 427.779f, 74.803f, 0.0f },
    { 51.6211f, 435.429f, 74.267f, 0.0f },
    { 53.5423f, 425.059f, 74.739f, 0.0f },
    { 22.0762f, 416.24f,  74.759f, 0.0f },
    { 39.0493f, 403.323f, 74.612f, 0.0f },
    { 48.4416f, 371.022f, 74.572f, 0.0f },
    { 51.3722f, 351.066f, 74.353f, 0.0f },
    { 68.3983f, 353.439f, 74.001f, 0.0f },
    { 74.2976f, 345.614f, 74.416f, 0.0f },
    { 67.1824f, 346.079f, 74.445f, 0.0f },
    { 81.2524f, 367.536f, 74.39f,  0.0f },
    { 89.0639f, 374.492f, 74.286f, 0.0f },
    { 93.3079f, 391.207f, 74.209f, 0.0f },
    { 93.8044f, 384.241f, 74.284f, 0.0f },
    { 76.3546f, 400.25f,  74.861f, 0.0f },
    { 72.7024f, 421.87f,  74.299f, 0.0f },
    { 72.0137f, 429.975f, 74.613f, 0.0f },
    { 58.8485f, 410.743f, 74.116f, 0.0f },
    { 58.5037f, 422.471f, 74.544f, 0.0f },
    { 80.8953f, 328.89f,  74.711f, 0.0f },
    { 62.6817f, 322.824f, 74.225f, 0.0f },
    { 14.0431f, 423.883f, 74.52f,  0.0f },
    { 47.7317f, 320.444f, 74.592f, 0.0f },
};

const uint32 ValidHostSpell[5]=
{
    SPELL_BETHTILAC_VALID_HOST_1,
    SPELL_BETHTILAC_VALID_HOST_2,
    SPELL_BETHTILAC_VALID_HOST_3,
    SPELL_BETHTILAC_VALID_HOST_4,
    SPELL_BETHTILAC_VALID_HOST_5,
};

class boss_bethtilac : public CreatureScript
{
    public:
        boss_bethtilac() : CreatureScript("boss_bethtilac") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new ai_impl(creature);
        }

    public:
        struct ai_impl : public BossAI
        {
            ai_impl(Creature* creature) : BossAI(creature, DATA_BETHTILAC) { }

            typedef GuidList DroneList;

            DroneList const & GetDrones() const
            {
                return drones;
            }

    private:
            DroneList drones;
            std::map<ObjectGuid, uint8> exploiters;
            ObjectGuid liftOffGUID;
            ObjectGuid webGUID;
            ObjectGuid webRipGUID;
            ObjectGuid spinnerSummonerGUID[5];
            ObjectGuid spiderlingSummonerGUID[3];
            ObjectGuid droneSummonerGUID;
            uint8 devastationId;
            uint8 spiderlingId;
            uint8 spinnerId;
            bool onGround;
            bool canConsume;
            bool deathFromAbove;

            void InitializeAI()
            {
                SetCombatMovement(false);
                me->SetMaxPower(POWER_MANA, 8200);
                me->SetPower(POWER_MANA, 8200);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_POWER_BURN, true);

                if (Creature* lift = me->SummonCreature(NPC_LIFT_OFF, LiftOffSP))
                    liftOffGUID = lift->GetGUID();

                if (Creature* web = me->SummonCreature(NPC_CRACKLING_FLAME, WebSP))
                {
                    web->setActive(true);
                    web->CastSpell(web, SPELL_BETHTILAC_WEB, false);
                }

                if (Creature* web = me->SummonCreature(NPC_CRACKLING_FLAME, FilamentSP))
                {
                    web->setActive(true);
                    webGUID = web->GetGUID();
                    me->CastSpell(web, SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL, false);
                }

                if (Creature* webRip = me->SummonCreature(NPC_WEB_RIP, WebRipSP))
                    webRipGUID = webRip->GetGUID();

                if (Creature* stalker = me->SummonCreature(NPC_SPIDERLING_STALKER, BethtilacDroneSummoner))
                    droneSummonerGUID = stalker->GetGUID();

                for (int i = 0; i < 3; ++i)
                    if (Creature* stalker = me->SummonCreature(NPC_SPIDERLING_STALKER, BethtilacSpiderlingSummonerSP[i]))
                        spiderlingSummonerGUID[i] = stalker->GetGUID();

                for (int i = 0; i < 5; ++i)
                    if (Creature* stalker = me->SummonCreature(NPC_SPIDERLING_STALKER, BethtilacSpinnerSummonerSP[i]))
                        spinnerSummonerGUID[i] = stalker->GetGUID();

                std::random_shuffle(spinnerSummonerGUID, spinnerSummonerGUID + 5);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                drones.clear();
                exploiters.clear();
                devastationId = 0;
                spiderlingId = 0;
                spinnerId = 0;
                onGround = false;
                canConsume = false;
                deathFromAbove = true;
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
                me->CastSpell(me, SPELL_BETHTILAC_ZERO_MANA_REGEN, false);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RIP_PERMISSION);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome()
            {
                if (Creature* web = ObjectAccessor::GetCreature(*me, webGUID))
                    me->CastSpell(web, SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL, false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RESPAWN:
                        {
                            me->SetVisible(true);
                            me->SetReactState(REACT_AGGRESSIVE);

                            if (Creature* web = ObjectAccessor::GetCreature(*me, webGUID))
                                me->CastSpell(web, SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL, false);
                        }
                        break;
                    case ACTION_INFORM_CONSUME:
                        {
                            if (canConsume)
                            {
                                canConsume = false;
                                me->CastSpell((Unit*)NULL, SPELL_BETHTILAC_CONSUME, false);
                                events.ScheduleEvent(EVENT_BETHTILAC_RESET_CONSUME, 1500);
                            }
                        }
                        break;
                    case ACTION_DEATH_FROM_ABOVE_FAIL:
                        deathFromAbove = false;
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                switch (type)
                {
                    case TYPE_SPAWN_DRONE_GUID:
                        {
                            if (!onGround)
                                drones.push_back(guid);
                        }
                        break;
                    case TYPE_DESPAWN_DRONE_GUID:
                        {
                            if (!onGround)
                                drones.remove(guid);
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_PHASE_ID:
                        return onGround ? DATA_PHASE_GROUND : DATA_PHASE_WEB;
                    case TYPE_DEATH_FROM_ABOVE:
                        return uint8(deathFromAbove);
                }

                return 0;
            }

            void EnterEvadeMode()
            {
                if (Creature* webRip = ObjectAccessor::GetCreature(*me, webRipGUID))
                    if (webRip->IsAIEnabled())
                        webRip->AI()->EnterEvadeMode();

                me->ExitVehicle();
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                BossAI::EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_LIFT_OFF:
                    case NPC_CRACKLING_FLAME:
                    case NPC_SPIDERLING_STALKER:
                    case NPC_WEB_RIP:
                        return;
                    case NPC_EGG_SATCHEL:
                    case NPC_SPIDERWEB_FILAMENT:
                    case NPC_SPINNER_DESCEND_LOCALE:
                        summons.Summon(summoned);
                        return;
                    case NPC_BETHTILAC_DESCEND_LOCALE:
                        summoned->SetFacingTo(BethtilacDescentSP.GetOrientation());
                        summoned->CastSpell(me, SPELL_BETHTILAC_DESCEND, false);
                        return;
                    case NPC_CINDERWEB_SPIDERLING:
                        {
                            if (summoned->IsAIEnabled())
                                summoned->AI()->SetData(TYPE_SPIDERLING_ID, spiderlingId);
                        }
                        break;
                    case NPC_ENGORGED_BROODLING:
                        {
                            if (summoned->IsAIEnabled())
                                summoned->AI()->SetData(TYPE_SPIDERLING_ID, spiderlingId);
                        }
                        break;
                }

                summoned->SetInCombatWithZone();
                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

                if (Creature* lift = ObjectAccessor::GetCreature(*me, liftOffGUID))
                {
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                    me->CastSpell(lift, SPELL_BETHTILAC_RIDE_VEHICLE_TO_WEB, false);
                    events.ScheduleEvent(EVENT_BETHTILAC_CHECK_PLAYERS_AREA, 1000);
                    events.ScheduleEvent(EVENT_BETHTILAC_MOVE_TO_WEB, 2000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                drones.clear();
                exploiters.clear();
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RIP_PERMISSION);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (Creature* webRip = ObjectAccessor::GetCreature(*me, webRipGUID))
                    if (webRip->IsAIEnabled())
                        webRip->AI()->EnterEvadeMode();
            }

            Unit* GetVictim()
            {
                if (Unit* target = me->GetVictim())
                    if (((!onGround && target->GetPositionZ() > POSITION_WEB_Z_LOW) ||
                        (onGround && target->GetPositionZ() < POSITION_GOUND_Z)) &&
                        target->GetTypeId() == TYPEID_PLAYER)
                        return target;

                if (me->GetReactState() == REACT_AGGRESSIVE)
                {
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->getThreatManager().resetAllAggro();
                }

                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                    if (((!onGround && target->GetPositionZ() > POSITION_WEB_Z_LOW) ||
                        (onGround && target->GetPositionZ() < POSITION_GOUND_Z)) &&
                        target->GetTypeId() == TYPEID_PLAYER)
                    {
                        me->AddThreat(target, 100.f);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->Attack(target, true);
                        return target;
                    }

                return NULL;
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BETHTILAC_MOVE_TO_WEB:
                            {
                                if (Creature* web = ObjectAccessor::GetCreature(*me, webGUID))
                                    web->RemoveAura(SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL);

                                if (Creature* webRip = ObjectAccessor::GetCreature(*me, webRipGUID))
                                    webRip->SetInCombatWithZone();

                                me->SetCanFly(false);
                                me->SetDisableGravity(false);
                                me->CastSpell(me, SPELL_BETHTILAC_ENERGIZE_POWER_BURN, false);
                                events.ScheduleEvent(EVENT_CHASE_PLAYER, 500);
                                events.ScheduleEvent(EVENT_BETHTILAC_VENOM_RAIN, 3000);
                                events.ScheduleEvent(EVENT_BETHTILAC_EMBER_FLARE, 6000);
                                events.ScheduleEvent(EVENT_BETHTILAC_CHECK_ENERGY, 1000);
                                events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPINNER, 1000);
                                events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPINNER_INFORM, 1000);
                                events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_DRONE, urand(10000, 20000));
                                events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPIDERLING, urand(5000, 10000));
                                events.ScheduleEvent(EVENT_BETHTILAC_SET_VALID_HOST, 10000);
                            }
                            break;
                        case EVENT_BETHTILAC_SET_VALID_HOST:
                            {
                                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        if (target->GetTypeId() == TYPEID_PLAYER)
                                        {
                                            if (Vehicle* vehicle = target->GetVehicleKit())
                                                if (vehicle->GetPassenger(0))
                                                    continue;

                                            target->RemoveAurasByType(SPELL_AURA_SET_VEHICLE_ID);
                                            me->CastSpell(target, ValidHostSpell[urand(0, 4)], false);
                                        }

                                events.ScheduleEvent(EVENT_BETHTILAC_SET_VALID_HOST, urand(15000, 30000));
                            }
                            break;
                        case EVENT_BETHTILAC_SUMMON_SPINNER_INFORM:
                            Talk(BETHTILAC_EMOTE_SUMMON_SPINNERS);
                            break;
                        case EVENT_BETHTILAC_SUMMON_SPINNER:
                            {
                                if (Creature* stalker = ObjectAccessor::GetCreature(*me, spinnerSummonerGUID[spinnerId]))
                                    stalker->CastSpell(stalker, SPELL_BETHTILAC_SUMMON_SPINNER, false, NULL, NULL, me->GetGUID());

                                ++spinnerId;

                                if (spinnerId == 5)
                                {
                                    spinnerId = 0;
                                    std::random_shuffle(spinnerSummonerGUID, spinnerSummonerGUID + 5);
                                }
                                else
                                    events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPINNER, urand(3000, 7000));
                            }
                            break;
                        case EVENT_BETHTILAC_SUMMON_DRONE:
                            {
                                if (Creature* stalker = ObjectAccessor::GetCreature(*me, droneSummonerGUID))
                                    stalker->CastSpell(stalker, SPELL_BETHTILAC_SUMMON_DRONE, false, NULL, NULL, me->GetGUID());

                                Talk(BETHTILAC_EMOTE_SUMMON_DRONE);
                                events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_DRONE, urand(35000, 70000));
                            }
                            break;
                        case EVENT_BETHTILAC_SUMMON_SPIDERLING:
                            {
                                spiderlingId = urand(0, 2);

                                if (Creature* stalker = ObjectAccessor::GetCreature(*me, spiderlingSummonerGUID[spiderlingId]))
                                {
                                    if (IsHeroic())
                                        stalker->CastSpell(stalker, SPELL_BETHTILAC_SUMMON_BANELING, false, NULL, NULL, me->GetGUID());

                                    stalker->CastSpell(stalker, SPELL_BETHTILAC_SUMMON_SPIDERLING, false, NULL, NULL, me->GetGUID());
                                }

                                Talk(BETHTILAC_EMOTE_SUMMON_SPIDERLINGS);
                                events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPIDERLING, 30000);
                            }
                            break;
                        case EVENT_BETHTILAC_CHECK_ENERGY:
                            {
                                if (!me->GetPower(POWER_MANA))
                                {
                                    me->RemoveAura(SPELL_BETHTILAC_ENERGIZE_POWER_BURN);
                                    events.ScheduleEvent(EVENT_BETHTILAC_SMOLDERING_DEVASTATION, 250);
                                }
                                else
                                    events.ScheduleEvent(EVENT_BETHTILAC_CHECK_ENERGY, 1000);
                            }
                            break;
                        case EVENT_BETHTILAC_SMOLDERING_DEVASTATION:
                            Talk(BETHTILAC_EMOTE_SMOLDERING_DEVASTATION);
                            ++devastationId;
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell(me, SPELL_BETHTILAC_SMOLDERING_DEVASTATION, false);
                            events.Reset();
                            events.ScheduleEvent(EVENT_BETHTILAC_CHECK_PLAYERS_AREA, 1000);
                            events.ScheduleEvent(EVENT_BETHTILAC_REMOVE_DEVASTATION_FLAME, 10000);
                            events.ScheduleEvent(EVENT_BETHTILAC_SMOLDERING_DEVASTATION_DONE, 12000);
                            break;
                        case EVENT_BETHTILAC_REMOVE_DEVASTATION_FLAME:
                            me->RemoveAura(SPELL_BETHTILAC_SMOLDERING_DEVASTATION_DUMMY);
                            break;
                        case EVENT_BETHTILAC_SMOLDERING_DEVASTATION_DONE:
                            {
                                if (devastationId < 3)
                                {
                                    me->CastSpell(me, SPELL_BETHTILAC_ENERGIZE_POWER_BURN, false);
                                    events.ScheduleEvent(EVENT_CHASE_PLAYER, 500);
                                    events.ScheduleEvent(EVENT_BETHTILAC_VENOM_RAIN, 3000);
                                    events.ScheduleEvent(EVENT_BETHTILAC_EMBER_FLARE, 6000);
                                    events.ScheduleEvent(EVENT_BETHTILAC_CHECK_ENERGY, 1000);
                                    events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPINNER, 1000);
                                    events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPINNER_INFORM, 1000);
                                    events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_DRONE, urand(10000, 20000));
                                    events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_SPIDERLING, urand(5000, 10000));
                                    events.ScheduleEvent(EVENT_BETHTILAC_SET_VALID_HOST, 10000);
                                }
                                else
                                {
                                    events.Reset();
                                    me->CastSpell(me, SPELL_BETHTILAC_FRENZY, false);
                                    me->GetMotionMaster()->MovePoint(0, MoveToDescent);
                                    events.ScheduleEvent(EVENT_BETHTILAC_CHECK_PLAYERS_AREA, 1000);
                                    events.ScheduleEvent(EVENT_BETHTILAC_MOVE_TO_DESCEND_LOCALE, me->GetSplineDuration());
                                }
                            }
                            break;
                        case EVENT_BETHTILAC_MOVE_TO_DESCEND_LOCALE:
                            me->StopMoving();
                            me->SetFacingTo(MoveToDescent.GetOrientation());
                            events.ScheduleEvent(EVENT_BETHTILAC_SUMMON_DESCEND_LOCALE, 500);
                            break;
                        case EVENT_BETHTILAC_SUMMON_DESCEND_LOCALE:
                            {
                                if (Creature* web = ObjectAccessor::GetCreature(*me, webGUID))
                                    me->CastSpell(web, SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL, false);

                                me->CastSpell(BethtilacDescentSP, SPELL_BETHTILAC_SUMMON_DESCEND_LOCALE, false);
                                events.ScheduleEvent(EVENT_BETHTILAC_REACH_DESCEND_LOCALE, 2500);
                            }
                            break;
                        case EVENT_BETHTILAC_REACH_DESCEND_LOCALE:
                            {
                                if (Creature* web = ObjectAccessor::GetCreature(*me, webGUID))
                                    web->RemoveAura(SPELL_BETHTILAC_SPIDERWEB_FILAMENT_VISUAL);

                                onGround = true;
                                drones.clear();
                                drones.push_back(me->GetGUID());
                                events.ScheduleEvent(EVENT_CHASE_PLAYER, 500);
                                events.ScheduleEvent(EVENT_BETHTILAC_RESET_CONSUME, 1000);
                                events.ScheduleEvent(EVENT_BETHTILAC_EMBER_FLARE, 6000);
                                events.ScheduleEvent(EVENT_BETHTILAC_FRENZY, 5000);
                                events.ScheduleEvent(EVENT_BETHTILAC_THE_WIDOWS_KISS, urand(25000, 50000));
                            }
                            break;
                        case EVENT_BETHTILAC_VENOM_RAIN:
                            {
                                if (me->GetReactState() == REACT_PASSIVE)
                                    me->CastSpell((Unit*)NULL, SPELL_BETHTILAC_VENOM_RAIN, false);

                                events.ScheduleEvent(EVENT_BETHTILAC_VENOM_RAIN, 3000);
                            }
                            break;
                        case EVENT_BETHTILAC_EMBER_FLARE:
                            me->CastSpell((Unit*)NULL, onGround ? SPELL_BETHTILAC_EMBER_FLARE_GROUND : SPELL_BETHTILAC_EMBER_FLARE_WEB, false);
                            events.ScheduleEvent(EVENT_BETHTILAC_EMBER_FLARE, 6000);
                            break;
                        case EVENT_BETHTILAC_RESET_CONSUME:
                            canConsume = true;
                            break;
                        case EVENT_BETHTILAC_FRENZY:
                            me->CastSpell(me, SPELL_BETHTILAC_FRENZY, false);
                            events.ScheduleEvent(EVENT_BETHTILAC_FRENZY, 5000);
                            break;
                        case EVENT_BETHTILAC_THE_WIDOWS_KISS:
                            me->CastSpell(me->GetVictim(), SPELL_BETHTILAC_THE_WIDOWS_KISS, false);
                            events.ScheduleEvent(EVENT_BETHTILAC_THE_WIDOWS_KISS, urand(25000, 50000));
                            break;
                        case EVENT_CHASE_PLAYER:
                            {
                                if (Unit* target = GetVictim())
                                {
                                    if (!me->IsWithinMeleeRange(target))
                                    {
                                        float x, y, z;
                                        target->GetNearPoint2D(x, y, 1.0f, target->GetAngle(me));
                                        z = me->GetMap()->GetHeight(x, y, onGround ? POSITION_GOUND_Z : POSITION_WEB_Z_HIGH, true, 20.0f);
                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z, false);
                                        init.SetFacing(target);
                                        init.Launch();
                                    }
                                }
                                else
                                {
                                    if (me->isMoving())
                                        me->StopMoving();

                                    if (onGround)
                                        EnterEvadeMode();
                                }

                                events.ScheduleEvent(EVENT_CHASE_PLAYER, 250);
                            }
                            break;
                        case EVENT_BETHTILAC_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer(*me, itr->first))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());
                                        float dist = target->GetExactDist2dSq(62.f, 387.f);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || dist > 15000.f) && !target->GetVehicle() && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(BETHTILAC_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_BETHTILAC_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_BETHTILAC_CHEATER_BURNING))
                                                aura->SetDuration(5000);
                                        }
                                    }

                                    itr = exploiters.erase(itr);
                                }

                                ThreatContainer::StorageType const & threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());
                                        float dist = target->GetExactDist2dSq(62.f, 387.f);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || dist > 15000.f) && !target->GetVehicle() && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                exploiters.insert(std::make_pair(target->GetGUID(), 2));
                                    }
                                }

                                events.ScheduleEvent(EVENT_BETHTILAC_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_bethtilac_web_rip : public CreatureScript
{
    public:
        npc_bethtilac_web_rip() : CreatureScript("npc_bethtilac_web_rip") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_bethtilac_web_ripAI (creature);
        }

        struct npc_bethtilac_web_ripAI : public ScriptedAI
        {
            npc_bethtilac_web_ripAI(Creature* creature) : ScriptedAI(creature), summons(creature) { }

            EventMap events;
            SummonList summons;

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_RIP_QUAKE, false);
                events.ScheduleEvent(EVENT_RIP_FIERY_WEB_SILK, 1000);
                events.ScheduleEvent(EVENT_RIP_METEOR_BURN, 10000);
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
                        case EVENT_RIP_FIERY_WEB_SILK:
                            me->CastSpell((Unit*)NULL, SPELL_RIP_FIERY_WEB_SILK, false);
                            events.ScheduleEvent(EVENT_RIP_FIERY_WEB_SILK, 1000);
                            break;
                        case EVENT_RIP_METEOR_BURN:
                            me->CastSpell((Unit*)NULL, SPELL_RIP_METEOR_BURN, false);
                            events.ScheduleEvent(EVENT_RIP_METEOR_BURN, urand(7000, 21000));
                            break;
                    }
                }
            }
        };
};

struct npc_bethtilac_land_minionAI : public ScriptedAI
{
    protected:
        npc_bethtilac_land_minionAI(Creature* creature) : ScriptedAI(creature) { }

    public:
        EventMap events;

        void _Reset()
        {
            events.Reset();
        }

        virtual void DoExtraEvent(uint32 eventId) = 0;

        void ChasePlayer()
        {
            if (Unit* target = GetVictim())
            {
                if (!me->IsWithinMeleeRange(target))
                {
                    float x, y, z;
                    target->GetNearPoint2D(x, y, 1.0f, target->GetAngle(me));
                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(x, y, z, false);
                    init.SetFacing(target);
                    init.Launch();
                }
            }
            else if (me->isMoving())
                me->StopMoving();
        }

        Unit* GetVictim()
        {
            if (Unit* target = me->GetVictim())
                if (target->GetPositionZ() < POSITION_GOUND_Z && !target->GetTransGUID() && target->GetTypeId() == TYPEID_PLAYER)
                    return target;

            if (me->GetReactState() == REACT_AGGRESSIVE)
            {
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                me->getThreatManager().resetAllAggro();
            }

            ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

            for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                    if (target->GetPositionZ() < POSITION_GOUND_Z && !target->GetTransGUID() && target->GetTypeId() == TYPEID_PLAYER)
                    {
                        me->AddThreat(target, 100.f);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->Attack(target, true);
                        return target;
                    }

            return NULL;
        }

        void _JustDied()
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
                    case EVENT_CHASE_PLAYER:
                        ChasePlayer();
                        events.ScheduleEvent(EVENT_CHASE_PLAYER, 250);
                        break;
                    default:
                        DoExtraEvent(eventId);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
};

class npc_bethtilac_cinderweb_drone : public CreatureScript
{
    class FixateFilter
    {
        public:
            explicit FixateFilter(Unit* caster) : _caster(caster) { }

            bool operator()(HostileReference* object)
            {
                if (Unit* target = ObjectAccessor::GetUnit((*_caster), object->getUnitGuid()))
                    if (target->GetPositionZ() < POSITION_GOUND_Z &&
                        !target->GetTransGUID() &&
                        target->GetTypeId() == TYPEID_PLAYER &&
                        target != _caster->GetVictim())
                        return false;

                return true;
            }

        private:
            Unit* _caster;
    };

    public:
        npc_bethtilac_cinderweb_drone() : CreatureScript("npc_bethtilac_cinderweb_drone") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_bethtilac_cinderweb_droneAI (creature);
        }

        struct npc_bethtilac_cinderweb_droneAI : public npc_bethtilac_land_minionAI
        {
            npc_bethtilac_cinderweb_droneAI(Creature* creature) : npc_bethtilac_land_minionAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            ObjectGuid riseLocaleGUID;
            bool canConsume;
            bool onGround;

            void InitializeAI()
            {
                ASSERT(instance);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_POWER_BURN, true);
                Reset();
            }

            void Reset()
            {
                _Reset();
                riseLocaleGUID.Clear();
                canConsume = false;
                onGround = true;
                me->CastSpell(me, SPELL_BETHTILAC_ZERO_MANA_REGEN, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_INFORM_CONSUME)
                {
                    if (canConsume)
                    {
                        canConsume = false;
                        me->CastSpell((Unit*)NULL, SPELL_DRONE_CONSUME, false);
                        events.ScheduleEvent(EVENT_DRONE_RESET_CONSUME, 1500);
                    }
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_DRONE_RISE_LOCALE:
                        riseLocaleGUID = summoned->GetGUID();
                        summoned->CastSpell(me, SPELL_DRONE_LIFT_OFF, false);
                        break;
                    case NPC_DRONE_DESCEND_LOCALE:
                        me->CastSpell(summoned, SPELL_DRONE_DESCEND_LOCALE_RIDE_VEHICLE, false);
                        break;
                }

                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                    if (bethtilac->IsAIEnabled())
                        bethtilac->AI()->JustSummoned(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, SPELL_DRONE_POUNCE, false);
                me->CastSpell(me, SPELL_DRONE_ENERGIZE_POWER_BURN, false);
                events.ScheduleEvent(EVENT_CHASE_PLAYER, 500);
                events.ScheduleEvent(EVENT_DRONE_CHECK_ENERGY, 1000);
                events.ScheduleEvent(EVENT_DRONE_BOILING_SPATTER, urand(5000, 10000));
                events.ScheduleEvent(EVENT_DRONE_BURNING_ACID, urand(5000, 10000));
                events.ScheduleEvent(EVENT_DRONE_RESET_CONSUME, 1000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_DRONE_FIXATE, urand(15000, 30000));

                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                    if (bethtilac->IsAIEnabled())
                        bethtilac->AI()->SetGUID(me->GetGUID(), TYPE_SPAWN_DRONE_GUID);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();

                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                {
                    if (bethtilac->IsAIEnabled())
                    {
                        bethtilac->AI()->SetGUID(me->GetGUID(), TYPE_DESPAWN_DRONE_GUID);

                        if (onGround)
                            bethtilac->AI()->DoAction(ACTION_DEATH_FROM_ABOVE_FAIL);
                    }
                }
            }

            void DoExtraEvent(uint32 eventId)
            {
                switch (eventId)
                {
                    case EVENT_DRONE_CHECK_ENERGY:
                        {
                            if (!me->GetPower(POWER_MANA))
                            {
                                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                                    if (bethtilac->IsAIEnabled())
                                        if (bethtilac->AI()->GetData(TYPE_PHASE_ID) != DATA_PHASE_WEB)
                                            return;

                                canConsume = false;
                                me->RemoveAura(SPELL_DRONE_ENERGIZE_POWER_BURN);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                events.Reset();
                                events.ScheduleEvent(EVENT_DRONE_MOVE_RISE_LOCALE_SUMMON_POSITION, 250);

                                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                                    if (bethtilac->IsAIEnabled())
                                        bethtilac->AI()->SetGUID(me->GetGUID(), TYPE_DESPAWN_DRONE_GUID);
                            }
                            else
                                events.ScheduleEvent(EVENT_DRONE_CHECK_ENERGY, 1000);
                        }
                        break;
                    case EVENT_DRONE_MOVE_RISE_LOCALE_SUMMON_POSITION:
                        {
                            int id = 0;
                            float dist = me->GetExactDist2dSq(&DroneRiseLocale[id]);

                            for (int i = 1; i < 31; ++i)
                            {
                                float curr_dist = me->GetExactDist2dSq(&DroneRiseLocale[i]);

                                if (dist > curr_dist)
                                {
                                    dist = curr_dist;
                                    id = i;
                                }
                            }

                            me->GetMotionMaster()->MovePoint(0, DroneRiseLocale[id]);
                            events.ScheduleEvent(EVENT_DRONE_SUMMON_RISE_LOCALE, me->GetSplineDuration());
                        }
                        break;
                    case EVENT_DRONE_SUMMON_RISE_LOCALE:
                        me->CastSpell((Unit*)NULL, SPELL_DRONE_SUMMON_RISE_LOCALE, false);
                        events.ScheduleEvent(EVENT_DRONE_MOVE_RISE_LOCALE, 2000);
                        break;
                    case EVENT_DRONE_MOVE_RISE_LOCALE:
                        {
                            if (Creature* riseLocale = ObjectAccessor::GetCreature(*me, riseLocaleGUID))
                                me->CastSpell(riseLocale, SPELL_DRONE_RISE_LOCALE_RID_VEHICLE, false);

                            events.ScheduleEvent(EVENT_DRONE_REACH_WEB, 5000);
                        }
                        break;
                    case EVENT_DRONE_REACH_WEB:
                        {
                            if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                                me->CastSpell(bethtilac, SPELL_DRONE_LEECH_VENOM, false);

                            onGround = false;
                            events.ScheduleEvent(EVENT_DRONE_SUMMON_DESCEND_LOCALE, 21000);
                        }
                        break;
                    case EVENT_DRONE_SUMMON_DESCEND_LOCALE:
                        me->CastSpell((Unit*)NULL, SPELL_DRONE_SUMMON_DESCEND_LOCALE, false);
                        events.ScheduleEvent(EVENT_DRONE_MOVE_DOWN, 4000);
                        break;
                    case EVENT_DRONE_MOVE_DOWN:
                        {
                            onGround = true;
                            riseLocaleGUID.Clear();
                            me->RemoveAura(SPELL_DRONE_SPIDERWEB_FILAMENT);
                            me->CastSpell(me, SPELL_DRONE_ENERGIZE_POWER_BURN, false);
                            events.ScheduleEvent(EVENT_CHASE_PLAYER, 500);
                            events.ScheduleEvent(EVENT_DRONE_CHECK_ENERGY, 1000);
                            events.ScheduleEvent(EVENT_DRONE_BOILING_SPATTER, urand(5000, 10000));
                            events.ScheduleEvent(EVENT_DRONE_BURNING_ACID, urand(5000, 10000));
                            events.ScheduleEvent(EVENT_DRONE_RESET_CONSUME, 1000);

                            if (IsHeroic())
                                events.ScheduleEvent(EVENT_DRONE_FIXATE, urand(15000, 30000));

                            if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                                if (bethtilac->IsAIEnabled())
                                    bethtilac->AI()->SetGUID(me->GetGUID(), TYPE_SPAWN_DRONE_GUID);
                        }
                        break;
                    case EVENT_DRONE_BOILING_SPATTER:
                        me->CastSpell(me->GetVictim(), SPELL_DRONE_BOILING_SPATTER, false);
                        events.ScheduleEvent(EVENT_DRONE_BOILING_SPATTER, urand(5000, 10000));
                        break;
                    case EVENT_DRONE_BURNING_ACID:
                        me->CastSpell((Unit*)NULL, SPELL_DRONE_BURNING_ACID, false);
                        events.ScheduleEvent(EVENT_DRONE_BURNING_ACID, urand(5000, 10000));
                        break;
                    case EVENT_DRONE_RESET_CONSUME:
                        canConsume = true;
                        break;
                    case EVENT_DRONE_FIXATE:
                        {
                            ThreatContainer::StorageType threatlist = me->getThreatManager().getThreatList();
                            threatlist.remove_if(FixateFilter(me));

                            if (!threatlist.empty())
                            {
                                HostileReference* ref = Trinity::Containers::SelectRandomContainerElement(threatlist);

                                if (Unit* target = ObjectAccessor::GetUnit((*me), ref->getUnitGuid()))
                                    target->CastSpell(me, SPELL_DRONE_FIXATE, false);
                            }

                            events.ScheduleEvent(EVENT_DRONE_FIXATE, urand(15000, 30000));
                        }
                        break;
                }
            }
        };
};

class npc_bethtilac_cinderweb_spinner : public CreatureScript
{
    public:
        npc_bethtilac_cinderweb_spinner() : CreatureScript("npc_bethtilac_cinderweb_spinner") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_bethtilac_cinderweb_spinnerAI (creature);
        }

        struct npc_bethtilac_cinderweb_spinnerAI : public npc_bethtilac_land_minionAI
        {
            npc_bethtilac_cinderweb_spinnerAI(Creature* creature) : npc_bethtilac_land_minionAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            ObjectGuid satchelGUID;
            ObjectGuid descendGUID;
            bool temperament;
            bool onWeb;

            void InitializeAI()
            {
                ASSERT(instance);
                SetCombatMovement(false);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();
            }

            void Reset()
            {
                _Reset();
                satchelGUID.Clear();
                descendGUID.Clear();
                temperament = false;
                onWeb = true;
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_EGG_SATCHEL:
                        satchelGUID = summoned->GetGUID();
                        summoned->CastSpell(summoned, SPELL_SPINNER_VISUAL_EGG_SATCHEL, false);
                        break;
                    case NPC_SPINNER_DESCEND_LOCALE:
                        descendGUID = summoned->GetGUID();
                        break;
                }

                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                    if (bethtilac->IsAIEnabled())
                        bethtilac->AI()->JustSummoned(summoned);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (temperament)
                {
                    if (spell->HasEffect(SPELL_EFFECT_ATTACK_ME) || spell->HasAura(SPELL_AURA_MOD_TAUNT))
                    {
                        temperament = false;
                        me->Attack(caster, true);
                        me->getThreatManager().addThreat(caster, 100.f);
                        events.Reset();
                        me->RemoveAura(SPELL_SPINNER_TEMPERAMENT);
                        float x, y, z;
                        me->GetPosition(x, y);
                        z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                        Movement::MoveSplineInit init(me);
                        init.MoveTo(x, y, z, false);
                        init.SetAnimation(Movement::ToGround);
                        init.SetWalk(true);
                        init.SetSmooth();
                        init.SetFly();
                        init.Launch();
                        events.ScheduleEvent(EVENT_SPINNER_REACH_GROUND, me->GetSplineDuration());
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_SPINNER_INVIS, false);
                me->CastSpell(me, SPELL_SPINNER_CREEPER, false);
                me->CastSpell(me, SPELL_SPINNER_SUMMON_EGG_SATCHEL, false);
                events.ScheduleEvent(EVENT_SPINNER_SUMMON_DESCEND_LOCALE, 2500);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();

                if (onWeb)
                    if (Creature* satchel = ObjectAccessor::GetCreature(*me, satchelGUID))
                    {
                        onWeb = false;
                        temperament = false;
                        me->CastSpell(satchel, SPELL_SPINNER_CLEAR_SPIDERWEB_FILAMENT, false);
                        satchel->CastSpell((Unit*)NULL, SPELL_SPINNER_SUMMON_SPIDERWEB_FILAMENT, false);
                    }
            }

            void DoExtraEvent(uint32 eventId)
            {
                switch (eventId)
                {
                    case EVENT_SPINNER_SUMMON_DESCEND_LOCALE:
                        me->CastSpell((Unit*)NULL, SPELL_SPINNER_SUMMON_DESCEND_LOCALE, false);
                        me->SetObjectScale(1.0f);
                        events.ScheduleEvent(EVENT_SPINNER_MOVE_TO_DESCEND_LOCALE, 1500);
                        break;
                    case EVENT_SPINNER_MOVE_TO_DESCEND_LOCALE:
                        {
                            if (Creature* descend = ObjectAccessor::GetCreature(*me, descendGUID))
                                me->CastSpell(descend, SPELL_SPINNER_RIDE_VEHICLE_DESCEND_LOCALE, false);

                            if (Creature* satchel = ObjectAccessor::GetCreature(*me, satchelGUID))
                            {
                                satchel->CastSpell(satchel, SPELL_SATCHEL_VISUAL_SPIDERWEB_FILAMENT, false);
                                me->CastSpell(satchel, SPELL_SPINNER_VISUAL_SPIDERWEB_FILAMENT, false);
                            }

                            events.ScheduleEvent(EVENT_SPINNER_REACH_DESCEND_LOCALE, 4000);
                        }
                        break;
                    case EVENT_SPINNER_REACH_DESCEND_LOCALE:
                        {
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x2000000);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->RemoveAura(SPELL_SPINNER_CREEPER);
                            me->CastSpell(me, SPELL_SPINNER_TEMPERAMENT, false);
                            temperament = true;
                            events.ScheduleEvent(EVENT_SPINNER_BURNING_ACID, 1000);

                            if (IsHeroic())
                                events.ScheduleEvent(EVENT_SPINNER_FIERY_WEB_SPIN, urand(7000, 14000));
                        }
                        break;
                    case EVENT_SPINNER_REACH_GROUND:
                        {
                            onWeb = false;
                            me->SetCanFly(false);
                            me->SetDisableGravity(false);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_CHASE_PLAYER, 250);
                            events.ScheduleEvent(EVENT_SPINNER_BURNING_ACID, 1000);

                            if (Creature* satchel = ObjectAccessor::GetCreature(*me, satchelGUID))
                            {
                                me->CastSpell(satchel, SPELL_SPINNER_CLEAR_SPIDERWEB_FILAMENT, false);
                                satchel->CastSpell((Unit*)NULL, SPELL_SPINNER_SUMMON_SPIDERWEB_FILAMENT, false);
                            }
                        }
                        break;
                    case EVENT_SPINNER_BURNING_ACID:
                        me->CastSpell((Unit*)NULL, SPELL_SPINNER_BURNING_ACID, false);
                        events.ScheduleEvent(EVENT_SPINNER_BURNING_ACID, urand(1500, 3000));
                        break;
                    case EVENT_SPINNER_FIERY_WEB_SPIN:
                        me->CastSpell((Unit*)NULL, SPELL_SPINNER_FIERY_WEB_SPIN, false);
                        events.ScheduleEvent(EVENT_SPINNER_FIERY_WEB_SPIN, urand(15000, 30000));
                        break;
                }
            }
        };
};

class npc_bethtilac_spiderweb_filament : public CreatureScript
{
    public:
        npc_bethtilac_spiderweb_filament() : CreatureScript("npc_bethtilac_spiderweb_filament") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_bethtilac_spiderweb_filamentAI (creature);
        }

        struct npc_bethtilac_spiderweb_filamentAI : public ScriptedAI
        {
            npc_bethtilac_spiderweb_filamentAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            ObjectGuid satchelGUID;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->CastSpell(me, SPELL_FILAMENT_VISUAL_SPIDERWEB_FILAMENT, false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* summoner)
            {
                satchelGUID = summoner->GetGUID();
                me->CastSpell(summoner, SPELL_FILAMENT_VISUAL_WEB, true);

                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                    if (bethtilac->IsAIEnabled())
                        bethtilac->AI()->JustSummoned(me);

                float x, y, z;
                me->GetPosition(x, y);
                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                Movement::MoveSplineInit init(me);
                init.MoveTo(x, y, z, false);
                init.SetFall();
                init.Launch();
            }

            void OnSpellClick(Unit* /*clicker*/, bool &result)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                events.ScheduleEvent(EVENT_FILAMENT_MOVE_TO_WEB_START, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FILAMENT_MOVE_TO_WEB_START:
                            {
                                if (Vehicle* vehicle = me->GetVehicleKit())
                                    if (Unit* passenger = vehicle->GetPassenger(0))
                                        passenger->RemoveAurasByType(SPELL_AURA_CONTROL_VEHICLE);

                                float dist = me->GetExactDist(me->GetPositionX(), me->GetPositionY(), POSITION_WEB_Z_LOW);
                                me->RemoveAura(SPELL_FILAMENT_VISUAL_SPIDERWEB_FILAMENT);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(me->GetPositionX(), me->GetPositionY(), POSITION_WEB_Z_LOW, false);
                                init.SetAnimation(Movement::ToFly);
                                init.SetSmooth();
                                init.SetFly();
                                init.SetVelocity(dist / 2);
                                init.Launch();
                                events.ScheduleEvent(EVENT_FILAMENT_MOVE_TO_WEB_DONE, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_FILAMENT_MOVE_TO_WEB_DONE:
                            {
                                if (Creature* satchel = ObjectAccessor::GetCreature(*me, satchelGUID))
                                {
                                    satchel->RemoveAura(SPELL_FILAMENT_VISUAL_WEB);
                                    satchel->DespawnOrUnsummon(1000);
                                }

                                me->DespawnOrUnsummon(1000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_bethtilac_cinderweb_spiderling : public CreatureScript
{
    public:
        npc_bethtilac_cinderweb_spiderling() : CreatureScript("npc_bethtilac_cinderweb_spiderling") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_bethtilac_cinderweb_spiderlingAI (creature);
        }

        struct npc_bethtilac_cinderweb_spiderlingAI : public npc_bethtilac_land_minionAI
        {
            npc_bethtilac_cinderweb_spiderlingAI(Creature* creature) : npc_bethtilac_land_minionAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            ObjectGuid droneGUID;
            uint8 spiderlingId;
            bool onVehicle;

            void InitializeAI()
            {
                ASSERT(instance);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset()
            {
                _Reset();
                spiderlingId = 0;
                droneGUID.Clear();
                onVehicle = false;
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                onVehicle = apply;
            }

            Creature* GetDrone()
            {
                if (Creature* bethtilac = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BETHTILAC)))
                {
                    boss_bethtilac::ai_impl* bethtilacAI = dynamic_cast<boss_bethtilac::ai_impl*>(bethtilac->GetAI());

                    if (!bethtilacAI)
                        return NULL;

                    boss_bethtilac::ai_impl::DroneList const& drones = bethtilacAI->GetDrones();
                    float dist = std::numeric_limits<float>::max();
                    Creature* drone = NULL;

                    for (boss_bethtilac::ai_impl::DroneList::const_iterator itr = drones.begin(); itr != drones.end(); ++itr)
                        if (Creature* curr_drone = ObjectAccessor::GetCreature(*me, *itr))
                        {
                            float curr_dist = me->GetExactDist2dSq(curr_drone);

                            if (dist > curr_dist)
                            {
                                dist = curr_dist;
                                drone = curr_drone;
                            }
                        }

                    return drone;
                }

                return NULL;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SPIDERLING_ID)
                {
                    spiderlingId = data;

                    switch (data)
                    {
                        case 0:
                        case 1:
                            me->GetMotionMaster()->MoveSplinePath(spiderlingId);
                            events.ScheduleEvent(EVENT_SPIDERLING_JUMP_TO_BATTLE, me->GetSplineDuration());
                            break;
                        case 2:
                            events.ScheduleEvent(EVENT_SPIDERLING_START_BATTLE, 100);
                            break;
                    }
                }
            }

            void JustDied(Unit* killer)
            {
                _JustDied();

                if (killer->GetTypeId() == TYPEID_UNIT)
                    me->DespawnOrUnsummon();
            }

            void DoExtraEvent(uint32 eventId)
            {
                switch (eventId)
                {
                    case EVENT_SPIDERLING_JUMP_TO_BATTLE:
                        me->GetMotionMaster()->MoveJump(SpiderlingJumpSP[spiderlingId], 10.0f, 10.0f);
                        events.ScheduleEvent(EVENT_SPIDERLING_START_BATTLE, me->GetSplineDuration());
                        break;
                    case EVENT_SPIDERLING_START_BATTLE:
                        events.ScheduleEvent(EVENT_SPIDERLING_CHASE, 500);
                        events.ScheduleEvent(EVENT_SPIDERLING_SEEPING_VENOM, 1000);
                        break;
                    case EVENT_SPIDERLING_SEEPING_VENOM:
                        me->CastSpell((Unit*)NULL, SPELL_SPIDERLING_SEEPING_VENOM, false);
                        events.ScheduleEvent(EVENT_SPIDERLING_SEEPING_VENOM, 1000);
                        break;
                    case EVENT_SPIDERLING_CHASE:
                        {
                            if (Creature* drone = GetDrone())
                            {
                                if (me->GetReactState() == REACT_AGGRESSIVE)
                                {
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                }

                                if (me->GetDistance2d(drone) <= 10.0f)
                                    if (drone->IsAIEnabled())
                                        drone->GetAI()->DoAction(ACTION_INFORM_CONSUME);

                                if (!me->IsWithinMeleeRange(drone))
                                {
                                    float x, y, z;
                                    drone->GetNearPoint2D(x, y, 1.0f, drone->GetAngle(me));
                                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                                    Movement::MoveSplineInit init(me);
                                    init.MoveTo(x, y, z, false);
                                    init.SetFacing(drone);
                                    init.Launch();
                                }
                            }
                            else
                                ChasePlayer();

                            events.ScheduleEvent(EVENT_SPIDERLING_CHASE, 250);
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!onVehicle)
                    npc_bethtilac_land_minionAI::UpdateAI(diff);
            }
        };
};

class npc_bethtilac_engorged_broodling : public CreatureScript
{
    public:
        npc_bethtilac_engorged_broodling() : CreatureScript("npc_bethtilac_engorged_broodling") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_bethtilac_engorged_broodlingAI (creature);
        }

        struct npc_bethtilac_engorged_broodlingAI : public ScriptedAI
        {
            npc_bethtilac_engorged_broodlingAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            ObjectGuid targetGUID;
            uint8 spiderlingId;

            void InitializeAI()
            {
                ASSERT(instance);
                SetImmuneToPullPushEffects(true);
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                events.Reset();
                spiderlingId = 0;
                targetGUID.Clear();
            }

            Unit* SelectChaseTarget()
            {
                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                        if (target->GetPositionZ() < POSITION_GOUND_Z && !target->GetTransGUID() && target->GetTypeId() == TYPEID_PLAYER)
                        {
                            me->CastSpell(target, 100011, false);
                            targetGUID = target->GetGUID();
                            return target;
                        }

                return NULL;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SPIDERLING_ID)
                {
                    spiderlingId = data;

                    switch (data)
                    {
                        case 0:
                        case 1:
                            me->GetMotionMaster()->MoveSplinePath(spiderlingId);
                            events.ScheduleEvent(EVENT_SPIDERLING_JUMP_TO_BATTLE, me->GetSplineDuration());
                            break;
                        case 2:
                            events.ScheduleEvent(EVENT_SPIDERLING_CHASE, 500);
                            break;
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SPIDERLING_JUMP_TO_BATTLE:
                            me->GetMotionMaster()->MoveJump(SpiderlingJumpSP[spiderlingId], 10.0f, 10.0f);
                            events.ScheduleEvent(EVENT_SPIDERLING_CHASE, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_SPIDERLING_CHASE:
                        {
                            if (SelectTarget(SELECT_TARGET_NEAREST, 0, 2.0f, true))
                            {
                                events.Reset();
                                me->CastStop();
                                me->CastSpell(me, 99276, false);
                                me->CastSpell((Unit*)NULL, 99990, false);
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                me->DespawnOrUnsummon(me->GetMap()->Is25ManRaid() ? 20000 : 30000);
                                return;
                            }

                            Unit* target = ObjectAccessor::GetUnit(*me, targetGUID);

                            if (!target || target->GetTransGUID() || target->GetPositionZ() > POSITION_GOUND_Z)
                                target = SelectChaseTarget();

                            if (target)
                            {
                                float x, y, z;
                                target->GetPosition(x, y, z);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(x, y, z, false);
                                init.SetFacing(target);
                                init.Launch();
                            }

                            events.ScheduleEvent(EVENT_SPIDERLING_CHASE, 250);
                            break;
                        }
                    }
                }
            }
        };
};

struct StickyWebbing : public std::unary_function<WorldObject const *, bool>
{
    bool operator()(WorldObject const *object) const
    {
        return !(object->m_movementInfo.HasMovementFlag(MOVEMENTFLAG_FALLING) &&
            object->GetPositionZ() <= POSITION_WEB_Z_LOW);
    }
};

class spell_bethtilac_sticky_webbing : public SpellScriptLoader
{
    public:
        spell_bethtilac_sticky_webbing() : SpellScriptLoader("spell_bethtilac_sticky_webbing") { }

    private:
        class spell_bethtilac_sticky_webbing_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_sticky_webbing_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(StickyWebbing());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_sticky_webbing_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_sticky_webbing_SpellScript();
        }

        class spell_bethtilac_sticky_webbing_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_bethtilac_sticky_webbing_AuraScript)

            // TODO: this is hacky way to prevent very big fall damage for players
            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    if (Player* player = target->ToPlayer())
                        player->SetFallInformation(0, player->GetPosition());

                    target->SetFeatherFall(true);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_bethtilac_sticky_webbing_AuraScript::OnApply, EFFECT_0, SPELL_AURA_FEATHER_FALL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_bethtilac_sticky_webbing_AuraScript();
        }
};

struct HeightCheck : public std::unary_function<WorldObject const *, bool>
{
    bool operator()(WorldObject const *object) const
    {
        return !(object->GetPositionZ() >= POSITION_WEB_Z_LOW);
    }
};

class spell_bethtilac_web_rip_quake_filter : public SpellScriptLoader
{
    public:
        spell_bethtilac_web_rip_quake_filter() : SpellScriptLoader("spell_bethtilac_web_rip_quake_filter") { }

    private:
        class spell_bethtilac_web_rip_quake_filter_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_web_rip_quake_filter_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(HeightCheck());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_web_rip_quake_filter_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_web_rip_quake_filter_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_web_rip_quake_filter_SpellScript::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_web_rip_quake_filter_SpellScript();
        }
};

class spell_bethtilac_web_rip_fiery_web_silk_filter : public SpellScriptLoader
{
    public:
        spell_bethtilac_web_rip_fiery_web_silk_filter() : SpellScriptLoader("spell_bethtilac_web_rip_fiery_web_silk_filter") { }

    private:
        class spell_bethtilac_web_rip_fiery_web_silk_filter_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_web_rip_fiery_web_silk_filter_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(HeightCheck());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_web_rip_fiery_web_silk_filter_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_web_rip_fiery_web_silk_filter_SpellScript();
        }
};

class spell_bethtilac_meteor_burn_teleport_players : public SpellScriptLoader
{
    public:
        spell_bethtilac_meteor_burn_teleport_players() : SpellScriptLoader("spell_bethtilac_meteor_burn_teleport_players") { }

    private:
        class spell_bethtilac_meteor_burn_teleport_players_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_meteor_burn_teleport_players_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, -1.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_bethtilac_meteor_burn_teleport_players_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_meteor_burn_teleport_players_SpellScript();
        }
};

class spell_bethtilac_meteor_burn_player_selector : public SpellScriptLoader
{
    public:
        spell_bethtilac_meteor_burn_player_selector() : SpellScriptLoader("spell_bethtilac_meteor_burn_player_selector") { }

    private:
        class spell_bethtilac_meteor_burn_player_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_meteor_burn_player_selector_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_bethtilac_meteor_burn_player_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_bethtilac_meteor_burn_player_selector_SpellScript();
        }
};

class spell_bethtilac_spinner_summon_descend_locale : public SpellScriptLoader
{
    public:
        spell_bethtilac_spinner_summon_descend_locale() : SpellScriptLoader("spell_bethtilac_spinner_summon_descend_locale") { }

    private:
        class spell_bethtilac_spinner_summon_descend_locale_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_spinner_summon_descend_locale_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, frand(-30.0f, -20.0f), 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_bethtilac_spinner_summon_descend_locale_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_spinner_summon_descend_locale_SpellScript();
        }
};

class spell_bethtilac_clear_spiderweb_filament : public SpellScriptLoader
{
    public:
        spell_bethtilac_clear_spiderweb_filament() : SpellScriptLoader("spell_bethtilac_clear_spiderweb_filament") { }

    private:
        class spell_bethtilac_clear_spiderweb_filament_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_clear_spiderweb_filament_SpellScript)

            void OnEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAura(SPELL_SPINNER_VISUAL_SPIDERWEB_FILAMENT);
                    target->RemoveAura(SPELL_SATCHEL_VISUAL_SPIDERWEB_FILAMENT);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_bethtilac_clear_spiderweb_filament_SpellScript::OnEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_bethtilac_clear_spiderweb_filament_SpellScript();
        }
};

class spell_bethtilac_satchel_summon_spiderweb_filament : public SpellScriptLoader
{
    public:
        spell_bethtilac_satchel_summon_spiderweb_filament() : SpellScriptLoader("spell_bethtilac_satchel_summon_spiderweb_filament") { }

    private:
        class spell_bethtilac_satchel_summon_spiderweb_filament_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_satchel_summon_spiderweb_filament_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, -3.5f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_bethtilac_satchel_summon_spiderweb_filament_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_satchel_summon_spiderweb_filament_SpellScript();
        }
};

class spell_bethtilac_smoldering_devastation_periodic_flame : public SpellScriptLoader
{
    public:
        spell_bethtilac_smoldering_devastation_periodic_flame() : SpellScriptLoader("spell_bethtilac_smoldering_devastation_periodic_flame") { }

    private:
        class spell_bethtilac_smoldering_devastation_periodic_flame_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_bethtilac_smoldering_devastation_periodic_flame_AuraScript);

            void GetCoord(const Position& pos, float &x, float &y, float distance2d, float absAngle) const
            {
                x = pos.GetPositionX() + distance2d * std::cos(absAngle);
                y = pos.GetPositionY() + distance2d * std::sin(absAngle);

                Trinity::NormalizeMapCoord(x);
                Trinity::NormalizeMapCoord(y);
            }

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetTarget())
                {
                    float x, y, z = caster->GetPositionZ();

                    for (int i = 0; i < irand(1, 3); ++i)
                    {
                        GetCoord(WebSP, x, y, frand(10.0f, 60.0f), frand(-M_PI, M_PI));
                        caster->CastSpell(x, y, z, SPELL_BETHTILAC_FLAME_1, true);
                    }

                    for (int i = 0; i < irand(1, 3); ++i)
                    {
                        GetCoord(WebSP, x, y, frand(10.0f, 60.0f), frand(-M_PI, M_PI));
                        caster->CastSpell(x, y, z, SPELL_BETHTILAC_FLAME_2, true);
                    }

                    for (int i = 0; i < irand(1, 3); ++i)
                    {
                        GetCoord(WebSP, x, y, frand(10.0f, 60.0f), frand(-M_PI, M_PI));
                        caster->CastSpell(x, y, z, SPELL_BETHTILAC_FLAME_3, true);
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_bethtilac_smoldering_devastation_periodic_flame_AuraScript::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_bethtilac_smoldering_devastation_periodic_flame_AuraScript();
        }
};

class spell_bethtilac_descend_ride_vehicle : public SpellScriptLoader
{
    public:
        spell_bethtilac_descend_ride_vehicle() : SpellScriptLoader("spell_bethtilac_descend_ride_vehicle") { }

    private:
        class spell_bethtilac_descend_ride_vehicle_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_bethtilac_descend_ride_vehicle_AuraScript);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    caster->_ExitVehicle(&BethtilacDescentExit);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_bethtilac_descend_ride_vehicle_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_bethtilac_descend_ride_vehicle_AuraScript();
        }
};

class spell_bethtilac_drone_summon_rise_locale : public SpellScriptLoader
{
    public:
        spell_bethtilac_drone_summon_rise_locale() : SpellScriptLoader("spell_bethtilac_drone_summon_rise_locale") { }

    private:
        class spell_bethtilac_drone_summon_rise_locale_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_drone_summon_rise_locale_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetOriginalCaster())
                {
                    float x, y, z;
                    const_cast<WorldLocation*>(GetExplTargetDest())->GetPosition(x, y);
                    z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, POSITION_WEB_Z_HIGH, true, 20.0f) + 2.0f;
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(x, y, z);
                    GetHitDest()->Relocate(x, y, z);
                }
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_bethtilac_drone_summon_rise_locale_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_drone_summon_rise_locale_SpellScript();
        }
};

class spell_bethtilac_web_fling : public SpellScriptLoader
{
    public:
        spell_bethtilac_web_fling() : SpellScriptLoader("spell_bethtilac_web_fling") { }

    private:
        class spell_bethtilac_web_fling_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_web_fling_SpellScript)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_bethtilac_web_fling_SpellScript::CastSpell, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_bethtilac_web_fling_SpellScript();
        }
};

class spell_bethtilac_drone_summon_descend_locale : public SpellScriptLoader
{
    public:
        spell_bethtilac_drone_summon_descend_locale() : SpellScriptLoader("spell_bethtilac_drone_summon_descend_locale") { }

    private:
        class spell_bethtilac_drone_summon_descend_locale_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_drone_summon_descend_locale_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetOriginalCaster())
                {
                    float x, y, z;
                    const_cast<WorldLocation*>(GetExplTargetDest())->GetPosition(x, y);
                    z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f) + 3.5f;
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(x, y, z);
                    GetHitDest()->Relocate(x, y, z);
                }
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_bethtilac_drone_summon_descend_locale_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_bethtilac_drone_summon_descend_locale_SpellScript();
        }
};

struct RideVehicleAuraCheck : public std::unary_function<WorldObject const *, bool>
{
    bool operator()(WorldObject const *object) const
    {
        return object->ToUnit() && object->ToUnit()->HasAuraType(SPELL_AURA_CONTROL_VEHICLE);
    }
};

class spell_bethtilac_seeping_venom_selector : public SpellScriptLoader
{
    public:
        spell_bethtilac_seeping_venom_selector() : SpellScriptLoader("spell_bethtilac_seeping_venom_selector") { }

    private:
        class spell_bethtilac_seeping_venom_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_seeping_venom_selector_SpellScript)

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(RideVehicleAuraCheck());
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_seeping_venom_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_bethtilac_seeping_venom_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_bethtilac_seeping_venom_selector_SpellScript();
        }
};

class spell_bethtilac_script_effect_target_to_caster : public SpellScriptLoader
{
    public:
        spell_bethtilac_script_effect_target_to_caster() : SpellScriptLoader("spell_bethtilac_script_effect_target_to_caster") { }

    private:
        class spell_bethtilac_script_effect_target_to_caster_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_bethtilac_script_effect_target_to_caster_SpellScript)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_bethtilac_script_effect_target_to_caster_SpellScript::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_bethtilac_script_effect_target_to_caster_SpellScript();
        }
};

class achievement_bethtilac_death_from_above : public AchievementCriteriaScript
{
    public:
        achievement_bethtilac_death_from_above() : AchievementCriteriaScript("achievement_bethtilac_death_from_above") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_DEATH_FROM_ABOVE));

            return false;
        }
};

void AddSC_boss_bethtilac()
{
    new boss_bethtilac();
    new npc_bethtilac_web_rip();
    new npc_bethtilac_cinderweb_drone();
    new npc_bethtilac_cinderweb_spinner();
    new npc_bethtilac_spiderweb_filament();
    new npc_bethtilac_cinderweb_spiderling();
    new npc_bethtilac_engorged_broodling();

    new spell_bethtilac_sticky_webbing();
    new spell_bethtilac_web_rip_quake_filter();
    new spell_bethtilac_web_rip_fiery_web_silk_filter();
    new spell_bethtilac_meteor_burn_teleport_players();
    new spell_bethtilac_meteor_burn_player_selector();
    new spell_bethtilac_spinner_summon_descend_locale();
    new spell_bethtilac_clear_spiderweb_filament();
    new spell_bethtilac_satchel_summon_spiderweb_filament();
    new spell_bethtilac_smoldering_devastation_periodic_flame();
    new spell_bethtilac_descend_ride_vehicle();
    new spell_bethtilac_drone_summon_rise_locale();
    new spell_bethtilac_web_fling();
    new spell_bethtilac_drone_summon_descend_locale();
    new spell_bethtilac_seeping_venom_selector();
    new spell_bethtilac_script_effect_target_to_caster();

    new achievement_bethtilac_death_from_above();
}

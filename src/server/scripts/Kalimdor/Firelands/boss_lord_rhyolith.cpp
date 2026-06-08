#include "firelands.h"
#include "MoveSplineInit.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum eEvents
{
    // Lord Rhyolith
    EVENT_RHYOLITH_MOVEMENT                         = 1,
    EVENT_RHYOLITH_MOLTEN_SPEW                      = 2,
    EVENT_RHYOLITH_MOVEMENT_RESET                   = 3,
    EVENT_RHYOLITH_CONCUSSIVE_STOMP                 = 4,
    EVENT_RHYOLITH_CHECK_VOLCANOS                   = 5,
    EVENT_RHYOLITH_ACTIVATE_VOLCANO                 = 6,
    EVENT_RHYOLITH_SUMMON_ROCK_ELEMENTALS           = 7,
    EVENT_RHYOLITH_LAVA_LINE                        = 8,
    EVENT_RHYOLITH_WEAK_MOLTEN_ARMOR                = 9,
    EVENT_RHYOLITH_SUPERHEATED                      = 10,
    EVENT_RHYOLITH_MOLTEN                           = 11,
    EVENT_RHYOLITH_LEG_DAMAGE_RESET                 = 12,
    EVENT_RHYOLITH_RESET_DRINK_MAGMA                = 13,
    EVENT_RHYOLITH_CHECK_PLAYERS_AREA               = 14,
    EVENT_RHYOLITH_UNLEASHED_FLAME                  = 15,
    // Volcano
    EVENT_VOLCANO_ERUPTION                          = 1,
    EVENT_VOLCANO_LAVA_STRIKE                       = 2,
    EVENT_VOLCANO_SUMMON_PILLAR                     = 3,
    EVENT_VOLCANO_MAGMA_FLOW                        = 4,
    EVENT_VOLCANO_EXTINCT                           = 5,
    // Spark of Rhyolith
    EVENT_SPARK_INFERNAL_RAGE                       = 1,
    // Liquid Obsidian
    EVENT_LIQUID_OBSIDIAN_MOVE_TO_RHYOLITH          = 1,
};

enum eSpells
{
    // Lord Rhyolith
    SPELL_RHYOLITH_BALANCE_BAR                      = 98226,
    SPELL_RHYOLITH_RIDE_VEHICLE_FOOT                = 98843,
    SPELL_RHYOLITH_OBSIDIAN_ARMOR                   = 98632,
    SPELL_RHYOLITH_DRINK_MAGMA                      = 98034,
    SPELL_RHYOLITH_MOLTEN_SPEW                      = 98043,
    SPELL_RHYOLITH_CONCUSSIVE_STOMP                 = 97282,
    SPELL_RHYOLITH_SUMMON_ROCK_ELEMENTALS           = 98146,
    SPELL_RHYOLITH_MOLTEN_ARMOR                     = 98255,
    SPELL_RHYOLITH_HEATED_VOLCANO                   = 98493,
    SPELL_RHYOLITH_LAVA_LINE                        = 100650,
    SPELL_RHYOLITH_SUPERHEATED                      = 101304,
    SPELL_RHYOLITH_IMMOLATION                       = 99846,
    SPELL_RHYOLITH_CHEATER_BURNING                  = 98950,
    SPELL_RHYOLITH_BURNING_FEET                     = 98837,
    SPELL_RHYOLITH_SUMMON_FRAGMENT_OF_RHYOLITH      = 98135,
    SPELL_RHYOLITH_SUMMON_SPARK_OF_RHYOLITH         = 98553,
    SPELL_RHYOLITH_SUMMON_ARMOR_FRAGMENT            = 98558,
    SPELL_RHYOLITH_VOLCANIC_BIRTH                   = 98010,
    SPELL_RHYOLITH_UNLEASHED_FLAME                  = 101324,
    // Volcano
    SPELL_VOLCANO_LAVA_STRIKE                       = 98491,
    SPELL_VOLCANO_ERUPTION                          = 98264,
    SPELL_VOLCANO_ERUPTION_DEBUFF                   = 98492,
    SPELL_VOLCANO_VOLCANO_BASE                      = 98250,
    SPELL_VOLCANO_MAGMA_FLOW                        = 97230,
    SPELL_VOLCANO_EXPLOSION                         = 97719,
    SPELL_VOLCANO_MAGMA                             = 98472,
    SPELL_VOLCANO_LAVA_TUBE                         = 98265,
    SPELL_VOLCANO_MAGMA_FLOW_MAIN_AURA              = 97225,
    // Fragment of Rhyolith
    SPELL_FRAGMENT_MELTDOWN                         = 98646,
    // Spark of Rhyolith
    SPELL_SPARK_IMMOLATION                          = 98597,
    SPELL_SPARK_INFERNAL_RAGE                       = 98596,
    // Liquid Obsidian
    SPELL_OBSIDIAN_FUSE                             = 99875,
    // Unleashed Flame
    SPELL_UNLEASHED_FLAME                           = 101313,
    SPELL_UNLEASHED_FLAME_VISUAL                    = 101314,
};

enum eCreatures
{
    NPC_LORD_RHYOLITH_VISUAL_1                      = 54192,
    NPC_LORD_RHYOLITH_VISUAL_2                      = 54199,
    NPC_LORD_RHYOLITH_VISUAL_3                      = 53772,
    NPC_LEFT_FOOT                                   = 52577,
    NPC_RIGHT_FOOT                                  = 53087,
    NPC_VOLCANO                                     = 52582,
    NPC_VOLCANO_ERUPT                               = 54071,
    NPC_CRATER                                      = 52866,
    NPC_PILLAR                                      = 53122,
    NPC_FRAGMENT_OF_RHYOLITH                        = 52620,
};

enum eTexts
{
    RHYOLITH_YELL_AGGRO                             = 0,
    RHYOLITH_YELL_STOMP                             = 1,
    RHYOLITH_YELL_ACTIVATING_VOLCANO                = 2,
    RHYOLITH_YELL_ARMOR_WEAKENED                    = 3,
    RHYOLITH_EMOTE_ARMOR_WEAKENED                   = 4,
    RHYOLITH_YELL_ARMOR_SHATTERED                   = 5,
    RHYOLITH_EMOTE_ARMOR_SHATTERED                  = 6,
    RHYOLITH_EMOTE_DRINK_MAGMA                      = 7,
    RHYOLITH_YELL_DEATH                             = 8,
    RHYOLITH_YELL_PLAYER_KILLED                     = 9,
    RHYOLITH_EMOTE_KILL_CHEATER                     = 10,
};

enum eMisc
{
    TYPE_LEFT_FOOT_DAMAGE                           = 1,
    TYPE_RIGHT_FOOT_DAMAGE                          = 2,
    TYPE_MOLTEN                                     = 3,
    TYPE_NOT_AN_AMBI_TURNER                         = 4,

    ACTION_VOLCANO_ACTIVATED                        = 1,
    ACTION_VOLCANO_CRUSHED                          = 2,

    GROUP_OBSIDIAN                                  = 1,

    ANIM_KIT_STUMBLES                               = 1498,
};

#define POWER_ANGLE         0.863f
#define POSITION_GOUND_Z    105.0f

const Position PlatformCenter = {-371.084f, -316.309f, 100.457f, 1.99511f};

const Position ControllerSP = {-366.002f, -349.653f, 100.379f, 1.78024f};

class boss_lord_rhyolith : public CreatureScript
{
    public:
        boss_lord_rhyolith() : CreatureScript("boss_lord_rhyolith") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_lord_rhyolithAI (creature);
        }

        struct boss_lord_rhyolithAI : public BossAI
        {
            boss_lord_rhyolithAI(Creature* creature) : BossAI(creature, DATA_LORD_RHYOLITH), volcanos(creature) { }

            std::map<ObjectGuid, uint8> exploiters;
            SummonList volcanos;
            GuidList craters;
            ObjectGuid leftFootGUID;
            ObjectGuid rightFootGUID;
            int controlMaxDamage;
            float controlTurnDamage;
            uint8 healthPct;
            int footDamage;
            float turnPower;
            bool molten;
            bool canDrinkMagma;
            bool notAnAmbiTurner;

            void InitializeAI()
            {
                Reset();

                switch (me->GetMap()->GetDifficulty())
                {
                    case RAID_DIFFICULTY_10MAN_NORMAL:
                        controlMaxDamage = 500000;
                        controlTurnDamage = 20000.f;
                        break;
                    case RAID_DIFFICULTY_25MAN_NORMAL:
                        controlMaxDamage = 1250000;
                        controlTurnDamage = 50000.f;
                        break;
                    case RAID_DIFFICULTY_10MAN_HEROIC:
                        controlMaxDamage = 750000;
                        controlTurnDamage = 30000.f;
                        break;
                    case RAID_DIFFICULTY_25MAN_HEROIC:
                        controlMaxDamage = 1875000;
                        controlTurnDamage = 75000.f;
                        break;
                }

                me->setActive(true);
            }

            void Reset()
            {
                if (Creature* leftFoot = ObjectAccessor::GetCreature(*me, leftFootGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, leftFoot);

                if (Creature* rightFoot = ObjectAccessor::GetCreature(*me, rightFootGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, rightFoot);

                _Reset();
                ResetCraters();
                exploiters.clear();
                volcanos.DespawnAll();
                leftFootGUID.Clear();
                rightFootGUID.Clear();
                footDamage = 0;
                turnPower = 0;
                healthPct = 75;
                molten = true;
                canDrinkMagma = true;
                notAnAmbiTurner = true;
                me->UpdateEntry(NPC_BOSS_LORD_RHYOLITH);
                me->SetReactState(REACT_AGGRESSIVE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RHYOLITH_BALANCE_BAR);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                UpdatePower(0);
                me->CancelMissile(SPELL_RHYOLITH_SUMMON_FRAGMENT_OF_RHYOLITH);
                me->CancelMissile(SPELL_RHYOLITH_SUMMON_SPARK_OF_RHYOLITH);
                me->CancelMissile(SPELL_RHYOLITH_SUMMON_ARMOR_FRAGMENT);
                me->CancelMissile(SPELL_RHYOLITH_VOLCANIC_BIRTH);
            }

            void ResetCraters()
            {
                for (GuidList::const_iterator itr = craters.begin(); itr != craters.end(); ++itr)
                    if (Creature* crater = ObjectAccessor::GetCreature(*me, *itr))
                        if (crater->IsAIEnabled())
                            crater->AI()->EnterEvadeMode();

                craters.clear();
            }

            void UpdateVisualEntry(uint32 entry, bool withSpeed = false)
            {
                CreatureTemplate const* c_info = sObjectMgr->GetCreatureTemplate(entry);

                if (c_info)
                {
                    me->SetEntry(c_info->Entry);
                    me->SetDisplayId(c_info->Modelid1);

                    if (withSpeed)
                    {
                        me->SetSpeed(MOVE_WALK, c_info->speed_walk);
                        me->SetSpeed(MOVE_RUN, c_info->speed_run);
                    }
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 /*seatId*/)
            {
                switch (passenger->GetEntry())
                {
                    case NPC_LEFT_FOOT:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.2001f, 4.362f, -0.2925003f);
                        enterPos.Relocate(-0.2001f, 4.362f, -0.2925003f);
                        break;
                    case NPC_RIGHT_FOOT:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.2001f, -4.362f, -0.2925003f);
                        enterPos.Relocate(-0.2001f, -4.362f, -0.2925003f);
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!me->IsInCombat() && who->GetTypeId() == TYPEID_PLAYER && me->GetDistance2d(who) <= 80.0f && me->IsHostileTo(who))
                {
                    me->GetMotionMaster()->MovePoint(0, ControllerSP);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetInCombatWithZone();
                }
            }

            void UpdatePower(uint8 count = 25)
            {
                Map::PlayerList const &lPlayers = me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = lPlayers.begin(); itr != lPlayers.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        player->SetPower(POWER_ALTERNATE_POWER, uint8(turnPower + count));
            }

            void FootDamaged(uint32 damage, bool increase)
            {
                if (molten)
                    return;

                events.RescheduleEvent(EVENT_RHYOLITH_LEG_DAMAGE_RESET, 5000, GROUP_OBSIDIAN);
                uint32 health = me->GetHealth();
                me->SetHealth(health - damage);
                float currHealthPct = me->GetHealthPct();
                Creature* leftFoot = ObjectAccessor::GetCreature(*me, leftFootGUID);
                Creature* rightFoot = ObjectAccessor::GetCreature(*me, rightFootGUID);

                if (leftFoot && rightFoot)
                {
                    uint32 foot_health = uint32(leftFoot->GetMaxHealth() * currHealthPct / 100);
                    leftFoot->SetHealth(foot_health);
                    rightFoot->SetHealth(foot_health);
                }

                if (uint8(currHealthPct) <= healthPct)
                {
                    switch (healthPct)
                    {
                        case 75:
                            healthPct = 50;
                            UpdateVisualEntry(NPC_LORD_RHYOLITH_VISUAL_1);
                            break;
                        case 50:
                            healthPct = 25;
                            UpdateVisualEntry(NPC_LORD_RHYOLITH_VISUAL_2);
                            break;
                        case 25:
                            {
                                if (Creature* leftFoot = ObjectAccessor::GetCreature(*me, leftFootGUID))
                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, leftFoot);

                                if (Creature* rightFoot = ObjectAccessor::GetCreature(*me, rightFootGUID))
                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, rightFoot);

                                molten = true;
                                healthPct = 0;
                                leftFootGUID.Clear();
                                rightFootGUID.Clear();
                                me->StopMoving();
                                me->ResetPlayerDamageReq();
                                me->RemoveAura(SPELL_RHYOLITH_OBSIDIAN_ARMOR);
                                me->RemoveAura(SPELL_RHYOLITH_BURNING_FEET);
                                UpdateVisualEntry(NPC_LORD_RHYOLITH_VISUAL_3, true);
                                me->SetInCombatWithZone();
                                me->PlayOneShotAnimKit(ANIM_KIT_STUMBLES);
                                summons.DespawnAll();
                                volcanos.DespawnAll();
                                events.CancelEventGroup(GROUP_OBSIDIAN);
                                events.ScheduleEvent(EVENT_RHYOLITH_CONCUSSIVE_STOMP, 10000);
                                events.ScheduleEvent(EVENT_RHYOLITH_MOLTEN, 7000);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_RHYOLITH_UNLEASHED_FLAME, 2500);

                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RHYOLITH_BALANCE_BAR);
                                me->CancelMissile(SPELL_RHYOLITH_SUMMON_FRAGMENT_OF_RHYOLITH);
                                me->CancelMissile(SPELL_RHYOLITH_SUMMON_SPARK_OF_RHYOLITH);
                                me->CancelMissile(SPELL_RHYOLITH_SUMMON_ARMOR_FRAGMENT);
                                me->CancelMissile(SPELL_RHYOLITH_VOLCANIC_BIRTH);
                                Talk(RHYOLITH_EMOTE_ARMOR_SHATTERED);
                                Talk(RHYOLITH_YELL_ARMOR_SHATTERED);
                            }
                            return;
                    }
                }

                uint32 clearDamage = uint32(damage / me->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_NORMAL));

                if (increase)
                    footDamage += clearDamage;
                else
                    footDamage -= clearDamage;

                if (footDamage < -(controlMaxDamage))
                    footDamage = -(controlMaxDamage);

                if (footDamage > controlMaxDamage)
                    footDamage = controlMaxDamage;

                float currPower = footDamage / controlTurnDamage;

                if (static_cast<uint8>(currPower) != static_cast<uint8>(turnPower))
                {
                    if (currPower < 25 && notAnAmbiTurner)
                        notAnAmbiTurner = false;

                    turnPower = currPower;
                    UpdatePower();
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_LEFT_FOOT_DAMAGE:
                        FootDamaged(data, false);
                        break;
                    case TYPE_RIGHT_FOOT_DAMAGE:
                        FootDamaged(data, true);
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_MOLTEN:
                        return uint8(!molten);
                    case TYPE_NOT_AN_AMBI_TURNER:
                        return uint8(notAnAmbiTurner);
                }

                return 0;
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                if (summon->GetEntry() == NPC_VOLCANO)
                    volcanos.Despawn(summon);
                else
                    summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_VOLCANO:
                        summoned->SetInCombatWithZone();
                        volcanos.Summon(summoned);
                        return;
                    case NPC_FRAGMENT_OF_RHYOLITH:
                        summoned->CastSpell(summoned, SPELL_FRAGMENT_MELTDOWN, false);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(RHYOLITH_YELL_PLAYER_KILLED);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                molten = false;
                Talk(RHYOLITH_YELL_AGGRO);
                me->CastSpell((Unit*)NULL, SPELL_RHYOLITH_BALANCE_BAR, false);
                UpdatePower();
                events.ScheduleEvent(EVENT_RHYOLITH_MOVEMENT, 1000, GROUP_OBSIDIAN);
                events.ScheduleEvent(EVENT_RHYOLITH_CONCUSSIVE_STOMP, 17000, GROUP_OBSIDIAN);
                events.ScheduleEvent(EVENT_RHYOLITH_CHECK_VOLCANOS, 19000, GROUP_OBSIDIAN);
                events.ScheduleEvent(EVENT_RHYOLITH_ACTIVATE_VOLCANO, urand(25000, 30000), GROUP_OBSIDIAN);
                events.ScheduleEvent(EVENT_RHYOLITH_LAVA_LINE, urand(15000, 30000), GROUP_OBSIDIAN);
                events.ScheduleEvent(EVENT_RHYOLITH_LEG_DAMAGE_RESET, 5000, GROUP_OBSIDIAN);
                events.ScheduleEvent(EVENT_RHYOLITH_SUPERHEATED, 300000);
                events.ScheduleEvent(EVENT_RHYOLITH_CHECK_PLAYERS_AREA, 1000);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, false);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                me->CastCustomSpell(SPELL_RHYOLITH_OBSIDIAN_ARMOR, SPELLVALUE_AURA_STACK, 80, me, false);
                Position pos;
                me->GetPosition(&pos);

                if (Creature* leftFoot = me->SummonCreature(NPC_LEFT_FOOT, pos))
                {
                    leftFoot->SetVisible(false);
                    leftFootGUID = leftFoot->GetGUID();
                    leftFoot->CastCustomSpell(SPELL_RHYOLITH_RIDE_VEHICLE_FOOT, SPELLVALUE_BASE_POINT0, 1, me, TRIGGERED_IGNORE_CASTER_MOUNTED_OR_ON_VEHICLE);
                    leftFoot->SetVisible(true);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, leftFoot);
                    leftFoot->SetInCombatWithZone();
                    leftFoot->CastCustomSpell(SPELL_RHYOLITH_OBSIDIAN_ARMOR, SPELLVALUE_AURA_STACK, 80, leftFoot, false);
                }

                if (Creature* rightFoot = me->SummonCreature(NPC_RIGHT_FOOT, pos))
                {
                    rightFoot->SetVisible(false);
                    rightFootGUID = rightFoot->GetGUID();
                    rightFoot->CastCustomSpell(SPELL_RHYOLITH_RIDE_VEHICLE_FOOT, SPELLVALUE_BASE_POINT0, 2, me, TRIGGERED_IGNORE_CASTER_MOUNTED_OR_ON_VEHICLE);
                    rightFoot->SetVisible(true);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, rightFoot);
                    rightFoot->SetInCombatWithZone();
                    rightFoot->CastCustomSpell(SPELL_RHYOLITH_OBSIDIAN_ARMOR, SPELLVALUE_AURA_STACK, 80, rightFoot, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(RHYOLITH_YELL_DEATH);
                volcanos.DespawnAll();
                exploiters.clear();
                ResetCraters();
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RHYOLITH_BALANCE_BAR);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                turnPower = 0;
                UpdatePower(0);
                me->CancelMissile(SPELL_RHYOLITH_SUMMON_FRAGMENT_OF_RHYOLITH);
                me->CancelMissile(SPELL_RHYOLITH_SUMMON_SPARK_OF_RHYOLITH);
                me->CancelMissile(SPELL_RHYOLITH_SUMMON_ARMOR_FRAGMENT);
                me->CancelMissile(SPELL_RHYOLITH_VOLCANIC_BIRTH);

                if (Creature* leftFoot = ObjectAccessor::GetCreature(*me, leftFootGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, leftFoot);

                if (Creature* rightFoot = ObjectAccessor::GetCreature(*me, rightFootGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, rightFoot);
            }

            void UpdateArmor(uint32 spellId, int32 stack)
            {
                if (Aura* aura = me->GetAura(spellId))
                    aura->ModStackAmount(stack);

                if (Creature* leftFoot = ObjectAccessor::GetCreature(*me, leftFootGUID))
                    if (Aura* aura = leftFoot->GetAura(spellId))
                        aura->ModStackAmount(stack);

                if (Creature* rightFoot = ObjectAccessor::GetCreature(*me, rightFootGUID))
                    if (Aura* aura = rightFoot->GetAura(spellId))
                        aura->ModStackAmount(stack);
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
                        case EVENT_RHYOLITH_MOVEMENT:
                            {
                                float x, y, z;
                                me->GetNearPoint2D(x, y, 1.0f, me->GetOrientation());
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                                LiquidData data;

                                if (me->GetBaseMap()->getLiquidStatus(x, y, z, MAP_ALL_LIQUIDS, &data) != LIQUID_MAP_NO_WATER && canDrinkMagma)
                                {
                                    Talk(RHYOLITH_EMOTE_DRINK_MAGMA);
                                    canDrinkMagma = false;
                                    me->StopMoving();
                                    me->CastSpell(me, SPELL_RHYOLITH_DRINK_MAGMA, false);
                                    events.ScheduleEvent(EVENT_RHYOLITH_MOLTEN_SPEW, 1000, GROUP_OBSIDIAN);
                                    events.ScheduleEvent(EVENT_RHYOLITH_RESET_DRINK_MAGMA, 10000);
                                }
                                else
                                {
                                    float agnle = me->GetOrientation() - (turnPower * POWER_ANGLE * M_PI / 180);
                                    me->GetNearPoint2D(x, y, 5.0f, agnle);
                                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                                    Movement::MoveSplineInit init(me);
                                    init.MoveTo(x, y, z, false);
                                    init.Launch();
                                    UpdatePower();
                                    events.ScheduleEvent(EVENT_RHYOLITH_MOVEMENT, 1000, GROUP_OBSIDIAN);
                                }
                            }
                            break;
                        case EVENT_RHYOLITH_RESET_DRINK_MAGMA:
                            canDrinkMagma = true;
                            break;
                        case EVENT_RHYOLITH_MOLTEN_SPEW:
                            me->SetFacingTo(me->GetAngle(&PlatformCenter));
                            me->CastSpell(me, SPELL_RHYOLITH_MOLTEN_SPEW, false);
                            events.ScheduleEvent(EVENT_RHYOLITH_MOVEMENT_RESET, 4000, GROUP_OBSIDIAN);
                            break;
                        case EVENT_RHYOLITH_LEG_DAMAGE_RESET:
                            {
                                if (footDamage > 0)
                                {
                                    if (footDamage <= controlTurnDamage)
                                        footDamage = 0;
                                    else
                                        footDamage -= controlTurnDamage;
                                }
                                else if (footDamage < 0)
                                {
                                    if (footDamage >= -controlTurnDamage)
                                        footDamage = 0;
                                    else
                                        footDamage += controlTurnDamage;
                                }

                                float currPower = footDamage / controlTurnDamage;

                                if (static_cast<uint8>(currPower) != static_cast<uint8>(turnPower))
                                {
                                    turnPower = currPower;
                                    UpdatePower();
                                }

                                events.ScheduleEvent(EVENT_RHYOLITH_LEG_DAMAGE_RESET, 1000, GROUP_OBSIDIAN);
                            }
                            break;
                        case EVENT_RHYOLITH_MOVEMENT_RESET:
                            footDamage = 0;
                            turnPower = 0;
                            UpdatePower();
                            events.ScheduleEvent(EVENT_RHYOLITH_MOVEMENT, 500, GROUP_OBSIDIAN);
                            break;
                        case EVENT_RHYOLITH_CONCUSSIVE_STOMP:
                            {
                                Talk(RHYOLITH_YELL_STOMP);
                                me->StopMoving();
                                me->CastSpell(me, SPELL_RHYOLITH_CONCUSSIVE_STOMP, false);
                                events.ScheduleEvent(EVENT_RHYOLITH_WEAK_MOLTEN_ARMOR, 3000);
                                events.ScheduleEvent(EVENT_RHYOLITH_CONCUSSIVE_STOMP, 30000, GROUP_OBSIDIAN);

                                if (!molten)
                                    events.ScheduleEvent(EVENT_RHYOLITH_SUMMON_ROCK_ELEMENTALS, 5500, GROUP_OBSIDIAN);
                            }
                            break;
                        case EVENT_RHYOLITH_SUMMON_ROCK_ELEMENTALS:
                            me->CastSpell(me, SPELL_RHYOLITH_SUMMON_ROCK_ELEMENTALS, false);
                            break;
                        case EVENT_RHYOLITH_WEAK_MOLTEN_ARMOR:
                            UpdateArmor(SPELL_RHYOLITH_MOLTEN_ARMOR, -1);
                            break;
                        case EVENT_RHYOLITH_CHECK_VOLCANOS:
                            {
                                for (SummonList::iterator itr = volcanos.begin(); itr != volcanos.end(); )
                                {
                                    if (Creature* volcano = ObjectAccessor::GetCreature(*me, *itr))
                                    {
                                        if (me->GetExactDist2dSq(volcano) <= 225.f)
                                        {
                                            if (volcano->HasAura(SPELL_VOLCANO_ERUPTION))
                                            {
                                                Map::PlayerList const& PlayerList = me->GetMap()->GetPlayers();

                                                for (Map::PlayerList::const_iterator itr = PlayerList.begin(); itr != PlayerList.end(); ++itr)
                                                    if (Player* player = itr->GetSource())
                                                        player->RemoveAurasDueToSpell(SPELL_VOLCANO_ERUPTION_DEBUFF, volcano->GetGUID());

                                                if (IsHeroic())
                                                    for (int i = 0; i < 5; ++i)
                                                        me->CastSpell((Unit*)NULL, SPELL_RHYOLITH_SUMMON_ARMOR_FRAGMENT, false);

                                                Talk(RHYOLITH_EMOTE_ARMOR_WEAKENED);
                                                Talk(RHYOLITH_YELL_ARMOR_WEAKENED);
                                                UpdateArmor(SPELL_RHYOLITH_OBSIDIAN_ARMOR, IsHeroic() ? -10 : -16);
                                            }
                                            else
                                                volcano->CastCustomSpell(SPELL_RHYOLITH_MOLTEN_ARMOR, SPELLVALUE_AURA_STACK, 2);

                                            if (volcano->IsAIEnabled())
                                                volcano->GetAI()->DoAction(ACTION_VOLCANO_CRUSHED);

                                            craters.push_back(*itr);
                                            itr = volcanos.erase(itr);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }

                                events.ScheduleEvent(EVENT_RHYOLITH_CHECK_VOLCANOS, 250, GROUP_OBSIDIAN);
                            }
                            break;
                        case EVENT_RHYOLITH_ACTIVATE_VOLCANO:
                            Talk(RHYOLITH_YELL_ACTIVATING_VOLCANO);
                            me->CastSpell((Unit*)NULL, SPELL_RHYOLITH_HEATED_VOLCANO, false);
                            events.ScheduleEvent(EVENT_RHYOLITH_ACTIVATE_VOLCANO, urand(15000, 30000), GROUP_OBSIDIAN);
                            break;
                        case EVENT_RHYOLITH_LAVA_LINE:
                            me->CastSpell((Unit*)NULL, SPELL_RHYOLITH_LAVA_LINE, false);
                            events.ScheduleEvent(EVENT_RHYOLITH_LAVA_LINE, urand(25000, 35000), GROUP_OBSIDIAN);
                            break;
                        case EVENT_RHYOLITH_SUPERHEATED:
                            me->CastSpell(me, SPELL_RHYOLITH_SUPERHEATED, false);
                            events.ScheduleEvent(EVENT_RHYOLITH_SUPERHEATED, 10000);
                            break;
                        case EVENT_RHYOLITH_MOLTEN:
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->SetUInt32Value(UNIT_FIELD_FLAGS_2, 0);
                            me->CastSpell(me, SPELL_RHYOLITH_IMMOLATION, false);
                            break;
                        case EVENT_RHYOLITH_UNLEASHED_FLAME:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.f, true))
                                    me->CastSpell(target, SPELL_RHYOLITH_UNLEASHED_FLAME, false);

                                events.ScheduleEvent(EVENT_RHYOLITH_UNLEASHED_FLAME, urand(3500, 7000));
                            }
                            break;
                        case EVENT_RHYOLITH_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer(*me, itr->first))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), POSITION_GOUND_Z);
                                        float dist = target->GetExactDist2dSq(-371.f, -315.f);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || dist > 5000.f) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(RHYOLITH_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_RHYOLITH_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_RHYOLITH_CHEATER_BURNING))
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
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), POSITION_GOUND_Z);
                                        float dist = target->GetExactDist2dSq(-371.f, -315.f);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || dist > 5000.f) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                exploiters.insert(std::make_pair(target->GetGUID(), 1));
                                    }
                                }

                                events.ScheduleEvent(EVENT_RHYOLITH_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rhyolith_left_foot : public CreatureScript
{
    public:
        npc_rhyolith_left_foot() : CreatureScript("npc_rhyolith_left_foot") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_rhyolith_left_footAI (creature);
        }

        struct npc_rhyolith_left_footAI : public ScriptedAI
        {
            npc_rhyolith_left_footAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (Creature* rhyolith = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LORD_RHYOLITH)))
                    if (rhyolith->IsAIEnabled())
                        rhyolith->GetAI()->SetData(TYPE_LEFT_FOOT_DAMAGE, damage);

                damage = 0;
            }
        };
};

class npc_rhyolith_right_foot : public CreatureScript
{
    public:
        npc_rhyolith_right_foot() : CreatureScript("npc_rhyolith_right_foot") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_rhyolith_right_footAI (creature);
        }

        struct npc_rhyolith_right_footAI : public ScriptedAI
        {
            npc_rhyolith_right_footAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (Creature* rhyolith = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LORD_RHYOLITH)))
                    if (rhyolith->IsAIEnabled())
                        rhyolith->GetAI()->SetData(TYPE_RIGHT_FOOT_DAMAGE, damage);

                damage = 0;
            }
        };
};

class npc_rhyolith_volcano : public CreatureScript
{
    public:
        npc_rhyolith_volcano() : CreatureScript("npc_rhyolith_volcano") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_rhyolith_volcanoAI (creature);
        }

        struct npc_rhyolith_volcanoAI : public ScriptedAI
        {
            npc_rhyolith_volcanoAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            ObjectGuid pillarGUID;

            void InitializeAI()
            {
                ASSERT(instance);
                me->CastSpell(me, SPELL_VOLCANO_VOLCANO_BASE, false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                pillarGUID.Clear();
                me->SetReactState(REACT_PASSIVE);
            }

            void UpdateVisualEntry(uint32 entry)
            {
                CreatureTemplate const* c_info = sObjectMgr->GetCreatureTemplate(entry);

                if (c_info)
                {
                    me->SetEntry(c_info->Entry);
                    me->SetDisplayId(c_info->Modelid1);
                    me->SetNativeDisplayId(c_info->Modelid1);
                }
            }

            void EnterEvadeMode()
            {
                if (Creature* pillar = ObjectAccessor::GetCreature(*me, pillarGUID))
                    pillar->DespawnOrUnsummon();

                me->CancelMissile(SPELL_VOLCANO_MAGMA_FLOW);
                me->RemoveDynObject(SPELL_VOLCANO_MAGMA_FLOW);
                me->DespawnOrUnsummon();
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (summoner->GetEntry() == NPC_KAR_THE_EVERBURNING)
                {
                    DoAction(ACTION_VOLCANO_ACTIVATED);
                    events.ScheduleEvent(EVENT_VOLCANO_LAVA_STRIKE, 1500);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_VOLCANO_ACTIVATED:
                        UpdateVisualEntry(NPC_VOLCANO_ERUPT);
                        events.ScheduleEvent(EVENT_VOLCANO_ERUPTION, 1000);
                        break;
                    case ACTION_VOLCANO_CRUSHED:
                        me->RemoveAura(SPELL_VOLCANO_ERUPTION);
                        me->CastSpell(me, SPELL_VOLCANO_EXPLOSION, false);
                        me->CastSpell(me, SPELL_VOLCANO_MAGMA, false);
                        UpdateVisualEntry(NPC_CRATER);
                        events.Reset();
                        events.ScheduleEvent(EVENT_VOLCANO_SUMMON_PILLAR, urand(10000, 25000));
                        break;
                }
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
                        case EVENT_VOLCANO_ERUPTION:
                            me->CastSpell(me, SPELL_VOLCANO_ERUPTION, false);
                            break;
                        case EVENT_VOLCANO_LAVA_STRIKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                    me->CastSpell(target, SPELL_VOLCANO_LAVA_STRIKE, false);

                                events.ScheduleEvent(EVENT_VOLCANO_LAVA_STRIKE, urand(1500, 3000));
                            }
                            break;
                        case EVENT_VOLCANO_SUMMON_PILLAR:
                            {
                                float x, y, z, o;
                                me->GetPosition(x, y, z, o);

                                if (Creature* pillar = me->SummonCreature(NPC_PILLAR, x, y, z - 6.0f, o, TEMPSUMMON_TIMED_DESPAWN, 15000))
                                {
                                    pillarGUID = pillar->GetGUID();
                                    pillar->CastSpell(pillar, SPELL_VOLCANO_LAVA_TUBE, false);
                                    Movement::MoveSplineInit init(pillar);
                                    init.MoveTo(x, y, z, false);
                                    init.SetFly();
                                    init.SetVelocity(4.5f);
                                    init.Launch();
                                }

                                events.ScheduleEvent(EVENT_VOLCANO_MAGMA_FLOW, 1500);
                            }
                            break;
                        case EVENT_VOLCANO_MAGMA_FLOW:
                            me->CastSpell(me, SPELL_VOLCANO_MAGMA_FLOW_MAIN_AURA, false);
                            events.ScheduleEvent(EVENT_VOLCANO_EXTINCT, 11000);
                            break;
                        case EVENT_VOLCANO_EXTINCT:
                            {
                                if (Creature* pillar = ObjectAccessor::GetCreature(*me, pillarGUID))
                                {
                                    float x, y, z;
                                    pillar->GetPosition(x, y, z);
                                    Movement::MoveSplineInit init(pillar);
                                    init.MoveTo(x, y, z - 6.0f, false);
                                    init.SetFly();
                                    init.SetVelocity(2.0f);
                                    init.Launch();
                                }

                                me->DespawnOrUnsummon(1500);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_rhyolith_spark_of_rhyolith : public CreatureScript
{
    public:
        npc_rhyolith_spark_of_rhyolith() : CreatureScript("npc_rhyolith_spark_of_rhyolith") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_rhyolith_spark_of_rhyolithAI (creature);
        }

        struct npc_rhyolith_spark_of_rhyolithAI : public ScriptedAI
        {
            npc_rhyolith_spark_of_rhyolithAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_SPARK_IMMOLATION, false);
                events.ScheduleEvent(EVENT_SPARK_INFERNAL_RAGE, 5000);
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

                if (events.ExecuteEvent() == EVENT_SPARK_INFERNAL_RAGE)
                {
                    me->CastSpell(me, SPELL_SPARK_INFERNAL_RAGE, false);
                    events.ScheduleEvent(EVENT_SPARK_INFERNAL_RAGE, 5000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rhyolith_liquid_obsidian : public CreatureScript
{
    public:
        npc_rhyolith_liquid_obsidian() : CreatureScript("npc_rhyolith_liquid_obsidian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_rhyolith_liquid_obsidianAI (creature);
        }

        struct npc_rhyolith_liquid_obsidianAI : public ScriptedAI
        {
            npc_rhyolith_liquid_obsidianAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LIQUID_OBSIDIAN_MOVE_TO_RHYOLITH, 250);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_STUNNED) || me->HasUnitState(UNIT_STATE_ROOT))
                    return;

                if (events.ExecuteEvent() == EVENT_LIQUID_OBSIDIAN_MOVE_TO_RHYOLITH)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        if (me->GetExactDist2dSq(summoner) <= 50.0f)
                        {
                            me->CastSpell(me, SPELL_OBSIDIAN_FUSE, false);
                            return;
                        }

                        Movement::MoveSplineInit init(me);
                        init.SetFacing(summoner);
                        me->GetMotionMaster()->MovePointSmooth(*summoner, false, false, 0.f, 0.f, &init);
                    }

                    events.ScheduleEvent(EVENT_LIQUID_OBSIDIAN_MOVE_TO_RHYOLITH, 500);
                }
            }
        };
};

class npc_rhyolith_unleashed_flame : public CreatureScript
{
    public:
        npc_rhyolith_unleashed_flame() : CreatureScript("npc_rhyolith_unleashed_flame") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_rhyolith_unleashed_flameAI(creature);
        }

        struct npc_rhyolith_unleashed_flameAI : public ScriptedAI
        {
            npc_rhyolith_unleashed_flameAI(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLAME_MOVE_AROUND_RHYOLITH          = 1,
            };

            EventMap events;
            bool clockwise;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, SPELL_UNLEASHED_FLAME, false);
                me->CastSpell((Unit*)NULL, SPELL_UNLEASHED_FLAME_VISUAL, false);
                clockwise = bool(urand(0, 1));
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLAME_MOVE_AROUND_RHYOLITH, 200);
            }

            void FillCirclePath(Position const& centerPos, float radius, float z, Movement::PointsArray& path)
            {
                float step = clockwise ? -M_PI / 8.0f : M_PI / 8.0f;
                float angle = centerPos.GetAngle(me->GetPositionX(), me->GetPositionY());

                for (uint8 i = 0; i < 16; angle += step, ++i)
                {
                    G3D::Vector3 point;
                    float _dist = frand(-3.5f, 3.5f);
                    point.x = centerPos.GetPositionX() + (radius + _dist) * cosf(angle);
                    point.y = centerPos.GetPositionY() + (radius + _dist) * sinf(angle);
                    point.z = z;
                    path.push_back(point);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FLAME_MOVE_AROUND_RHYOLITH)
                {
                    if (Unit* target = me->ToTempSummon()->GetSummoner())
                    {
                        Movement::MoveSplineInit init(me);
                        FillCirclePath(*target, 15.f, target->GetPositionZ(), init.Path());
                        init.SetFly();
                        init.SetSmooth();
                        init.SetUncompressed();
                        init.SetVelocity(7.5f);
                        init.Launch();
                    }

                    events.ScheduleEvent(EVENT_FLAME_MOVE_AROUND_RHYOLITH, urand(1500, 3000));
                }
            }
        };
};

class spell_rhyolith_concussive_stomp : public SpellScriptLoader
{
    public:
        spell_rhyolith_concussive_stomp() : SpellScriptLoader("spell_rhyolith_concussive_stomp") { }

    private:
        class spell_rhyolith_concussive_stomp_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_concussive_stomp_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                if (Unit* caster = GetCaster())
                {
                    if (caster->IsAIEnabled())
                    {
                        if (caster->GetAI()->GetData(TYPE_MOLTEN))
                        {
                            Position castPos[4]=
                            {
                                {-381.0f, -333.0f, 100.0f, 0.0f},
                                {-354.0f, -295.0f, 100.0f, 0.0f},
                                {-356.0f, -336.0f, 100.0f, 0.0f},
                                {-394.0f, -304.0f, 100.0f, 0.0f},
                            };

                            std::random_shuffle(castPos, castPos + 4);

                            uint8 toSpawnCount = urand(2, 3);
                            uint8 i = 0;

                            while (i < 4 && toSpawnCount)
                            {
                                ++i;

                                if (caster->GetExactDist2dSq(&castPos[i]) > 400.f)
                                {
                                    --toSpawnCount;
                                    caster->CastSpell(castPos[i], GetSpellInfo()->Effects[effIndex].BasePoints, false);
                                }
                            }
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_concussive_stomp_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_rhyolith_concussive_stomp_SpellScript();
        }
};

class spell_rhyolith_heated_volcano : public SpellScriptLoader
{
    public:
        spell_rhyolith_heated_volcano() : SpellScriptLoader("spell_rhyolith_heated_volcano") { }

    private:
        class spell_rhyolith_heated_volcano_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_heated_volcano_SpellScript);

            class OrientationOrderPred
            {
                public:
                    OrientationOrderPred(WorldObject const* _caster) : caster(_caster) { }

                    bool operator()(WorldObject const* a, WorldObject const* b) const
                    {
                        return std::abs(caster->GetRelativeAngle(a)) < std::abs(caster->GetRelativeAngle(b));
                    }

                private:
                    WorldObject const* caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                if (Unit* caster = GetCaster())
                    targets.sort(OrientationOrderPred(caster));

                targets.resize(1);
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_VOLCANO_ACTIVATED);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_heated_volcano_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_heated_volcano_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_rhyolith_heated_volcano_SpellScript();
        }
};

class spell_rhyolith_magma_flow : public SpellScriptLoader
{
    public:
        spell_rhyolith_magma_flow() : SpellScriptLoader("spell_rhyolith_magma_flow") { }

        class spell_rhyolith_magma_flow_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rhyolith_magma_flow_AuraScript)

            struct Flow
            {
                std::vector<G3D::Vector3> flow;
                uint8 currPoint;
                uint8 lastPoint;
                double time;
                double timeSeg;
            };

            Flow flows[5];

            G3D::Vector3 catmullRomApproximation(double t, G3D::Vector3 const &p1, G3D::Vector3 const &p2, G3D::Vector3 const &p3, G3D::Vector3 const &p4)
            {
                double const b1 = 0.5 * (2.0 * (t * t) - (t * t * t) - t);
                double const b2 = 0.5 * (3.0 * (t * t * t) - 5.0 * (t * t) + 2.0);
                double const b3 = 0.5 * (4.0 * (t * t) - 3.0 * (t * t * t) + t);
                double const b4 = 0.5 * ((t * t * t) - (t * t));
                return b1 * p1 + b2 * p2 + b3 * p3 + b4 * p4;
            }

            double Dist(G3D::Vector3 const &p1, G3D::Vector3 const &p2)
            {
                double dx = p1.x - p2.x;
                double dy = p1.y - p2.y;
                return sqrt(dx * dx + dy * dy);
            }

            void InitFlow(Unit* caster, int id, float angle)
            {
                float x, y, z;
                float dist = 0.0f;
                int i = 1;
                caster->GetPosition(x, y, z);
                G3D::Vector3 point(x, y, z);
                flows[id].flow.resize(i);
                flows[id].flow[0] = point;

                while (dist < 35)
                {
                    caster->GetNearPoint2D(x, y, dist, angle + frand(-M_PI / 30, M_PI / 30));
                    z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, POSITION_GOUND_Z, true, 20.0f);
                    G3D::Vector3 point(x, y, z);
                    flows[id].flow.resize(i + 1);
                    flows[id].flow[i] = point;
                    dist += frand(5.0f, 10.0f);
                    ++i;
                }

                flows[id].flow.resize(i + 1);
                flows[id].flow[i] = flows[id].flow[i - 1];
                flows[id].currPoint = 1;
                flows[id].lastPoint = flows[id].flow.size() - 1;
                flows[id].timeSeg = 1.0 / Dist(flows[id].flow[flows[id].currPoint], flows[id].flow[flows[id].currPoint + 1]);
                flows[id].time = 0;
            }

            void FillFlow(Unit* caster, int id)
            {
                if (flows[id].flow.empty())
                    return;

                if (flows[id].time >= 1.0)
                {
                    ++flows[id].currPoint;

                    if ((flows[id].currPoint + 2) > flows[id].lastPoint)
                    {
                        flows[id].flow.clear();
                        return;
                    }

                    flows[id].timeSeg = 1.0 / Dist(flows[id].flow[flows[id].currPoint], flows[id].flow[flows[id].currPoint + 1]);
                    flows[id].time = 0;
                }

                G3D::Vector3 pt(catmullRomApproximation(flows[id].time, flows[id].flow[flows[id].currPoint - 1], flows[id].flow[flows[id].currPoint], flows[id].flow[flows[id].currPoint + 1], flows[id].flow[flows[id].currPoint + 2]));
                flows[id].time += flows[id].timeSeg;
                pt.z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), pt.x, pt.y, POSITION_GOUND_Z, true, 20.0f);
                LiquidData data;

                if (caster->GetBaseMap()->getLiquidStatus(pt.x, pt.y, pt.z, MAP_ALL_LIQUIDS, &data) != LIQUID_MAP_NO_WATER)
                {
                    flows[id].flow.clear();
                    return;
                }

                caster->CastSpell(pt.x, pt.y, pt.z, SPELL_VOLCANO_MAGMA_FLOW, true);
            }

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetTarget())
                    for (int i = 0; i < 5; ++i)
                        InitFlow(caster, i, caster->GetOrientation() + i * frand(M_PI / 2.5f, M_PI / 2.4f));
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* caster = GetTarget();

                if (!caster)
                    return;

                const Unit::DynObjectList& dList = caster->getDynObjectList();

                for (Unit::DynObjectList::const_iterator itr = dList.begin(); itr != dList.end(); ++itr)
                {
                    DynamicObject* dynObj = *itr;

                    if (dynObj->GetSpellId() == SPELL_VOLCANO_MAGMA_FLOW)
                    {
                        float x, y, z;
                        dynObj->GetPosition(x, y, z);
                        dynObj->SetDuration(1500);
                        caster->CastSpell(x, y, z, 97234, false);
                    }
                }
            }

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetTarget())
                    for (int i = 0; i < 5; ++i)
                        FillFlow(caster, i);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_rhyolith_magma_flow_AuraScript::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectApplyFn(spell_rhyolith_magma_flow_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_rhyolith_magma_flow_AuraScript::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_rhyolith_magma_flow_AuraScript();
        }
};

class spell_rhyolith_lava_strike_cosmetic_visual : public SpellScriptLoader
{
    public:
        spell_rhyolith_lava_strike_cosmetic_visual() : SpellScriptLoader("spell_rhyolith_lava_strike_cosmetic_visual") { }

    private:
        class spell_rhyolith_lava_strike_cosmetic_visual_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_lava_strike_cosmetic_visual_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {frand(-50.0f, 50.0f), frand(-50.0f, 50.0f), frand(35.0f, 70.0f), 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_rhyolith_lava_strike_cosmetic_visual_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_rhyolith_lava_strike_cosmetic_visual_SpellScript();
        }
};

class spell_rhyolith_lava_strike_player_selector : public SpellScriptLoader
{
    public:
        spell_rhyolith_lava_strike_player_selector() : SpellScriptLoader("spell_rhyolith_lava_strike_player_selector") { }

    private:
        class spell_rhyolith_lava_strike_player_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_lava_strike_player_selector_SpellScript)

            void FilterTargets(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!caster)
                    return;

                uint8 count = caster->GetMap()->Is25ManRaid() ? 6 : 3;
                Trinity::Containers::RandomResizeList(targets, count);
            }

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
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_lava_strike_player_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_lava_strike_player_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_rhyolith_lava_strike_player_selector_SpellScript();
        }
};

class spell_rhyolith_summon_rock_elementals : public SpellScriptLoader
{
    public:
        spell_rhyolith_summon_rock_elementals() : SpellScriptLoader("spell_rhyolith_summon_rock_elementals") { }

    private:
        class spell_rhyolith_summon_rock_elementals_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_summon_rock_elementals_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (urand(0, 1))
                {
                    for (int i = 0; i < 5; ++i)
                        caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].BasePoints, true);
                }
                else
                    caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_1].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_summon_rock_elementals_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_rhyolith_summon_rock_elementals_SpellScript();
        }
};

class spell_rhyolith_meltdown : public SpellScriptLoader
{
    public:
        spell_rhyolith_meltdown() : SpellScriptLoader("spell_rhyolith_meltdown") { }

    private:
        class spell_rhyolith_meltdown_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_meltdown_SpellScript)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    Trinity::Containers::RandomResizeList(targets, 1);
                    SetExplTargetDest(*targets.front());
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void CorrectDamage(SpellEffIndex effIndex)
            {
                if (Unit* caster = GetCaster())
                    SetHitDamage(int32(caster->GetHealth() * GetSpellInfo()->Effects[effIndex].BasePoints / 100));
            }

            void ExtraEffect()
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, GetSpellInfo()->Effects[EFFECT_1].TriggerSpell, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_meltdown_SpellScript::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_meltdown_SpellScript::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_meltdown_SpellScript::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
                AfterHit += SpellHitFn(spell_rhyolith_meltdown_SpellScript::ExtraEffect);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_rhyolith_meltdown_SpellScript();
        }
};

class spell_rhyolith_fuse : public SpellScriptLoader
{
    public:
        spell_rhyolith_fuse() : SpellScriptLoader("spell_rhyolith_fuse") { }

    private:
        class spell_rhyolith_fuse_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rhyolith_fuse_SpellScript);

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    Aura* aura = target->GetAura(SPELL_RHYOLITH_OBSIDIAN_ARMOR);

                    if (!aura)
                        aura = target->AddAura(SPELL_RHYOLITH_OBSIDIAN_ARMOR, target);
                    else
                        aura->ModStackAmount(1);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_fuse_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
                OnEffectHitTarget += SpellEffectFn(spell_rhyolith_fuse_SpellScript::ScriptEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_rhyolith_fuse_SpellScript();
        }
};

class achievement_rhyolith_not_an_ambi_turner : public AchievementCriteriaScript
{
    public:
        achievement_rhyolith_not_an_ambi_turner() : AchievementCriteriaScript("achievement_rhyolith_not_an_ambi_turner") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_NOT_AN_AMBI_TURNER));

            return false;
        }
};

void AddSC_boss_lord_rhyolith()
{
    new boss_lord_rhyolith();
    new npc_rhyolith_left_foot();
    new npc_rhyolith_right_foot();
    new npc_rhyolith_volcano();
    new npc_rhyolith_spark_of_rhyolith();
    new npc_rhyolith_liquid_obsidian();
    new npc_rhyolith_unleashed_flame();

    new spell_rhyolith_concussive_stomp();
    new spell_rhyolith_heated_volcano();
    new spell_rhyolith_magma_flow();
    new spell_rhyolith_lava_strike_cosmetic_visual();
    new spell_rhyolith_lava_strike_player_selector();
    new spell_rhyolith_summon_rock_elementals();
    new spell_rhyolith_meltdown();
    new spell_rhyolith_fuse();

    new achievement_rhyolith_not_an_ambi_turner();
}

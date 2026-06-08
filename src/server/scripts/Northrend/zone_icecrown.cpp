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

#include "ScriptedEscortAI.h"
#include "ScriptedGossip.h"
#include "Vehicle.h"
#include "ObjectVisitors.hpp"

class npc_at_faction_valiant_generic : public CreatureScript
{
public:
    npc_at_faction_valiant_generic() : CreatureScript("npc_at_faction_valiant_generic") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            ACTION_REACHED_POINT            = 0,
            ACTION_START_FIGHT,
            ACTION_RESET,

            SAY_START                       = 0,
            SAY_PLAYER_DEFEATED,
            SAY_PLAYER_WIN,

            SPELL_DEFENSE_TRIGGER           = 64223,
            SPELL_DEFENSE                   = 62719,

            SPELL_CHARGE                    = 63010,
            SPELL_THRUST                    = 62544,
            SPELL_SHIELD_BREAKER            = 62575,

            EVENT_THRUST                    = 1,
            EVENT_MOVE_AWAY,
            EVENT_CHARGE,
            EVENT_SHIELD_BREAKER,

            SPELL_MARK_OF_THE_VALIANT       = 62724,
            SPELL_MARK_OF_THE_CHAMPION      = 63596
        };

        ObjectGuid playerGUID;
        EventMap events;

        void Reset() override
        {
            me->setFaction(35);
            me->RemoveAurasDueToSpell(SPELL_DEFENSE);
        }

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            player->CLOSE_GOSSIP_MENU();

            playerGUID = player->GetGUID();

            for (uint8 i = 0; i < 3; i++)
                me->AddAura(SPELL_DEFENSE, me);

            me->GetMotionMaster()->MoveSplinePoint(me->GetNearPosition(15.0f, 0.0f), 0.0f, false);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_POINT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(me->GetSplineDuration() + 90000));
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_REACHED_POINT)
            {
                DoCast(me, SPELL_DEFENSE_TRIGGER, true);
                Talk(SAY_START, playerGUID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(2000));
            }
            else if (action == ACTION_START_FIGHT)
            {
                me->setFaction(14);

                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                {
                    if (Unit* horse = player->GetVehicleBase())
                    {
                        AttackStart(horse);
                        DoCast(horse, SPELL_CHARGE);
                    }
                }

                events.ScheduleEvent(EVENT_THRUST, me->GetSplineDuration() + 1000);
                events.ScheduleEvent(EVENT_MOVE_AWAY, 10000);
                events.ScheduleEvent(EVENT_CHARGE, 5000);
                events.ScheduleEvent(EVENT_SHIELD_BREAKER, 5000);
            }
            else if (action == ACTION_RESET)
            {
                me->setFaction(35);
                EnterEvadeMode();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->GetVictim() && !me->GetVictim()->GetVehicleKit())
            {
                EnterEvadeMode();
                return;
            }

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_THRUST:
                        DoCastVictim(SPELL_THRUST);
                        events.ScheduleEvent(EVENT_THRUST, urand(1500, 4000));
                        break;
                    case EVENT_MOVE_AWAY:
                        me->GetMotionMaster()->MoveSplinePoint(me->GetNearPosition(15.0f, 0.0f));
                        events.RescheduleEvent(EVENT_CHARGE, me->GetSplineDuration());
                        events.ScheduleEvent(EVENT_MOVE_AWAY, 10000);
                        break;
                    case EVENT_CHARGE:
                        if (me->GetVictim() && me->IsWithinDist(me->GetVictim(), 15.0f))
                            events.ScheduleEvent(EVENT_CHARGE, 1000);
                        else
                        {
                            DoCastVictim(SPELL_CHARGE);
                            events.ScheduleEvent(EVENT_CHARGE, 8000);
                        }
                        break;
                    case EVENT_SHIELD_BREAKER:
                        if (me->GetVictim() && me->IsWithinDist(me->GetVictim(), 15.0f))
                            events.ScheduleEvent(EVENT_SHIELD_BREAKER, 1000);
                        else
                        {
                            DoCastVictim(SPELL_SHIELD_BREAKER, true);
                            events.ScheduleEvent(EVENT_SHIELD_BREAKER, 5000);
                        }
                        break;
                }
            }
        }

        void KilledUnit(Unit* who) override
        {
            if (who && who->GetGUID() == playerGUID)
            {
                Talk(SAY_PLAYER_DEFEATED);
                EnterEvadeMode();
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
            {
                damage = 0;
                Talk(SAY_PLAYER_WIN);
                me->setFaction(35);
                DoReward();
                EnterEvadeMode();
            }
        }

        void DoReward()
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
            {
                uint32 spellIdBested = 64808;
                uint32 spellIdReward = SPELL_MARK_OF_THE_VALIANT;

                switch (me->GetEntry())
                {
                    case 33562: // Bested Exodar Valiant
                        spellIdBested = 64808;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33739: // Bested Exodar Champion
                        spellIdBested = 64808;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33559: // Bested Darnassus Valiant
                        spellIdBested = 64805;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33738: // Bested Darnassus Champion
                        spellIdBested = 64805;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33558: // Bested Gnomeregan Valiant
                        spellIdBested = 64809;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33740: // Bested Gnomeregan Champion
                        spellIdBested = 64809;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33564: // Bested Ironforge Valiant
                        spellIdBested = 64810;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33743: // Bested Ironforge Champion
                        spellIdBested = 64810;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33561: // Bested Stormwind Valiant
                        spellIdBested = 64814;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33747: // Bested Stormwind Champion
                        spellIdBested = 64814;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33384: // Bested the Undercity Valiant
                        spellIdBested = 64816;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33749: // Bested the Undercity Champion
                        spellIdBested = 64816;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33383: // Bested Thunder Bluff Valiant
                        spellIdBested = 64815;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33748: // Bested Thunder Bluff Champion
                        spellIdBested = 64815;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33382: // Bested Silvermoon Valiant
                        spellIdBested = 64813;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33746: // Bested Silvermoon Champion
                        spellIdBested = 64813;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33285: // Bested Sen'jin Valiant
                        spellIdBested = 64812;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33745: // Bested Sen'jin Champion
                        spellIdBested = 64812;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    case 33306: // Bested Orgrimmar Valiant
                        spellIdBested = 64811;
                        spellIdReward = SPELL_MARK_OF_THE_VALIANT;
                        break;
                    case 33744: // Bested Orgrimmar Champion
                        spellIdBested = 64811;
                        spellIdReward = SPELL_MARK_OF_THE_CHAMPION;
                        break;
                    default:
                        return;
                }

                player->CastSpell(player, spellIdReward, true);
                player->CastSpell(player, spellIdBested, true);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};


/*######
## npc_argent_valiant
######*/

enum ArgentValiant
{
    SPELL_CHARGE = 63010,
    SPELL_SHIELD_BREAKER = 65147,
    SPELL_KILL_CREDIT = 63049
};

class npc_argent_valiant : public CreatureScript
{
public:
    npc_argent_valiant() : CreatureScript("npc_argent_valiant") { }

    struct creature_script_impl : public npc_at_faction_valiant_generic::creature_script_impl
    {
        creature_script_impl(Creature* creature) : npc_at_faction_valiant_generic::creature_script_impl(creature) { }

        void sGossipSelect(Player* /*player*/, uint32 /*sender*/, uint32 /*action*/) override { }

        void Reset() override { }

        void EnterEvadeMode() override
        {
            me->AttackStop();
            me->CombatStop(true);
            me->StopMoving();
            me->setFaction(35);

            if (!playerGUID.IsEmpty())
                me->DespawnOrUnsummon(me->GetSplineDuration() + 1000);
        }

        void InitializeAI() override
        {
            if (me->IsSummon())
                playerGUID = me->ToTempSummon()->GetSummonerGUID();

            me->setFaction(35);
            me->GetMotionMaster()->MovePoint(0, 8599.258f, 963.951f, 547.553f);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(me->GetSplineDuration() + 90000));
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_START_FIGHT)
            {
                me->setFaction(14);

                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                {
                    if (Unit* horse = player->GetVehicleBase())
                    {
                        AttackStart(horse);
                        DoCast(horse, SPELL_CHARGE);
                    }
                }

                events.ScheduleEvent(EVENT_THRUST, me->GetSplineDuration() + 1000);
                events.ScheduleEvent(EVENT_MOVE_AWAY, 10000);
                events.ScheduleEvent(EVENT_CHARGE, 5000);
                events.ScheduleEvent(EVENT_SHIELD_BREAKER, 5000);
            }
            else if (action == ACTION_RESET)
            {
                me->setFaction(35);
                EnterEvadeMode();
            }
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth() && attacker->GetTypeId() == TYPEID_PLAYER)
            {
                damage = 0;

                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    player->CastSpell(player, SPELL_KILL_CREDIT, true);

                playerGUID.Clear();
                me->SetHomePosition(me->GetPosition());
                EnterEvadeMode();
                me->DespawnOrUnsummon(5000);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_argent_champion : public CreatureScript
{
public:
    npc_argent_champion() : CreatureScript("npc_argent_champion") { }

    struct creature_script_impl : public npc_at_faction_valiant_generic::creature_script_impl
    {
        creature_script_impl(Creature* creature) : npc_at_faction_valiant_generic::creature_script_impl(creature) { }

        void sGossipSelect(Player* /*player*/, uint32 /*sender*/, uint32 /*action*/) override { }

        void Reset() override { }

        void EnterEvadeMode() override
        {
            me->AttackStop();
            me->CombatStop(true);
            me->StopMoving();
            me->setFaction(35);

            if (!playerGUID.IsEmpty())
            {
                Talk(1);
                me->DespawnOrUnsummon(me->GetSplineDuration() + 1000);
            }
        }

        void InitializeAI() override
        {
            if (me->IsSummon())
                playerGUID = me->ToTempSummon()->GetSummonerGUID();

            for (uint8 i = 0; i < 3; i++)
                me->AddAura(SPELL_DEFENSE, me);

            me->setFaction(35);
            me->GetMotionMaster()->MoveSplinePoint(8562.08f, 1115.05f, 556.787f);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_POINT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(me->GetSplineDuration() + 90000));
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
            {
                damage = 0;

                if (Creature* danny = me->FindNearestCreature(33518, 200.0f))
                    danny->AI()->SetData(0, 1);

                Talk(2, playerGUID);
                playerGUID.Clear();
                me->SetHomePosition(me->GetPosition());
                EnterEvadeMode();
                me->DespawnOrUnsummon(5000);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};


/*######
## npc_guardian_pavilion
######*/

enum GuardianPavilion
{
    SPELL_TRESPASSER_H                            = 63987,
    AREA_SUNREAVER_PAVILION                       = 4676,

    AREA_SILVER_COVENANT_PAVILION                 = 4677,
    SPELL_TRESPASSER_A                            = 63986,
};

class npc_guardian_pavilion : public CreatureScript
{
public:
    npc_guardian_pavilion() : CreatureScript("npc_guardian_pavilion") { }

    struct npc_guardian_pavilionAI : public ScriptedAI
    {
        npc_guardian_pavilionAI(Creature* creature) : ScriptedAI(creature)
        {
            SetCombatMovement(false);
        }

        void MoveInLineOfSight(Unit* who) override

        {
            if (me->GetAreaId() != AREA_SUNREAVER_PAVILION && me->GetAreaId() != AREA_SILVER_COVENANT_PAVILION)
                return;

            if (!who || who->GetTypeId() != TYPEID_PLAYER || !me->IsHostileTo(who) || !me->isInBackInMap(who, 5.0f))
                return;

            if (who->HasAura(SPELL_TRESPASSER_H) || who->HasAura(SPELL_TRESPASSER_A))
                return;

            if (who->ToPlayer()->GetTeamId() == TEAM_ALLIANCE)
                who->CastSpell(who, SPELL_TRESPASSER_H, true);
            else
                who->CastSpell(who, SPELL_TRESPASSER_A, true);

        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_guardian_pavilionAI(creature);
    }
};

/*######
* npc_tournament_training_dummy
######*/
enum TournamentDummy
{
    NPC_CHARGE_TARGET         = 33272,
    NPC_MELEE_TARGET          = 33229,
    NPC_RANGED_TARGET         = 33243,

    SPELL_CHARGE_CREDIT       = 62658,
    SPELL_MELEE_CREDIT        = 62672,
    SPELL_RANGED_CREDIT       = 62673,

    SPELL_PLAYER_THRUST       = 62544,
    SPELL_PLAYER_BREAK_SHIELD = 62626,
    SPELL_PLAYER_CHARGE       = 62874,

    SPELL_RANGED_DEFEND       = 62719,
    SPELL_CHARGE_DEFEND       = 64100,
    SPELL_VULNERABLE          = 62665,

    SPELL_COUNTERATTACK       = 62709,

    EVENT_DUMMY_RECAST_DEFEND = 1,
    EVENT_DUMMY_RESET         = 2,
};

class npc_tournament_training_dummy : public CreatureScript
{
    public:
        npc_tournament_training_dummy(): CreatureScript("npc_tournament_training_dummy"){ }

        struct npc_tournament_training_dummyAI : ScriptedAI
        {
            npc_tournament_training_dummyAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
                SetCombatMovement(false);
            }

            void Initialize()
            {
                isVulnerable = false;
            }

            EventMap events;
            bool isVulnerable;

            void Reset() override
            {
                me->SetControlled(true, UNIT_STATE_STUNNED);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
                Initialize();

                // Cast Defend spells to max stack size
                switch (me->GetEntry())
                {
                    case NPC_CHARGE_TARGET:
                        DoCast(SPELL_CHARGE_DEFEND);
                        break;
                    case NPC_RANGED_TARGET:
                        me->CastCustomSpell(SPELL_RANGED_DEFEND, SPELLVALUE_AURA_STACK, 3, me);
                        break;
                }

                events.Reset();
                events.ScheduleEvent(EVENT_DUMMY_RECAST_DEFEND, 5000);
            }

            void EnterEvadeMode() override
            {
                if (!_EnterEvadeMode())
                    return;

                Reset();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                damage = 0;
                events.RescheduleEvent(EVENT_DUMMY_RESET, 10000);
            }

            void SpellHit(Unit* caster, SpellInfo const* spell) override
            {
                switch (me->GetEntry())
                {
                    case NPC_CHARGE_TARGET:
                        if (spell->Id == SPELL_PLAYER_CHARGE)
                            if (isVulnerable)
                                DoCast(caster, SPELL_CHARGE_CREDIT, true);
                        break;
                    case NPC_MELEE_TARGET:
                        if (spell->Id == SPELL_PLAYER_THRUST)
                        {
                            DoCast(caster, SPELL_MELEE_CREDIT, true);

                            if (Unit* target = caster->GetVehicleBase())
                                DoCast(target, SPELL_COUNTERATTACK, true);
                        }
                        break;
                    case NPC_RANGED_TARGET:
                        if (spell->Id == SPELL_PLAYER_BREAK_SHIELD)
                            if (isVulnerable)
                                DoCast(caster, SPELL_RANGED_CREDIT, true);
                        break;
                }

                if (spell->Id == SPELL_PLAYER_BREAK_SHIELD)
                    if (!me->HasAura(SPELL_CHARGE_DEFEND) && !me->HasAura(SPELL_RANGED_DEFEND))
                        isVulnerable = true;
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_DUMMY_RECAST_DEFEND:
                        switch (me->GetEntry())
                        {
                            case NPC_CHARGE_TARGET:
                            {
                                if (!me->HasAura(SPELL_CHARGE_DEFEND))
                                    DoCast(SPELL_CHARGE_DEFEND);
                                break;
                            }
                            case NPC_RANGED_TARGET:
                            {
                                Aura* defend = me->GetAura(SPELL_RANGED_DEFEND);
                                if (!defend || defend->GetStackAmount() < 3 || defend->GetDuration() <= 8000)
                                    DoCast(SPELL_RANGED_DEFEND);
                                break;
                            }
                        }
                        isVulnerable = false;
                        events.ScheduleEvent(EVENT_DUMMY_RECAST_DEFEND, 5000);
                        break;
                    case EVENT_DUMMY_RESET:
                        if (UpdateVictim())
                        {
                            EnterEvadeMode();
                            events.ScheduleEvent(EVENT_DUMMY_RESET, 10000);
                        }
                        break;
                }

                if (!UpdateVictim())
                    return;

                if (!me->HasUnitState(UNIT_STATE_STUNNED))
                    me->SetControlled(true, UNIT_STATE_STUNNED);
            }

            void MoveInLineOfSight(Unit* /*who*/) override { }

        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_tournament_training_dummyAI(creature);
        }

};

// Battle for Crusaders' Pinnacle
enum BlessedBanner
{
    SPELL_BLESSING_OF_THE_CRUSADE       = 58026,
    SPELL_THREAT_PULSE                  = 58113,
    SPELL_CRUSADERS_SPIRE_VICTORY       = 58084,
    SPELL_TORCH                         = 58121,

    NPC_BLESSED_BANNER                  = 30891,
    NPC_CRUSADER_LORD_DALFORS           = 31003,
    NPC_ARGENT_BATTLE_PRIEST            = 30919,
    NPC_ARGENT_MASON                    = 30900,
    NPC_REANIMATED_CAPTAIN              = 30986,
    NPC_SCOURGE_DRUDGE                  = 30984,
    NPC_HIDEOUS_PLAGEBRINGER            = 30987,
    NPC_HALOF_THE_DEATHBRINGER          = 30989,
    NPC_LK                              = 31013,

    BANNER_SAY                          = 0, // "The Blessed Banner of the Crusade has been planted.\n Defend the banner from all attackers!"
    DALFORS_SAY_PRE_1                   = 0, // "BY THE LIGHT! Those damned monsters! Look at what they've done to our people!"
    DALFORS_SAY_PRE_2                   = 1, // "Burn it down, boys. Burn it all down."
    DALFORS_SAY_START                   = 2, // "Let 'em come. They'll pay for what they've done!"
    DALFORS_YELL_FINISHED               = 3, // "We've done it, lads! We've taken the pinnacle from the Scourge! Report to Father Gustav at once and tell him the good news! We're gonna get to buildin' and settin' up! Go!"
    LK_TALK_1                           = 0, // "Leave no survivors!"
    LK_TALK_2                           = 1, // "Cower before my terrible creations!"
    LK_TALK_3                           = 2, // "Feast my children! Feast upon the flesh of the living!"
    LK_TALK_4                           = 3, // "Lay down your arms and surrender your souls!"

    EVENT_SPAWN                         = 1,
    EVENT_INTRO_1                       = 2,
    EVENT_INTRO_2                       = 3,
    EVENT_INTRO_3                       = 4,
    EVENT_MASON_ACTION                  = 5,
    EVENT_START_FIGHT                   = 6,
    EVENT_WAVE_SPAWN                    = 7,
    EVENT_HALOF                         = 8,
    EVENT_ENDED                         = 9,
};

Position const DalforsPos[3] =
{
    {6458.703f, 403.858f, 490.498f, 3.1205f}, // Dalfors spawn point
    {6422.950f, 423.335f, 510.451f, 0.0f}, // Dalfors intro pos
    {6426.343f, 420.515f, 508.650f, 0.0f}, // Dalfors fight pos
};

Position const Priest1Pos[2] =
{
    {6462.025f, 403.681f, 489.721f, 3.1007f}, // priest1 spawn point
    {6421.480f, 423.576f, 510.781f, 5.7421f}, // priest1 intro pos
};

Position const Priest2Pos[2] =
{
    {6463.969f, 407.198f, 489.240f, 2.2689f}, // priest2 spawn point
    {6419.778f, 421.404f, 510.972f, 5.7421f}, // priest2 intro pos
};

Position const Priest3Pos[2] =
{
    {6464.371f, 400.944f, 489.186f, 6.1610f}, // priest3 spawn point
    {6423.516f, 425.782f, 510.774f, 5.7421f}, // priest3 intro pos
};

Position const Mason1Pos[3] =
{
    {6462.929f, 409.826f, 489.392f, 3.0968f}, // mason1 spawn point
    {6428.163f, 421.960f, 508.297f, 0.0f}, // mason1 intro pos
    {6414.335f, 454.904f, 511.395f, 2.8972f}, // mason1 action pos
};

Position const Mason2Pos[3] =
{
    {6462.650f, 405.670f, 489.576f, 2.9414f}, // mason2 spawn point
    {6426.250f, 419.194f, 508.219f, 0.0f}, // mason2 intro pos
    {6415.014f, 446.849f, 511.395f, 3.1241f}, // mason2 action pos
};

Position const Mason3Pos[3] =
{
    {6462.646f, 401.218f, 489.601f, 2.7864f}, // mason3 spawn point
    {6423.855f, 416.598f, 508.305f, 0.0f}, // mason3 intro pos
    {6417.070f, 438.824f, 511.395f, 3.6651f}, // mason3 action pos
};

class npc_blessed_banner : public CreatureScript
{
public:
    npc_blessed_banner() : CreatureScript("npc_blessed_banner") { }

    struct npc_blessed_bannerAI : public ScriptedAI
    {
        npc_blessed_bannerAI(Creature* creature) : ScriptedAI(creature), Summons(me)
        {
            HalofSpawned = false;
            PhaseCount = 0;

            SetCombatMovement(false);
        }

        EventMap events;

        bool HalofSpawned;

        uint32 PhaseCount;

        SummonList Summons;

        ObjectGuid guidDalfors;
        ObjectGuid guidPriest[3];
        ObjectGuid guidMason[3];
        ObjectGuid guidHalof;

        void Reset() override
        {
            me->SetRegeneratingHealth(false);
            DoCast(SPELL_THREAT_PULSE);
            Talk(BANNER_SAY);
            events.ScheduleEvent(EVENT_SPAWN, 3000);
        }

        void EnterCombat(Unit* /*who*/) override { }

        void MoveInLineOfSight(Unit* /*who*/) override { }


        void JustSummoned(Creature* Summoned) override
        {
            Summons.Summon(Summoned);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Summons.DespawnAll();
            me->DespawnOrUnsummon();
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            switch (events.ExecuteEvent())
            {
                case EVENT_SPAWN:
                    {
                        if (Creature* Dalfors = DoSummon(NPC_CRUSADER_LORD_DALFORS, DalforsPos[0]))
                        {
                            guidDalfors = Dalfors->GetGUID();
                            Dalfors->GetMotionMaster()->MovePoint(0, DalforsPos[1]);
                        }
                        if (Creature* Priest1 = DoSummon(NPC_ARGENT_BATTLE_PRIEST, Priest1Pos[0]))
                        {
                            guidPriest[0] = Priest1->GetGUID();
                            Priest1->GetMotionMaster()->MovePoint(0, Priest1Pos[1]);
                        }
                        if (Creature* Priest2 = DoSummon(NPC_ARGENT_BATTLE_PRIEST, Priest2Pos[0]))
                        {
                            guidPriest[1] = Priest2->GetGUID();
                            Priest2->GetMotionMaster()->MovePoint(0, Priest2Pos[1]);
                        }
                        if (Creature* Priest3 = DoSummon(NPC_ARGENT_BATTLE_PRIEST, Priest3Pos[0]))
                        {
                            guidPriest[2] = Priest3->GetGUID();
                            Priest3->GetMotionMaster()->MovePoint(0, Priest3Pos[1]);
                        }
                        if (Creature* Mason1 = DoSummon(NPC_ARGENT_MASON, Mason1Pos[0]))
                        {
                            guidMason[0] = Mason1->GetGUID();
                            Mason1->GetMotionMaster()->MovePoint(0, Mason1Pos[1]);
                        }
                        if (Creature* Mason2 = DoSummon(NPC_ARGENT_MASON, Mason2Pos[0]))
                        {
                            guidMason[1] = Mason2->GetGUID();
                            Mason2->GetMotionMaster()->MovePoint(0, Mason2Pos[1]);
                        }
                        if (Creature* Mason3 = DoSummon(NPC_ARGENT_MASON, Mason3Pos[0]))
                        {
                            guidMason[2] = Mason3->GetGUID();
                            Mason3->GetMotionMaster()->MovePoint(0, Mason3Pos[1]);
                        }
                        events.ScheduleEvent(EVENT_INTRO_1, 15000);
                    }
                    break;
                case EVENT_INTRO_1:
                    {
                        if (Creature* Dalfors = ObjectAccessor::GetCreature(*me, guidDalfors))
                            Dalfors->AI()->Talk(DALFORS_SAY_PRE_1);
                        events.ScheduleEvent(EVENT_INTRO_2, 5000);
                    }
                    break;
                case EVENT_INTRO_2:
                    {
                        if (Creature* Dalfors = ObjectAccessor::GetCreature(*me, guidDalfors))
                        {
                            Dalfors->SetFacingTo(6.215f);
                            Dalfors->AI()->Talk(DALFORS_SAY_PRE_2);
                        }
                    events.ScheduleEvent(EVENT_INTRO_3, 5000);
                    }
                    break;
                case EVENT_INTRO_3:
                    {
                        if (Creature* Dalfors = ObjectAccessor::GetCreature(*me, guidDalfors))
                        {
                            Dalfors->GetMotionMaster()->MovePoint(0, DalforsPos[2]);
                            Dalfors->SetHomePosition(DalforsPos[2]);
                        }
                        if (Creature* Priest1 = ObjectAccessor::GetCreature(*me, guidPriest[0]))
                        {
                            Priest1->SetFacingTo(5.7421f);
                            Priest1->SetHomePosition(Priest1Pos[1]);
                        }
                        if (Creature* Priest2 = ObjectAccessor::GetCreature(*me, guidPriest[1]))
                        {
                            Priest2->SetFacingTo(5.7421f);
                            Priest2->SetHomePosition(Priest2Pos[1]);
                        }
                        if (Creature* Priest3 = ObjectAccessor::GetCreature(*me, guidPriest[2]))
                        {
                            Priest3->SetFacingTo(5.7421f);
                            Priest3->SetHomePosition(Priest3Pos[1]);
                        }
                        if (Creature* Mason1 = ObjectAccessor::GetCreature(*me, guidMason[0]))
                        {
                            Mason1->GetMotionMaster()->MovePoint(0, Mason1Pos[2]);
                            Mason1->SetHomePosition(Mason1Pos[2]);
                        }
                        if (Creature* Mason2 = ObjectAccessor::GetCreature(*me, guidMason[1]))
                        {
                            Mason2->GetMotionMaster()->MovePoint(0, Mason2Pos[2]);
                            Mason2->SetHomePosition(Mason2Pos[2]);
                        }
                        if (Creature* Mason3 = ObjectAccessor::GetCreature(*me, guidMason[2]))
                        {
                            Mason3->GetMotionMaster()->MovePoint(0, Mason3Pos[2]);
                            Mason3->SetHomePosition(Mason3Pos[2]);
                        }
                        events.ScheduleEvent(EVENT_START_FIGHT, 5000);
                        events.ScheduleEvent(EVENT_MASON_ACTION, 15000);
                    }
                    break;
                case EVENT_MASON_ACTION:
                    {
                        if (Creature* Mason1 = ObjectAccessor::GetCreature(*me, guidMason[0]))
                        {
                            Mason1->SetFacingTo(2.8972f);
                            Mason1->AI()->SetData(1, 1); // triggers SAI actions on npc
                        }
                        if (Creature* Mason2 = ObjectAccessor::GetCreature(*me, guidMason[1]))
                        {
                            Mason2->SetFacingTo(3.1241f);
                            Mason2->AI()->SetData(1, 1); // triggers SAI actions on npc
                        }
                        if (Creature* Mason3 = ObjectAccessor::GetCreature(*me, guidMason[2]))
                        {
                            Mason3->SetFacingTo(3.6651f);
                            Mason3->AI()->SetData(1, 1); // triggers SAI actions on npc
                        }
                    }
                    break;
                case EVENT_START_FIGHT:
                    {
                        if (Creature* LK = GetClosestCreatureWithEntry(me, NPC_LK, 100))
                            LK->AI()->Talk(LK_TALK_1);
                        if (Creature* Dalfors = ObjectAccessor::GetCreature(*me, guidDalfors))
                            Dalfors->AI()->Talk(DALFORS_SAY_START);
                        events.ScheduleEvent(EVENT_WAVE_SPAWN, 1000);
                    }
                    break;
                case EVENT_WAVE_SPAWN:
                    {
                        if (PhaseCount == 3)
                        {
                            if (Creature* LK = GetClosestCreatureWithEntry(me, NPC_LK, 100))
                                LK->AI()->Talk(LK_TALK_2);
                        }
                        else if (PhaseCount == 6)
                        {
                            if (Creature* LK = GetClosestCreatureWithEntry(me, NPC_LK, 100))
                                LK->AI()->Talk(LK_TALK_3);
                        }
                        if (Creature* tempsum = DoSummon(NPC_SCOURGE_DRUDGE, Mason3Pos[0]))
                            {
                                tempsum->SetHomePosition(DalforsPos[2]);
                                tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                            }
                        if (urand(0, 1) == 0)
                        {
                            if (Creature* tempsum = DoSummon(NPC_HIDEOUS_PLAGEBRINGER, Mason1Pos[0]))
                            {
                                tempsum->SetHomePosition(DalforsPos[2]);
                                tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                            }
                            if (Creature* tempsum = DoSummon(NPC_HIDEOUS_PLAGEBRINGER, Mason2Pos[0]))
                            {
                                tempsum->SetHomePosition(DalforsPos[2]);
                                tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                            }
                        }
                        else
                        {
                            if (Creature* tempsum = DoSummon(NPC_REANIMATED_CAPTAIN, Mason1Pos[0]))
                            {
                                tempsum->SetHomePosition(DalforsPos[2]);
                                tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                            }
                            if (Creature* tempsum = DoSummon(NPC_REANIMATED_CAPTAIN, Mason2Pos[0]))
                            {
                                tempsum->SetHomePosition(DalforsPos[2]);
                                tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                            }
                        }

                        PhaseCount++;

                        if (PhaseCount < 8)
                            events.ScheduleEvent(EVENT_WAVE_SPAWN, urand(10000, 20000));
                        else
                            events.ScheduleEvent(EVENT_HALOF, urand(10000, 20000));
                    }
                    break;
                case EVENT_HALOF:
                    {
                        if (Creature* LK = GetClosestCreatureWithEntry(me, NPC_LK, 100))
                            LK->AI()->Talk(LK_TALK_4);
                        if (Creature* tempsum = DoSummon(NPC_SCOURGE_DRUDGE, Mason1Pos[0]))
                        {
                            tempsum->SetHomePosition(DalforsPos[2]);
                            tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                        }
                        if (Creature* tempsum = DoSummon(NPC_SCOURGE_DRUDGE, Mason2Pos[0]))
                        {
                            tempsum->SetHomePosition(DalforsPos[2]);
                            tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                        }
                        if (Creature* tempsum = DoSummon(NPC_HALOF_THE_DEATHBRINGER, DalforsPos[0]))
                        {
                            HalofSpawned = true;
                            guidHalof = tempsum->GetGUID();
                            tempsum->SetHomePosition(DalforsPos[2]);
                            tempsum->AI()->AttackStart(GetClosestCreatureWithEntry(me, NPC_BLESSED_BANNER, 100));
                        }
                    }
                    break;
                case EVENT_ENDED:
                    {
                        Summons.DespawnAll();
                        me->DespawnOrUnsummon();
                    }
                    break;
            }

            if (PhaseCount == 8)
                if (Creature* Halof = ObjectAccessor::GetCreature(*me, guidHalof))
                    if (Halof->isDead())
                    {
                        DoCast(me, SPELL_CRUSADERS_SPIRE_VICTORY, true);
                        Summons.DespawnEntry(NPC_HIDEOUS_PLAGEBRINGER);
                        Summons.DespawnEntry(NPC_REANIMATED_CAPTAIN);
                        Summons.DespawnEntry(NPC_SCOURGE_DRUDGE);
                        Summons.DespawnEntry(NPC_HALOF_THE_DEATHBRINGER);
                        if (Creature* Dalfors = ObjectAccessor::GetCreature(*me, guidDalfors))
                            Dalfors->AI()->Talk(DALFORS_YELL_FINISHED);
                        events.ScheduleEvent(EVENT_ENDED, 10000);
                    }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_blessed_bannerAI(creature);
    }
};

/*######
## Borrowed Technology - Id: 13291, The Solution Solution (daily) - Id: 13292, Volatility - Id: 13239, Volatiliy - Id: 13261 (daily)
######*/

enum BorrowedTechnologyAndVolatility
{
    // Spells
    SPELL_GRAB             = 59318,
    SPELL_PING_BUNNY       = 59375,
    SPELL_IMMOLATION       = 54690,
    SPELL_EXPLOSION        = 59335,
    SPELL_RIDE             = 56687,

    // Points
    POINT_GRAB_DECOY       = 1,
    POINT_FLY_AWAY         = 2,

    // Events
    EVENT_FLY_AWAY         = 1,

    QUEST_CREDIT_ENTRY     = 31364,
    NPC_DECOY              = 31578,
};

class npc_frostbrood_skytalon : public CreatureScript
{
    public:
        npc_frostbrood_skytalon() : CreatureScript("npc_frostbrood_skytalon") { }

        struct npc_frostbrood_skytalonAI : public VehicleAI
        {
            npc_frostbrood_skytalonAI(Creature* creature) : VehicleAI(creature) { }

            EventMap events;
            ObjectGuid playerGUID;

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MovePoint(POINT_GRAB_DECOY, summoner->GetPositionX(), summoner->GetPositionY(), summoner->GetPositionZ());

                Player* player = NULL;
                {
                    Trinity::NearestPlayerInObjectRangeCheck checker(summoner, 20.f);
                    Trinity::PlayerLastSearcher<Trinity::NearestPlayerInObjectRangeCheck> searcher(summoner, player, checker);
                    Trinity::VisitAllNearbyObjects(summoner, 20.f, searcher);
                }

                if (player)
                    playerGUID = player->GetGUID();
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type != POINT_MOTION_TYPE)
                    return;

                if (id == POINT_GRAB_DECOY)
                    if (TempSummon* summon = me->ToTempSummon())
                        if (Unit* summoner = summon->GetSummoner())
                            DoCast(summoner, SPELL_GRAB);

                if (id == POINT_FLY_AWAY)
                    DoCast(me, SPELL_EXPLOSION, true);
            }

            void UpdateAI(uint32 diff) override
            {
                VehicleAI::UpdateAI(diff);
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    if (eventId == EVENT_FLY_AWAY)
                    {
                        Position randomPosOnRadius;
                        randomPosOnRadius.m_positionZ = (me->GetPositionZ() + 40.0f);
                        me->GetNearPoint2D(randomPosOnRadius.m_positionX, randomPosOnRadius.m_positionY, 40.0f, me->GetAngle(me));
                        me->GetMotionMaster()->MovePoint(POINT_FLY_AWAY, randomPosOnRadius);
                    }
                }
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_EXPLOSION:
                        if (Player * const player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            player->KilledMonsterCredit(QUEST_CREDIT_ENTRY);
                        DoCast(me, SPELL_IMMOLATION);

                        if (Creature* const decoy = GetClosestCreatureWithEntry(me, NPC_DECOY, 10.f))
                            decoy->DespawnOrUnsummon();

                        me->Kill(me);
                        break;
                    case SPELL_RIDE:
                        DoCastAOE(SPELL_PING_BUNNY);
                        events.ScheduleEvent(EVENT_FLY_AWAY, 100);
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_frostbrood_skytalonAI(creature);
        }
};

class npc_argent_cannon_qtllod : public CreatureScript
{
public:
    npc_argent_cannon_qtllod() : CreatureScript("npc_argent_cannon_qtllod") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_argent_cannon_qtllodAI(creature);
    }

    enum
    {
        EVENT_CHECK_MANA = 1,

        TALK_READY       = 0
    };

    struct npc_argent_cannon_qtllodAI : public VehicleAI
    {
        npc_argent_cannon_qtllodAI(Creature* creature) : VehicleAI(creature) {}

        bool talk;
        EventMap events;

        void InitializeAI() override
        {
            talk = false;
            me->SetRegeneratingMana(false);
        }

        void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
        {
            if (apply)
            {
                talk = false;
                events.ScheduleEvent(EVENT_CHECK_MANA, 1 * IN_MILLISECONDS);
                me->SetControlled(true, UNIT_STATE_ROOT);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_FULL_SPEED_PITCHING);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
            }
            else
            {
                events.Reset();
                me->SetControlled(false, UNIT_STATE_ROOT);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_CHECK_MANA)
            {
                if (me->GetPower(POWER_MANA) >= 1000)
                {
                    if (!talk)
                    {
                        talk = true;
                        if (auto vehicle = me->GetVehicleKit())
                            if (auto passenger = vehicle->GetPassenger(0)->ToPlayer())
                                Talk(TALK_READY, passenger->GetGUID(), true);
                    }
                }
                else
                {
                    if (talk)
                         talk = false;

                    me->ModifyPower(POWER_MANA, 100);
                }

                events.ScheduleEvent(EVENT_CHECK_MANA, 1 * IN_MILLISECONDS);
            }
        }
    };
};

class npc_skybreaker_squad_leader_qabg : public CreatureScript
{
public:
    npc_skybreaker_squad_leader_qabg() : CreatureScript("npc_skybreaker_squad_leader_qabg") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_skybreaker_squad_leader_qabgAI(creature);
    }

    enum
    {
        ACTION_START = 1
    };

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
    {
        if (quest->GetQuestId() == 13284)
            creature->m_Events.AddEvent(new DelayEventDoAction(creature, ACTION_START), creature->m_Events.CalculateTime(250));

        return true;
    }

    struct npc_skybreaker_squad_leader_qabgAI : public npc_escortAI
    {
        npc_skybreaker_squad_leader_qabgAI(Creature* creature) : npc_escortAI(creature) {}

        std::list<Creature*> infantryList;

        void InitializeAI() override
        {
            SetDespawnAtEnd(true);
        }

        void EnterCombat(Unit* who) override
        {
            if (!infantryList.empty())
            {
                for (auto infantry : infantryList)
                    if (infantry->IsAlive())
                         infantry->Attack(who, true);
            }
        }

        void WaypointReached(uint32 waypointId) override
        {
            float x, y, z, o;
            me->GetPosition(x, y, z, o);
            me->SetHomePosition(x, y, z, o);

            if (!infantryList.empty())
            {
                for (auto infantry : infantryList)
                    if (infantry->IsAlive())
                        infantry->SetHomePosition(x, y, z, o);
            }

            if (waypointId == 42)
            {
                uint8 infantryAlive = 0;
                for (auto infantry : infantryList)
                {
                    if (infantry->IsAlive())
                    {
                        infantryAlive++;
                        infantry->DespawnOrUnsummon(1 * IN_MILLISECONDS);
                    }
                }

                infantryList.clear();
                std::list<Player*> playersList;
                me->GetPlayerListInGrid(playersList, 15.0f);
                if (!playersList.empty())
                {
                    for (auto player : playersList)
                    {
                        player->KilledMonsterCredit(31794); //me

                        if (infantryAlive > 0)
                        {
                            for (uint8 i = 0; i < infantryAlive; i++)
                                  player->KilledMonsterCredit(31794); // followers
                        }
                    }
                }
            }
        }

        void DoAction(int32 actionId) override
        {
            if (actionId == ACTION_START)
            {
                Start(true, true, ObjectGuid::Empty, NULL);
                me->GetCreatureListWithEntryInGrid(infantryList, 31701, 15.0f);
                if (!infantryList.empty())
                {
                    if (infantryList.size() >= 4)
                        Trinity::Containers::RandomResizeList(infantryList, 3);

                    for (auto infantry : infantryList)
                    {
                        if (infantry->IsAIEnabled())
                             infantry->AI()->DoAction(1);
                    }
                }
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            npc_escortAI::UpdateAI(uiDiff);

            if (!UpdateVictim())
                return;
        }
    };
};

class npc_infantry_qabg : public CreatureScript
{
public:
    npc_infantry_qabg() : CreatureScript("npc_infantry_qabg") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_infantry_qabgAI(creature);
    }

    struct npc_infantry_qabgAI : public ScriptedAI
    {
        npc_infantry_qabgAI(Creature* creature) : ScriptedAI(creature) {}

        float angle;
        bool isFollower;

        void InitializeAI() override
        {
            angle      = 0.0f;
            isFollower = false;
        }

        void JustRespawned() override
        {
            isFollower = false;
        }

        void Reset() override
        {
            auto const lead = me->FindNearestCreature(31737, 10.0f);
            if (lead && isFollower)
                me->GetMotionMaster()->MoveFollow(lead, 0.7f, angle);
        }

        void DoAction(int32 actionId) override
        {
            if (actionId == 1)
            {
                isFollower = true;

                auto const lead = me->FindNearestCreature(31737, 10.0f);
                if (!lead)
                    return;

                angle = frand(float(-M_PI / 2), float(M_PI / 2));
                me->SetReactState(REACT_AGGRESSIVE);
                me->GetMotionMaster()->MoveFollow(lead, 0.7f, angle);
            }
        }
    };
};

class npc_prince_arthas : public CreatureScript
{
public:
    npc_prince_arthas() : CreatureScript("npc_prince_arthas") { }

    struct npc_prince_arthasAI : public VehicleAI
    {
        npc_prince_arthasAI(Creature* creature) : VehicleAI(creature) { }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            // damage NOT from quest objective NPC (Illidan)
            if (damage && attacker && attacker != me && attacker->ToCreature()
                && attacker->ToCreature()->GetEntry() != 32588)
                me->DespawnOrUnsummon();
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (me->GetAreaId() != 4519)
                me->DespawnOrUnsummon();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_prince_arthasAI(creature);
    }
};

class npc_icecrown_vile : public CreatureScript
{
    public:
        npc_icecrown_vile() : CreatureScript("npc_icecrown_vile") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_PERMANENT_FEIGN_DEATH = 29266,

                SAY_AGGRO                   = 0,
                SAY_REVIVE                  = 1,

                ACTION_RESET                = 2,
            };

            bool died;

            void Reset()
            {
                died = false;
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == 29071)
                {
                    if (Player* player = caster->ToPlayer())
                        player->KilledMonsterCredit(29845);

                    me->setFaction(2050);
                    me->RemoveAllAurasOnEvade();
                    DoCast(35426);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_REVIVE, caster->GetGUID(), true), me->m_Events.CalculateTime(1000));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RESET)
                {
                    Reset();
                    me->RestoreFaction();
                    me->NearTeleportTo(me->GetHomePosition());
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(SAY_AGGRO);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;

                    if (!died)
                    {
                        died = true;
                        me->CombatStop();
                        DoCast(SPELL_PERMANENT_FEIGN_DEATH);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_icecrown_lady_nightswood : public CreatureScript
{
    public:
        npc_icecrown_lady_nightswood() : CreatureScript("npc_icecrown_lady_nightswood") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_PERMANENT_FEIGN_DEATH = 29266,

                SAY_AGGRO                   = 0,
                SAY_REVIVE                  = 1,

                ACTION_RESET                = 2,
            };

            bool died;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset()
            {
                died = false;
            }

            void JustReachedHome()
            {
                if (Creature* dummy = me->FindNearestCreature(29771, 20.f))
                    DoCast(dummy, 55070);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == 29071)
                {
                    if (Player* player = caster->ToPlayer())
                        player->KilledMonsterCredit(29846);

                    me->setFaction(2050);
                    me->RemoveAllAurasOnEvade();
                    DoCast(35426);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_REVIVE, caster->GetGUID(), true), me->m_Events.CalculateTime(1000));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RESET)
                {
                    Reset();
                    me->RestoreFaction();
                    me->NearTeleportTo(me->GetHomePosition());
                    JustReachedHome();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(SAY_AGGRO);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;

                    if (!died)
                    {
                        died = true;
                        me->CombatStop();
                        DoCast(SPELL_PERMANENT_FEIGN_DEATH);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_icecrown_the_leaper : public CreatureScript
{
    public:
        npc_icecrown_the_leaper() : CreatureScript("npc_icecrown_the_leaper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_PERMANENT_FEIGN_DEATH = 29266,

                SAY_AGGRO                   = 0,
                SAY_REVIVE                  = 1,

                ACTION_RESET                = 2,
            };

            bool died;

            void Reset()
            {
                died = false;
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == 29071)
                {
                    if (Player* player = caster->ToPlayer())
                        player->KilledMonsterCredit(29847);

                    me->setFaction(2050);
                    me->RemoveAllAurasOnEvade();
                    DoCast(35426);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_REVIVE, caster->GetGUID(), true), me->m_Events.CalculateTime(1000));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RESET)
                {
                    Reset();
                    me->RestoreFaction();
                    me->NearTeleportTo(me->GetHomePosition());
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(SAY_AGGRO);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;

                    if (!died)
                    {
                        died = true;
                        me->CombatStop();
                        DoCast(SPELL_PERMANENT_FEIGN_DEATH);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_the_bone_witch : public CreatureScript
{
public:
    npc_the_bone_witch() : CreatureScript("npc_the_bone_witch") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            ENTRY_SUBJUGATED_ISKALDER   = 30886,
            SPELL_KILL_CREDIT           = 25729
        };

        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetEntry() == ENTRY_SUBJUGATED_ISKALDER && who->IsWithinDist(me, 10.0f))
            {
                who->ToCreature()->DespawnOrUnsummon(0);

                if (Unit* owner = who->GetCharmerOrOwner())
                    who->CastSpell(owner, SPELL_KILL_CREDIT, true);
            }
        }
    };
};

class npc_the_ocular : public CreatureScript
{
public:
    npc_the_ocular() : CreatureScript("npc_the_ocular") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), deathlyStareTimer(1500) { }

        enum
        {
            SPELL_DEATHLY_STARE         = 55269,
            SPELL_KILL_CREDIT           = 55289
        };

        uint32 deathlyStareTimer;

        void InitializeAI() override
        {
            JustRespawned();
        }

        void JustRespawned() override
        {
            me->SetDisableGravity(true);
            me->GetMotionMaster()->Clear();
            me->NearTeleportTo(me->GetHomePosition());
            SetCombatMovement(false);
        }

        void JustDied(Unit* /*who*/) override
        {
            if (Player* player = me->GetLootRecipient())
                player->CastSpell(player, SPELL_KILL_CREDIT, true);

            me->GetMotionMaster()->MoveSpot();
        }

        void SpellHit(Unit* who, SpellInfo const* /*spellinfo*/) override
        {
            if (!me->GetVictim())
                AttackStartNoMove(who);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (deathlyStareTimer <= diff)
            {
                DoCastVictim(SPELL_DEATHLY_STARE);
                deathlyStareTimer = 4000;
            }
            else
                deathlyStareTimer -= diff;
        }
    };
};

void AddSC_icecrown()
{
    new npc_argent_valiant;
    new npc_guardian_pavilion;
    new npc_tournament_training_dummy;
    new npc_blessed_banner();
    new npc_frostbrood_skytalon();
    new npc_argent_cannon_qtllod();
    new npc_skybreaker_squad_leader_qabg();
    new npc_infantry_qabg();
    new npc_prince_arthas();
    new npc_icecrown_vile();
    new npc_icecrown_lady_nightswood();
    new npc_icecrown_the_leaper();
    new npc_the_bone_witch();
    new npc_the_ocular();
    new npc_at_faction_valiant_generic();
    new npc_argent_champion();
}

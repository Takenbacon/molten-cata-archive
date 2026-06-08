/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2010 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "trial_of_the_crusader.h"

enum Yells
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    EMOTE_SUBMERGE                  = 2,
    EMOTE_BURROWER                  = 3,
    SAY_EMERGE                      = 4,
    SAY_LEECHING_SWARM              = 5,
    EMOTE_LEECHING_SWARM            = 6,
    SAY_KILL_PLAYER                 = 7,
    SAY_DEATH                       = 8,

    EMOTE_SPIKE                     = 0,
};

enum Summons
{
    NPC_FROST_SPHERE                = 34606,
    NPC_BURROW                      = 34862,
    NPC_BURROWER                    = 34607,
    NPC_SCARAB                      = 35763,
    NPC_SPIKE                       = 34660,
};

enum Events
{
    // Anub'arak
    EVENT_FREEZE_SLASH              = 1,
    EVENT_PENETRATING_COLD          = 2,
    EVENT_SUMMON_NERUBIAN           = 3,
    EVENT_NERUBIAN_SHADOW_STRIKE    = 4,
    EVENT_SUBMERGE                  = 5,
    EVENT_EMERGE                    = 6,
    EVENT_PURSUING_SPIKE            = 7,
    EVENT_BERSERK                   = 8,
    EVENT_RELOAD_BURROWS            = 9,
};

enum Phases
{
    // Anub'arak
    PHASE_MELEE                     = 1,
    PHASE_SUBMERGED                 = 2,
};

enum SummonActions
{
    ACTION_SHADOW_STRIKE            = -1,
    ACTION_NERUB_SUBMERGE           = -2,
    ACTION_FROST_SPHERE_HIT         = -3,
    ACTION_FROST_SPHERE_FALL        = -4,
};

enum Misc
{
    TYPE_SPHERE_ID                  = 1,
    TYPE_RESPAWN_SPHERE_ID          = 2,
};

enum BossSpells
{
    SPELL_FREEZE_SLASH              = 66012,
    SPELL_PENETRATING_COLD          = 66013,
    SPELL_LEECHING_SWARM            = 66118,
    SPELL_LEECHING_SWARM_HEAL       = 66125,
    SPELL_LEECHING_SWARM_DMG        = 66240,
    SPELL_MARK                      = 67574,
    SPELL_SPIKE_CALL                = 66169,
    SPELL_SUBMERGE_ANUBARAK         = 65981,
    SPELL_CLEAR_ALL_DEBUFFS         = 34098,
    SPELL_EMERGE_ANUBARAK           = 65982,
    SPELL_SUMMON_SCARAB             = 66339,
    SPELL_SUMMON_BURROWER           = 66332,

    // Burrow
    SPELL_CHURNING_GROUND           = 66969,

    // Scarab
    SPELL_DETERMINATION             = 66092,
    SPELL_ACID_MANDIBLE             = 65774, //Passive - Triggered

    // Burrower
    SPELL_SPIDER_FRENZY             = 66128,
    SPELL_EXPOSE_WEAKNESS           = 67720, //Passive - Triggered
    SPELL_SHADOW_STRIKE             = 66134,
    SPELL_SUBMERGE                  = 67322,
    SPELL_SUBMERGE_EFFECT           = 68394,
    SPELL_AWAKENED                  = 66311,
    SPELL_EMERGE_EFFECT             = 65982,

    SPELL_PERSISTENT_DIRT           = 68048,
    SPELL_BERSERK                   = 26662,

    //Frost Sphere
    SPELL_FROST_SPHERE              = 67539,
    SPELL_PERMAFROST                = 66193,
    SPELL_PERMAFROST_VISUAL         = 65882,
    SPELL_PERMAFROST_MODEL          = 66185,

    //Spike
    SPELL_SUMMON_SPIKE              = 66169,
    SPELL_SPIKE_TRAIL               = 65921,
    SPELL_SPIKE_SPEED1              = 65920,
    SPELL_SPIKE_SPEED2              = 65922,
    SPELL_SPIKE_SPEED3              = 65923,
    SPELL_SPIKE_FAIL                = 66181,
    SPELL_SPIKE_TELE                = 66170,
};

#define SPELL_PERMAFROST_HELPER RAID_MODE<uint32>(66193, 67855, 67856, 67857)

const Position SphereSP[6] =
{
    { 779.8038f, 150.6580f, 158.1426f, 0 },
    { 736.0243f, 113.4201f, 158.0226f, 0 },
    { 712.5712f, 160.9948f, 158.4368f, 0 },
    { 701.4271f, 126.4740f, 158.0205f, 0 },
    { 747.9202f, 155.0920f, 158.0613f, 0 },
    { 769.6285f, 121.1024f, 158.0504f, 0 },
};

const Position BurrowSP[4] =
{
    { 735.4028f, 75.35764f, 142.2023f, 2.094395f },
    { 688.2066f, 102.8472f, 142.2023f, 0.645771f },
    { 692.9202f, 184.8090f, 142.2026f, 5.358161f },
    { 740.5452f, 189.1129f, 142.1972f, 3.752458f },
};

const Position ScarabSP[40] =
{
    { 652.413f, 135.475f, 141.695f, 4.39924f },
    { 656.192f, 147.709f, 141.353f, 1.18696f },
    { 669.266f, 148.631f, 142.119f, 0.75499f },
    { 674.148f, 133.694f, 142.119f, 5.02756f },
    { 688.168f, 113.559f, 142.120f, 5.32209f },
    { 702.449f, 124.613f, 142.132f, 0.66467f },
    { 704.883f, 147.267f, 142.509f, 1.45007f },
    { 707.502f, 168.664f, 142.119f, 1.47363f },
    { 717.153f, 130.796f, 142.155f, 5.29067f },
    { 720.060f, 103.407f, 142.121f, 5.14144f },
    { 735.644f, 94.5530f, 142.120f, 5.83259f },
    { 746.218f, 107.880f, 142.125f, 1.07308f },
    { 744.218f, 126.425f, 142.145f, 1.72103f },
    { 735.063f, 145.913f, 142.383f, 2.04305f },
    { 728.585f, 161.516f, 142.260f, 0.31909f },
    { 746.567f, 166.559f, 142.553f, 0.24448f },
    { 762.300f, 164.208f, 142.121f, 5.09825f },
    { 749.483f, 148.506f, 142.199f, 3.94764f },
    { 729.611f, 116.534f, 142.664f, 6.27242f },
    { 707.799f, 110.201f, 142.121f, 3.35466f },
    { 690.942f, 136.263f, 142.146f, 2.26688f },
    { 688.746f, 156.631f, 142.140f, 4.03403f },
    { 693.696f, 178.774f, 142.119f, 1.73674f },
    { 727.061f, 183.001f, 142.119f, 4.76445f },
    { 719.346f, 151.391f, 142.512f, 6.20958f },
    { 721.198f, 87.6297f, 142.120f, 3.98691f },
    { 747.633f, 84.6908f, 142.120f, 0.49581f },
    { 756.484f, 96.7982f, 142.128f, 5.09667f },
    { 655.207f, 124.246f, 141.825f, 0.52800f },
    { 718.581f, 166.555f, 142.335f, 2.04539f },
    { 711.685f, 178.868f, 142.119f, 6.10983f },
    { 741.630f, 180.156f, 142.119f, 1.09506f },
    { 683.101f, 124.700f, 142.126f, 2.91247f },
    { 731.443f, 132.824f, 142.260f, 2.85435f },
    { 738.805f, 158.410f, 142.196f, 3.97825f },
    { 681.853f, 145.498f, 142.135f, 3.11667f },
    { 713.068f, 139.166f, 142.541f, 0.14786f },
    { 716.356f, 120.540f, 142.664f, 1.91894f },
    { 735.153f, 105.406f, 142.121f, 1.00238f },
    { 756.688f, 174.830f, 142.120f, 1.69119f },
};

class boss_anubarak_trial : public CreatureScript
{
    public:
        boss_anubarak_trial() : CreatureScript("boss_anubarak_trial") { }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ANUBARAK) { }

            bool IsBurrowActive(ObjectGuid guid)
            {
                auto itr = std::find(activeBurrows.begin(), activeBurrows.end(), guid);

                if (itr != activeBurrows.end())
                {
                    activeBurrows.erase(itr);

                    if (activeBurrows.empty())
                        events.ScheduleEvent(EVENT_RELOAD_BURROWS, 2000);

                    return true;
                }

                return false;
            }

        private:
            std::array<ObjectGuid, 4> burrowGUID;
            GuidList activeBurrows;
            bool intro;
            bool reachedPhase3;

            void Reset() override
            {
                _Reset();
                intro = true;
                reachedPhase3 = false;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetReactState(REACT_AGGRESSIVE);

                //Summon Scarab Swarms neutral at random places
                for (int i = 0; i < 40; i++)
                {
                    if (Creature* scarab = me->SummonCreature(NPC_SCARAB, ScarabSP[i]))
                    {
                        scarab->setFaction(31);
                        scarab->GetMotionMaster()->MoveRandom(10.f);
                    }
                }
            }

            void JustReachedHome() override
            {
                instance->SetBossState(BOSS_ANUBARAK, FAIL);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_RESPAWN_SPHERE_ID)
                    if (Creature* sphere = me->SummonCreature(NPC_FROST_SPHERE, SphereSP[data]))
                        if (sphere->IsAIEnabled())
                            sphere->GetAI()->SetData(TYPE_SPHERE_ID, data);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!intro)
                {
                    Talk(SAY_INTRO);
                    intro = false;
                }

                BossAI::MoveInLineOfSight(who);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);

                for (auto itr = summons.begin(); itr != summons.end(); )
                {
                    if (Creature* summoned = ObjectAccessor::GetCreature(*me, *itr))
                    {
                        if (summoned->GetEntry() == NPC_SCARAB)
                        {
                            summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            summoned->SetReactState(REACT_PASSIVE);
                            summoned->StopMovingAndDisableMovementGenerators();
                            summoned->CastSpell(summoned, SPELL_SUBMERGE_EFFECT, false);
                            summoned->DespawnOrUnsummon(5000);
                            itr = summons.erase(itr);
                            continue;
                        }
                    }

                    ++itr;
                }

                // Spawn 6 Frost Spheres at start
                for (int i = 0; i < 6; i++)
                    if (Creature* sphere = me->SummonCreature(NPC_FROST_SPHERE, SphereSP[i]))
                        if (sphere->IsAIEnabled())
                            sphere->GetAI()->SetData(TYPE_SPHERE_ID, i);

                for (int i = 0; i < 4; i++)
                {
                    if (Creature* burrow = me->SummonCreature(NPC_BURROW, BurrowSP[i]))
                    {
                        burrow->CastSpell(burrow, SPELL_CHURNING_GROUND, false);
                    }
                }

                events.SetPhase(PHASE_MELEE);
                events.ScheduleEvent(EVENT_SUMMON_NERUBIAN, 10000, 0, PHASE_MELEE);
                events.ScheduleEvent(EVENT_FREEZE_SLASH, 15000, 0, PHASE_MELEE);
                events.ScheduleEvent(EVENT_PENETRATING_COLD, 20000, PHASE_MELEE);
                events.ScheduleEvent(EVENT_SUBMERGE, 80000, 0, PHASE_MELEE);
                events.ScheduleEvent(EVENT_BERSERK, 600000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_NERUBIAN_SHADOW_STRIKE, 30000, 0, PHASE_MELEE);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_FREEZE_SLASH:
                            DoCastVictim(SPELL_FREEZE_SLASH);
                            events.ScheduleEvent(EVENT_FREEZE_SLASH, 15000, 0, PHASE_MELEE);
                            return;
                        case EVENT_PENETRATING_COLD:
                            me->CastCustomSpell(SPELL_PENETRATING_COLD, SPELLVALUE_MAX_TARGETS, RAID_MODE(2, 5, 2, 5));
                            events.ScheduleEvent(EVENT_PENETRATING_COLD, 20000, 0, PHASE_MELEE);
                            return;
                        case EVENT_SUMMON_NERUBIAN:
                            {
                                if (IsHeroic() || !reachedPhase3)
                                    me->CastCustomSpell(SPELL_SUMMON_BURROWER, SPELLVALUE_MAX_TARGETS, RAID_MODE(1, 2, 2, 4));

                                events.ScheduleEvent(EVENT_SUMMON_NERUBIAN, 45000, 0, PHASE_MELEE);
                            }
                            return;
                        case EVENT_NERUBIAN_SHADOW_STRIKE:
                            {
                                EntryCheckPredicate pred(NPC_BURROWER);
                                summons.DoAction(ACTION_SHADOW_STRIKE, pred);
                                events.ScheduleEvent(EVENT_NERUBIAN_SHADOW_STRIKE, 30000, 0, PHASE_MELEE);
                            }
                            break;
                        case EVENT_SUBMERGE:
                            {
                                if (!reachedPhase3 && !me->HasAura(SPELL_BERSERK))
                                {
                                    Talk(EMOTE_BURROWER);
                                    DoCastAOE(SPELL_SUMMON_SCARAB);
                                    DoCast(me, SPELL_SUBMERGE_ANUBARAK);
                                    DoCast(me, SPELL_CLEAR_ALL_DEBUFFS);

                                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();

                                    events.Reset();
                                    events.SetPhase(PHASE_SUBMERGED);
                                    events.ScheduleEvent(EVENT_RELOAD_BURROWS, 2000, 0, PHASE_SUBMERGED);
                                    events.ScheduleEvent(EVENT_PURSUING_SPIKE, 2000, 0, PHASE_SUBMERGED);
                                    events.ScheduleEvent(EVENT_EMERGE, 60000, 0, PHASE_SUBMERGED);
                                }
                            }
                            break;
                        case EVENT_RELOAD_BURROWS:
                            {
                                std::random_shuffle(burrowGUID.begin(), burrowGUID.end());

                                for (uint8 i = 0; i < 2; ++i)
                                    activeBurrows.push_back(burrowGUID[i]);
                            }
                            break;
                        case EVENT_PURSUING_SPIKE:
                            DoCast(SPELL_SPIKE_CALL);
                            break;
                        case EVENT_EMERGE:
                            {
                                DoCast(SPELL_SPIKE_TELE);
                                summons.DespawnEntry(NPC_SPIKE);
                                me->RemoveAurasDueToSpell(SPELL_SUBMERGE_ANUBARAK);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                me->SetReactState(REACT_AGGRESSIVE);
                                DoCast(me, SPELL_EMERGE_ANUBARAK);
                                events.Reset();
                                events.SetPhase(PHASE_MELEE);
                                events.ScheduleEvent(EVENT_FREEZE_SLASH, 15000, 0, PHASE_MELEE);
                                events.ScheduleEvent(EVENT_PENETRATING_COLD, 20000, PHASE_MELEE);
                                events.ScheduleEvent(EVENT_SUMMON_NERUBIAN, 10000, 0, PHASE_MELEE);
                                events.ScheduleEvent(EVENT_SUBMERGE, 80000, 0, PHASE_MELEE);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_NERUBIAN_SHADOW_STRIKE, 30000, 0, PHASE_MELEE);
                            }
                            return;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            break;
                    }
                }

                if (HealthBelowPct(30) && events.IsInPhase(PHASE_MELEE) && !reachedPhase3)
                {
                    reachedPhase3 = true;
                    Talk(EMOTE_LEECHING_SWARM);
                    Talk(SAY_LEECHING_SWARM);
                    DoCastAOE(SPELL_LEECHING_SWARM);
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        };
};

typedef boss_anubarak_trial::creature_script_impl AnubarakAI;

class npc_anubarak_scarab : public CreatureScript
{
    public:
        npc_anubarak_scarab() : CreatureScript("npc_anubarak_scarab") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            uint32 determinationTimer;

            void Reset() override
            {
                determinationTimer = urand(5000, 60000);
                DoCast(me, SPELL_ACID_MANDIBLE);
            }

            void JustDied(Unit* killer) override
            {
                DoCast(killer, SPELL_TRAITOR_KING);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                /* Bosskillers don't recognize */
                if (determinationTimer <= diff)
                {
                    DoCast(me, SPELL_DETERMINATION);
                    determinationTimer = urand(10000, 60000);
                }
                else
                    determinationTimer -= diff;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        };
};

class npc_anubarak_nerubian_burrower : public CreatureScript
{
    public:
        npc_anubarak_nerubian_burrower() : CreatureScript("npc_anubarak_nerubian_burrower") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SUBMERGE  = 1,
                EVENT_EMERGE    = 2,
            };

            EventMap events;

            void Reset() override
            {
                DoCast(me, SPELL_EXPOSE_WEAKNESS);
                DoCast(me, SPELL_SPIDER_FRENZY);
                DoCast(me, SPELL_AWAKENED);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_NERUB_SUBMERGE:
                        {
                            if (!me->HasAura(SPELL_PERMAFROST_HELPER))
                            {
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                DoCast(me, SPELL_PERSISTENT_DIRT, true);
                                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SUBMERGE_EFFECT), me->m_Events.CalculateTime(0));
                                events.ScheduleEvent(EVENT_EMERGE, 20000);
                            }
                            else
                                events.ScheduleEvent(EVENT_SUBMERGE, urand(10000, 20000));
                        }
                        break;
                    case ACTION_SHADOW_STRIKE:
                        {
                            if (!me->HasAura(SPELL_AWAKENED))
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_SHADOW_STRIKE);
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SUBMERGE, urand(25000, 35000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUBMERGE:
                            {
                                if (me->GetHealthPct() < 80)
                                    DoCast(me, SPELL_SUBMERGE);
                                else
                                    events.ScheduleEvent(EVENT_SUBMERGE, 2500);
                            }
                            break;
                        case EVENT_EMERGE:
                            me->SetHealth(me->GetMaxHealth());
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->RemoveAurasDueToSpell(SPELL_SUBMERGE_EFFECT);
                            DoCast(me, SPELL_EMERGE_EFFECT);
                            DoCast(me, SPELL_AWAKENED);
                            events.ScheduleEvent(EVENT_SUBMERGE, urand(25000, 35000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        };
};

class npc_anubarak_frost_sphere : public CreatureScript
{
    public:
        npc_anubarak_frost_sphere() : CreatureScript("npc_anubarak_frost_sphere") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , sphereId(0)
                , isFallen(false)
            { }

            uint8 sphereId;
            bool isFallen;

            void Reset() override
            {
                DoCast(SPELL_FROST_SPHERE);
                me->GetMotionMaster()->MoveRandom(20.0f);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_SPHERE_ID)
                    sphereId = data;
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_FROST_SPHERE_FALL)
                {
                    me->RemoveAurasDueToSpell(SPELL_FROST_SPHERE);
                    DoCast(SPELL_PERMAFROST_MODEL);
                    DoCast(SPELL_PERMAFROST_VISUAL);
                    DoCast(SPELL_PERMAFROST);
                    me->SetObjectScale(2.0f);

                    if (me->IsSummon() && !IsHeroic())
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            summoner->m_Events.AddEvent(new DelayEventSetData(summoner, TYPE_RESPAWN_SPHERE_ID, sphereId), summoner->m_Events.CalculateTime(urand(5000, 15000)), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;

                    if (!isFallen)
                    {
                        isFallen = true;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->StopMovingAndDisableMovementGenerators();
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->SendMovementUpdate();
                        me->GetMotionMaster()->MoveSpot();
                        me->GetMotionMaster()->MoveFall();
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FROST_SPHERE_FALL), me->m_Events.CalculateTime(me->GetSplineDuration() + 50));
                    }
                }
            }

            void UpdateAI(uint32 diff) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        };
};

class npc_anubarak_spike : public CreatureScript
{
    public:
        npc_anubarak_spike() : CreatureScript("npc_anubarak_spike") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SEARCH_FROST_SPHERE   = 1,
                EVENT_IMPALE_MIDDLE         = 2,
                EVENT_IMPALE_FAST           = 3,
                EVENT_RESET                 = 4,

                PHASE_NO_MOVEMENT           = 0,
                PHASE_IMPALE_NORMAL         = 1,
                PHASE_IMPALE_MIDDLE         = 2,
                PHASE_IMPALE_FAST           = 3,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_FROST_SPHERE_HIT)
                {
                    me->RemoveAurasDueToSpell(SPELL_SPIKE_SPEED1);
                    me->RemoveAurasDueToSpell(SPELL_SPIKE_SPEED2);
                    me->RemoveAurasDueToSpell(SPELL_SPIKE_SPEED3);
                    me->StopMovingAndDisableMovementGenerators();

                    events.Reset();
                    events.ScheduleEvent(EVENT_RESET, 5000);
                }
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_RESET, 250);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SEARCH_FROST_SPHERE:
                            events.ScheduleEvent(EVENT_SEARCH_FROST_SPHERE, 500);
                            DoCastAOE(SPELL_SPIKE_FAIL);
                            break;
                        case EVENT_RESET:
                            {
                                DoCast(me, SPELL_SPIKE_SPEED1);
                                DoCast(me, SPELL_SPIKE_TRAIL);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                {
                                    Talk(EMOTE_SPIKE, target);
                                    DoCast(target, SPELL_MARK);
                                    me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, 0, true, 5.f);
                                }

                                events.ScheduleEvent(EVENT_SEARCH_FROST_SPHERE, 500);
                                events.ScheduleEvent(EVENT_IMPALE_MIDDLE, 7000);
                            }
                            break;
                        case EVENT_IMPALE_MIDDLE:
                            me->RemoveAura(SPELL_SPIKE_SPEED1);
                            DoCast(me, SPELL_SPIKE_SPEED2);
                            events.ScheduleEvent(EVENT_IMPALE_FAST, 7000);
                            break;
                        case EVENT_IMPALE_FAST:
                            me->RemoveAura(SPELL_SPIKE_SPEED2);
                            DoCast(me, SPELL_SPIKE_SPEED3);
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        };
};

class spell_anubarak_leeching_swarm : public SpellScriptLoader
{
    public:
        spell_anubarak_leeching_swarm() : SpellScriptLoader("spell_anubarak_leeching_swarm") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                Unit* caster = GetCaster();

                if (Unit* target = GetTarget())
                {
                    int32 lifeLeeched = target->CountPctFromCurHealth(aurEff->GetAmount());

                    if (lifeLeeched < 1000)
                        lifeLeeched = 1000;

                    caster->CastCustomSpell(target, SPELL_LEECHING_SWARM_DMG, &lifeLeeched, 0, 0, true);
                    caster->CastCustomSpell(caster, SPELL_LEECHING_SWARM_HEAL, &lifeLeeched, 0, 0, true);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_anubarak_pursuing_spikes : public SpellScriptLoader
{
    public:
        spell_anubarak_pursuing_spikes() : SpellScriptLoader("spell_anubarak_pursuing_spikes") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Creature* caster = GetCreatureCaster();
                Creature* target = GetHitCreature();

                if (caster && target && caster->IsAIEnabled())
                {
                    target->DespawnOrUnsummon(3000);

                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_FROST_SPHERE_HIT);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_anubarak_nerub_submerge : public SpellScriptLoader
{
    public:
        spell_anubarak_nerub_submerge() : SpellScriptLoader("spell_anubarak_nerub_submerge") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* caster = GetCreatureCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_NERUB_SUBMERGE);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_anubarak_summon_scarab : public SpellScriptLoader
{
    public:
        spell_anubarak_summon_scarab() : SpellScriptLoader("spell_anubarak_summon_scarab") { }

    public:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (caster && caster->IsAIEnabled() && target)
                    if (AnubarakAI* anubarakAI = dynamic_cast<AnubarakAI*>(caster->GetAI()))
                        if (!anubarakAI->IsBurrowActive(target->GetGUID()))
                            PreventDefaultAction();
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_anubarak_trial()
{
    new boss_anubarak_trial();
    new npc_anubarak_scarab();
    new npc_anubarak_nerubian_burrower();
    new npc_anubarak_spike();
    new npc_anubarak_frost_sphere();

    new spell_anubarak_leeching_swarm();
    new spell_anubarak_pursuing_spikes();
    new spell_anubarak_nerub_submerge();
    new spell_anubarak_summon_scarab();
}

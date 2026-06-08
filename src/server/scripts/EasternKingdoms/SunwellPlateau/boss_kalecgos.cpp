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

#include "ScriptMgr.h"
#include "sunwell_plateau.h"

enum
{
    ACTION_ENRAGE               = -1,
    ACTION_KALEC_FAILED         = -2,
    ACTION_KALEC_WIN            = -3,
    ACTION_KALECGOS_BANISHED    = -4,
    ACTION_START_FIGHT          = -5,
};

#define FLY_X           1679, 900, 82
#define FLY_Y           900
#define FLY_Z           82

#define CENTER_X        1705
#define CENTER_Y        930
#define RADIUS          30

#define DRAGON_REALM_Z  53.079f
#define DEMON_REALM_Z   -74.558f


const Position SathrovarrSP = { 1704.619995f, 927.780029f, -74.f, 2.f };

const Position KalecSP = { 1703.08f, 937.783f, -74.5583f, 4.87343f };

class boss_kalecgos : public CreatureScript
{
    public:
        boss_kalecgos() : CreatureScript("boss_kalecgos") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<creature_scripts_impl>(creature);
        }

        struct creature_scripts_impl : public BossAI
        {
            creature_scripts_impl(Creature* creature) : BossAI(creature, BOSS_KALECGOS) { }

            enum
            {
                EVENT_ARCANE_BUFFET             = 1,
                EVENT_FROST_BREATH              = 2,
                EVENT_WILD_MAGIC                = 3,
                EVENT_SPECTRAL_BLAST_INITIAL    = 4,
                EVENT_SPECTRAL_BLAST            = 5,
                EVENT_TAIL_LASH                 = 6,
                EVENT_CHECK_COMBAT_AREA         = 7,
                EVENT_RESET_ANTISPAM            = 8,

                SPELL_SPECTRAL_BLAST            = 44869,
                SPELL_ARCANE_BUFFET             = 45018,
                SPELL_FROST_BREATH              = 44799,
                SPELL_TAIL_LASH                 = 45122,
                SPELL_BANISH                    = 44836,
                SPELL_TRANSFORM_KALEC           = 44670,
                SPELL_ENRAGE                    = 44807,
                AURA_SPECTRAL_REALM             = 46021,

                SAY_EVIL_AGGRO                  = 0,
                SAY_EVIL_SLAY                   = 1,
                SAY_GOOD_PLRWIN                 = 2,
                SAY_EVIL_ENRAGE                 = 3,

                ACTION_OUTRO_FAIL_1             = 1,
                ACTION_OUTRO_FAIL_2             = 2,
                ACTION_OUTRO_FAIL_3             = 3,
                ACTION_OUTRO_WIN_1              = 4,
                ACTION_OUTRO_WIN_2              = 5,
                ACTION_OUTRO_WIN_3              = 6,
            };

            ObjectGuid sathrovarrGUID;
            bool isEnraged;
            bool isBanished;
            bool slayAntiSpam;

            void InitializeAI()
            {
                isEnraged = false;
                isBanished = false;
                slayAntiSpam = false;
                Reset();
            }

            void Reset() override
            {
                _Reset();
                DespawnCreature(sathrovarrGUID);
                me->SetDisableGravity(false);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetStandState(UNIT_STAND_STATE_SLEEP);
                instance->DoRemoveAurasDueToSpellOnPlayers(AURA_SPECTRAL_REALM);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_SATHROVARR)
                {
                    sathrovarrGUID = summoned->GetGUID();
                    return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void StopFight()
            {
                events.Reset();
                me->SetDisableGravity(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->RemoveAllAurasOnEvade();
                me->CastStop();
                me->DeleteThreatList();
                AttackStop();
                me->CombatStop();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ENRAGE:
                        isEnraged = true;
                        me->CastSpell(me, SPELL_ENRAGE, true);
                        break;
                    case ACTION_KALEC_FAILED:
                        StopFight();
                        instance->DoRemoveAurasDueToSpellOnPlayers(AURA_SPECTRAL_REALM);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_FAIL_1), me->m_Events.CalculateTime(500));
                        break;
                    case ACTION_OUTRO_FAIL_1:
                        Talk(SAY_EVIL_ENRAGE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_FAIL_2), me->m_Events.CalculateTime(3000));
                        break;
                    case ACTION_OUTRO_FAIL_2:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                        me->SetDisableGravity(true);
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 15.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_FAIL_3), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_OUTRO_FAIL_3:
                        EnterEvadeMode();
                        break;
                    case ACTION_KALEC_WIN:
                        StopFight();
                        me->setFaction(35);
                        instance->SetBossState(DATA_KALECGOS, DONE);
                        instance->DoRemoveAurasDueToSpellOnPlayers(AURA_SPECTRAL_REALM);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_WIN_1), me->m_Events.CalculateTime(500));
                        break;
                    case ACTION_OUTRO_WIN_1:
                        Talk(SAY_GOOD_PLRWIN);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_WIN_2), me->m_Events.CalculateTime(7000));
                        break;
                    case ACTION_OUTRO_WIN_2:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                        me->SetDisableGravity(true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_WIN_3), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_OUTRO_WIN_3:
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 15.f);
                        me->DespawnOrUnsummon(me->GetSplineDuration());
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_EVIL_AGGRO);
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->SummonCreature(NPC_SATHROVARR, SathrovarrSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1200000);
                events.ScheduleEvent(EVENT_CHECK_COMBAT_AREA, 1000);
                events.ScheduleEvent(EVENT_ARCANE_BUFFET, 8000);
                events.ScheduleEvent(EVENT_WILD_MAGIC, 10000);
                events.ScheduleEvent(EVENT_FROST_BREATH, 15000);
                events.ScheduleEvent(EVENT_SPECTRAL_BLAST_INITIAL, urand(20000, 25000));
                events.ScheduleEvent(EVENT_TAIL_LASH, 25000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_EVIL_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isEnraged && me->HealthBelowPctDamaged(10, damage))
                {
                    if (Creature* sathrovarr = ObjectAccessor::GetCreature(*me, sathrovarrGUID))
                        sathrovarr->AI()->DoAction(ACTION_ENRAGE);

                    DoAction(ACTION_ENRAGE);
                }

                if (!isBanished && me->HealthBelowPctDamaged(1, damage))
                {
                    isBanished = true;
                    me->CastSpell(me, SPELL_BANISH, true);

                    if (Creature* sathrovarr = ObjectAccessor::GetCreature(*me, sathrovarrGUID))
                        sathrovarr->AI()->DoAction(ACTION_KALECGOS_BANISHED);
                }

                if (damage >= me->GetHealth())
                    damage = me->GetHealth() - 1;
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_ARCANE_BUFFET:
                            DoCastAOE(SPELL_ARCANE_BUFFET);
                            events.ScheduleEvent(EVENT_ARCANE_BUFFET, 8000);
                            break;
                        case EVENT_FROST_BREATH:
                            DoCastAOE(SPELL_FROST_BREATH);
                            events.ScheduleEvent(EVENT_FROST_BREATH, 15000);
                            break;
                        case EVENT_WILD_MAGIC:
                            {
                                static const uint32 WildMagicSpellEntry[6] =
                                {
                                    44978,
                                    45001,
                                    45002,
                                    45004,
                                    45006,
                                    45010,
                                };

                                DoCastAOE(WildMagicSpellEntry[urand(0, 6)]);
                                events.ScheduleEvent(EVENT_WILD_MAGIC, 20000);
                            }
                            break;
                        case EVENT_SPECTRAL_BLAST_INITIAL:
                            {
                                if (Creature* sathrovarr = ObjectAccessor::GetCreature(*me, sathrovarrGUID))
                                    sathrovarr->AI()->DoAction(ACTION_START_FIGHT);

                            }
                        case EVENT_SPECTRAL_BLAST:
                            DoCastAOE(SPELL_SPECTRAL_BLAST);
                            events.ScheduleEvent(EVENT_SPECTRAL_BLAST, urand(20000, 25000));
                            break;
                        case EVENT_TAIL_LASH:
                            DoCastAOE(SPELL_TAIL_LASH);
                            events.ScheduleEvent(EVENT_TAIL_LASH, 15000);
                            break;
                        case EVENT_CHECK_COMBAT_AREA:
                            {
                                if (me->GetDistance(CENTER_X, CENTER_Y, DRAGON_REALM_Z) >= 75)
                                {
                                    EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_TAIL_LASH, 1000);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_sathrovarr : public CreatureScript
{
    public:
        boss_sathrovarr() : CreatureScript("boss_sathrovarr") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_scripts_impl>(creature);
        }

        struct creature_scripts_impl : public ScriptedAI
        {
            creature_scripts_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SHADOW_BOLT       = 1,
                EVENT_AGONY_CURSE       = 2,
                EVENT_CORRUPTION_STRIKE = 3,
                EVENT_CHECK             = 4,
                EVENT_RESET_THREAT      = 5,
                EVENT_RESET_ANTISPAM    = 6,

                SPELL_CORRUPTION_STRIKE = 45029,
                SPELL_AGONY_CURSE       = 45032,
                SPELL_SHADOW_BOLT       = 45031,
                SPELL_BANISH            = 44836,
                SPELL_ENRAGE            = 44807,

                SAY_SATH_AGGRO          = 0,
                SAY_SATH_SLAY           = 1,
                SAY_SATH_DEATH          = 2,
                SAY_SATH_SPELL1         = 3,
                SAY_SATH_SPELL2         = 4,
            };

            EventMap events;
            ObjectGuid kalecGUID;
            bool canDie;
            bool isEnraged;
            bool isBanished;
            bool slayAntiSpam;

            void InitializeAI() override
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);

                if (Creature* kalec = me->SummonCreature(NPC_KALEC, KalecSP))
                    kalecGUID = kalec->GetGUID();
            }

            void Reset() override
            {
                events.Reset();
                canDie = false;
                isEnraged = false;
                isBanished = false;
                slayAntiSpam = false;
            }

            void OnDespawn() override
            {
                DespawnCreature(kalecGUID);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ENRAGE:
                        isEnraged = true;
                        me->CastSpell(me, SPELL_ENRAGE, true);
                        break;
                    case ACTION_KALECGOS_BANISHED:
                        {
                            canDie = true;

                            if (isBanished)
                                me->Kill(me);
                        }
                        break;
                    case ACTION_START_FIGHT:
                        {
                            me->SetReactState(REACT_AGGRESSIVE);

                            if (Creature* kalec = ObjectAccessor::GetCreature(*me, kalecGUID))
                            {
                                kalec->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                kalec->SetReactState(REACT_AGGRESSIVE);
                                me->CombatStart(kalec);
                                me->AddThreat(kalec, std::numeric_limits<float>::max());
                                kalec->AddThreat(me, std::numeric_limits<float>::max());
                            }
                        }
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                if (summoned->GetEntry() == NPC_KALEC)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_KALEC_FAILED);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_SATH_AGGRO);
                events.ScheduleEvent(EVENT_CHECK, 1000);
                events.ScheduleEvent(EVENT_RESET_THREAT, 1000);
                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(7000, 10000));
                events.ScheduleEvent(EVENT_CORRUPTION_STRIKE, 13000);
                events.ScheduleEvent(EVENT_AGONY_CURSE, 20000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SATH_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isEnraged && me->HealthBelowPctDamaged(10, damage))
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_ENRAGE);

                    DoAction(ACTION_ENRAGE);
                }

                if (!isBanished && me->HealthBelowPctDamaged(1, damage))
                {
                    isBanished = true;

                    if (canDie)
                        me->Kill(me);
                    else
                        me->CastSpell(me, SPELL_BANISH, true);
                }

                if (!canDie && me->GetHealth() <= damage)
                    damage = me->GetHealth() - 1;
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_SATH_DEATH);
                events.Reset();
                DespawnCreature(kalecGUID);
                me->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), DRAGON_REALM_Z, me->GetOrientation());

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_KALEC_WIN);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHECK:
                            events.ScheduleEvent(EVENT_CHECK, 1000);
                            break;
                        case EVENT_RESET_THREAT:
                            {
                                auto threatlist = me->getThreatManager().getThreatList();

                                for (auto itr = threatlist.begin(); itr != threatlist.end(); ++itr)
                                {
                                    if (Unit* unit = ObjectAccessor::GetUnit(*me, (*itr)->getUnitGuid()))
                                        if (unit->GetEntry() == NPC_KALEC)
                                            me->getThreatManager().modifyThreatPercent(unit, 5);
                                        else
                                            me->getThreatManager().modifyThreatPercent(unit, -5);
                                }

                                events.ScheduleEvent(EVENT_RESET_THREAT, 1000);
                            }
                            break;
                        case EVENT_SHADOW_BOLT:
                            {
                                if (!(rand32() % 5))
                                    Talk(SAY_SATH_SPELL1);

                                DoCastVictim(SPELL_SHADOW_BOLT);
                                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(7000, 10000));
                            }
                            break;
                        case EVENT_CORRUPTION_STRIKE:
                            {
                                if (!(rand32() % 5))
                                    Talk(SAY_SATH_SPELL2);

                                DoCastVictim(SPELL_CORRUPTION_STRIKE);
                                events.ScheduleEvent(EVENT_CORRUPTION_STRIKE, 13000);
                            }
                            break;
                        case EVENT_AGONY_CURSE:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true, -SPELL_AGONY_CURSE);

                                if (!target)
                                    target = me->GetVictim();

                                DoCast(target, SPELL_AGONY_CURSE);
                                events.ScheduleEvent(EVENT_AGONY_CURSE, 20000);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_kalec : public CreatureScript
{
    public:
        boss_kalec() : CreatureScript("boss_kalec") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_scripts_impl>(creature);
        }

        struct creature_scripts_impl : public ScriptedAI
        {
            creature_scripts_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HEROIC_STRIKE     = 1,
                EVENT_REVITALIZE        = 2,
                EVENT_SAY_AGGRO         = 3,

                SPELL_HEROIC_STRIKE     = 45026,
                SPELL_REVITALIZE        = 45027,

                SAY_GOOD_AGGRO          = 0,
                SAY_GOOD_NEAR_DEATH     = 1,
                SAY_GOOD_NEAR_DEATH2    = 2,
            };

            EventMap events;
            uint8 eventHealthPct;

            void InitializeAI() override
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void Reset() override
            {
                events.Reset();
                eventHealthPct = 50;
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_HEROIC_STRIKE, 3000);
                events.ScheduleEvent(EVENT_REVITALIZE, 5000);
                events.ScheduleEvent(EVENT_SAY_AGGRO, 5000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (eventHealthPct && HealthBelowPct(eventHealthPct))
                {
                    switch (eventHealthPct)
                    {
                        case 50:
                            Talk(SAY_GOOD_NEAR_DEATH);
                            eventHealthPct = 10;
                            break;
                        case 10:
                            Talk(SAY_GOOD_NEAR_DEATH2);
                            eventHealthPct = 0;
                            break;
                    }
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HEROIC_STRIKE:
                            DoCastVictim(SPELL_HEROIC_STRIKE);
                            events.ScheduleEvent(EVENT_HEROIC_STRIKE, 2000);
                            break;
                        case EVENT_REVITALIZE:
                            DoCast(me, SPELL_REVITALIZE);
                            events.ScheduleEvent(EVENT_REVITALIZE, 5000);
                            break;
                        case EVENT_SAY_AGGRO:
                            Talk(SAY_GOOD_AGGRO);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_kalecgos_spectral_rift : public GameObjectScript
{
    public:
        go_kalecgos_spectral_rift() : GameObjectScript("go_kalecgos_spectral_rift") { }

    private:
        enum
        {
            AURA_SPECTRAL_EXHAUSTION = 44867,
        };

        bool OnGossipHello(Player* player, GameObject* go)
        {
            go->CastSpell(player, 44811);
            return true;
        }
};

class spell_kalecgos_spectral_realm : public SpellScriptLoader
{
    public:
        spell_kalecgos_spectral_realm() : SpellScriptLoader("spell_kalecgos_spectral_realm") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_TELEPORT_SPECTRAL = 46019,
                AURA_SPECTRAL_REALM     = 46021,
            };

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();

                if (Unit* target = GetHitUnit())
                {
                    target->CastSpell(target, SPELL_TELEPORT_SPECTRAL, false);
                    target->CastSpell(target, AURA_SPECTRAL_REALM, false);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_kalecgos_spectral_blast : public SpellScriptLoader
{
    public:
        spell_kalecgos_spectral_blast() : SpellScriptLoader("spell_kalecgos_spectral_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                AURA_SPECTRAL_REALM         = 46021,
                AURA_SPECTRAL_EXHAUSTION    = 44867,
            };

            class BlastCheck
            {
                public:
                    BlastCheck(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Unit* target = object->ToUnit())
                            if (m_caster->GetVictim() == target || target->HasAura(AURA_SPECTRAL_EXHAUSTION) || target->HasAura(AURA_SPECTRAL_REALM))
                                return true;

                        return false;
                    }

                private:
                    Unit* m_caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(BlastCheck(caster));

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->CastSpell(target, 44866, true);
                    caster->CastSpell(target, 46648, true);
                    caster->CastSpell(target, 44811, true);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_kalecgos_spectral_realm_aura : public SpellScriptLoader
{
    public:
        spell_kalecgos_spectral_realm_aura() : SpellScriptLoader("spell_kalecgos_spectral_realm_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, 46020, true);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectApplyFn(aura_script_impl::AfterRemove, EFFECT_0, SPELL_AURA_MOD_INVISIBILITY_DETECT, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_kalecgos_curse_of_boundless_agony : public SpellScriptLoader
{
    public:
        spell_kalecgos_curse_of_boundless_agony() : SpellScriptLoader("spell_kalecgos_curse_of_boundless_agony") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnUpdate(AuraEffect* aurEff)
            {
                if (aurEff->GetTickNumber() % 5)
                    return;

                aurEff->SetAmount(int32(aurEff->GetAmount() * 2));
            }

            void CalculateAmount(AuraEffect const * /*aurEff*/, int32& amount, bool& canBeRecalculated)
            {
                amount = GetSpellInfo()->Effects[EFFECT_0].BasePoints;
                canBeRecalculated = false;
            }

            void Register() override
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::OnUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_kalecgos()
{
    new boss_kalecgos();
    new boss_sathrovarr();
    new boss_kalec();

    new go_kalecgos_spectral_rift();

    new spell_kalecgos_spectral_realm();
    new spell_kalecgos_spectral_blast();
    new spell_kalecgos_spectral_realm_aura();
    new spell_kalecgos_curse_of_boundless_agony();
}

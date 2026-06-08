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

#include "ScriptedCreature.h"
#include "trial_of_the_champion.h"

class boss_eadric : public CreatureScript
{
public:
    boss_eadric() : CreatureScript("boss_eadric") { }

    struct boss_eadricAI : public BossAI
    {
        boss_eadricAI(Creature* creature) : BossAI(creature, BOSS_ARGENT_CHALLENGE), defeat(false) { }

        enum
        {
            SAY_INTRO                           = 0,
            SAY_AGGRO,
            EMOTE_RADIANCE,
            EMOTE_HAMMER,
            SAY_HAMMER,
            SAY_SLAY,
            SAY_DEFEAT,

            EVENT_VENGEANCE                     = 1,
            EVENT_RADIANCE,
            EVENT_HAMMER_OF_JUSTICE,
            EVENT_HAMMER_OF_THE_RIGHTEOUS,

            SPELL_EADRIC_ACHIEVEMENT            = 68197,
            SPELL_HAMMER_JUSTICE                = 66863,
            SPELL_HAMMER_RIGHTEOUS              = 66867,
            SPELL_HAMMER_HIT                    = 66905,
            SPELL_RADIANCE                      = 66935,
            SPELL_VENGEANCE                     = 66865,

            ACTION_RETURN_HOME                  = -1
        };

        void InitializeAI() override
        {
            Reset();
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_INTRO, ObjectGuid::Empty, false), me->m_Events.CalculateTime(10000));
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* spellInfo, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth() && !defeat)
            {
                if (spellInfo && spellInfo->Id == SPELL_HAMMER_HIT)
                    instance->DoCastSpellOnPlayers(SPELL_EADRIC_ACHIEVEMENT);

                damage = 0;
                defeat = true;
                Talk(SAY_DEFEAT);
                me->RemoveAllAurasOnEvade();
                me->StopMoving();
                me->CombatStop(true);
                me->AttackStop();
                me->setFaction(35);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN_HOME), me->m_Events.CalculateTime(5000));
            }
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_RETURN_HOME)
            {
                me->SetHomePosition(746.8284f, 660.5120f, 411.6872f, 4.73f);
                me->GetMotionMaster()->MoveTargetedHome();
            }
        }

        void EnterEvadeMode() override
        {
            if (!defeat)
                instance->SetBossState(BOSS_ARGENT_CHALLENGE, FAIL);
        }

        void JustReachedHome() override
        {
            instance->SetBossState(BOSS_ARGENT_CHALLENGE, DONE);
            me->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_VENGEANCE, 10000);
            events.ScheduleEvent(EVENT_RADIANCE, 16000);
            events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 25000);
        }

        void KilledUnit(Unit* /*who*/) override
        {
            Talk(SAY_SLAY);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_VENGEANCE:
                    DoCast(SPELL_VENGEANCE);
                    events.ScheduleEvent(EVENT_VENGEANCE, 10000);
                    break;
                case EVENT_RADIANCE:
                    Talk(EMOTE_RADIANCE);
                    DoCast(SPELL_RADIANCE);
                    events.ScheduleEvent(EVENT_RADIANCE, 16000);
                    break;
                case EVENT_HAMMER_OF_JUSTICE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 55.0f, true))
                    {
                        hammerTarget = target->GetGUID();
                        DoCast(target, SPELL_HAMMER_JUSTICE);
                    }

                    events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 25000);
                    events.ScheduleEvent(EVENT_HAMMER_OF_THE_RIGHTEOUS, urand(3000, 6000));
                    break;
                case EVENT_HAMMER_OF_THE_RIGHTEOUS:
                    if (Unit* target = ObjectAccessor::GetUnit(*me, hammerTarget))
                    {
                        DoCast(target, SPELL_HAMMER_RIGHTEOUS);
                        Talk(EMOTE_HAMMER, target);
                        Talk(SAY_HAMMER);
                    }
                    break;
            }
        }

    private:
        ObjectGuid hammerTarget;
        bool defeat;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_eadricAI>(creature);
    }
};

class boss_paletress : public CreatureScript
{
public:
    boss_paletress() : CreatureScript("boss_paletress") { }

    struct boss_paletressAI : public BossAI
    {
        boss_paletressAI(Creature* creature) : BossAI(creature, BOSS_ARGENT_CHALLENGE), shielded(false), defeat(false) { }
        
        enum
        {
            SAY_INTRO_1                     = 0,
            SAY_INTRO_2                     = 1,
            SAY_AGGRO                       = 2,
            SAY_MEMORY_SUMMON               = 3,
            SAY_MEMORY_DEATH                = 4,
            SAY_SLAY                        = 5,
            SAY_DEFEAT                      = 6,

            EVENT_HOLY_FIRE                 = 1,
            EVENT_HOLY_SMITE,
            EVENT_RENEW,
            EVENT_CONFESS,
            EVENT_SUMMON_MEMORY,

            SPELL_SMITE                     = 66536,
            SPELL_HOLY_FIRE                 = 66538,
            SPELL_RENEW                     = 66537,
            SPELL_HOLY_NOVA                 = 66546,
            SPELL_SHIELD                    = 66515,
            SPELL_CONFESS                   = 66680,
            SPELL_SUMMON_MEMORY             = 66545,

            ACTION_RETURN_HOME              = -1
        };

        void InitializeAI() override
        {
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_INTRO_1, ObjectGuid::Empty, false), me->m_Events.CalculateTime(10000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_INTRO_2, ObjectGuid::Empty, false), me->m_Events.CalculateTime(16000));
            Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!shielded && me->HealthBelowPctDamaged(25, damage))
            {
                shielded = true;
                me->InterruptNonMeleeSpells(true);
                DoCast(SPELL_HOLY_NOVA);
                DoCast(me, SPELL_SHIELD, true);
                events.ScheduleEvent(EVENT_CONFESS, 2000);
            }

            if (damage >= me->GetHealth() && !defeat)
            {
                damage = 0;
                defeat = true;
                Talk(SAY_DEFEAT);
                me->RemoveAllAurasOnEvade();
                me->AttackStop();
                me->StopMoving();
                me->setFaction(35);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN_HOME), me->m_Events.CalculateTime(5000));
            }
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_RETURN_HOME)
            {
                me->SetHomePosition(746.87f, 665.87f, 411.75f, me->GetOrientation());
                me->GetMotionMaster()->MoveTargetedHome();
            }
        }

        void EnterEvadeMode() override
        {
            if (!defeat)
                instance->SetBossState(BOSS_ARGENT_CHALLENGE, FAIL);
        }

        void JustReachedHome() override
        {
            instance->SetBossState(BOSS_ARGENT_CHALLENGE, DONE);
            me->DespawnOrUnsummon();
        }
        
        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_HOLY_FIRE, urand(9000, 12000));
            events.ScheduleEvent(EVENT_HOLY_SMITE, urand(5000, 7000));
            events.ScheduleEvent(EVENT_RENEW, 20000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_HOLY_FIRE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_HOLY_FIRE);
                    events.ScheduleEvent(EVENT_HOLY_FIRE, urand(9000, 12000));
                    break;
                case EVENT_HOLY_SMITE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_SMITE);
                    events.ScheduleEvent(EVENT_HOLY_SMITE, urand(3000, 5000));
                    break;
                case EVENT_RENEW:
                    if (Unit* ally = DoSelectLowestHpFriendly(100.0f, 30000))
                        DoCast(ally, SPELL_RENEW);
                    
                    events.ScheduleEvent(EVENT_RENEW, 20000);
                    break;
                case EVENT_CONFESS:
                    DoCast(SPELL_CONFESS);
                    events.ScheduleEvent(EVENT_SUMMON_MEMORY, 2000);
                    break;
                case EVENT_SUMMON_MEMORY:
                    Talk(SAY_MEMORY_SUMMON);
                    DoCast(SPELL_SUMMON_MEMORY);
                    break;
            }
        }

        void KilledUnit(Unit* /*who*/) override
        {
            Talk(SAY_SLAY);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            Talk(SAY_MEMORY_DEATH);
            me->RemoveAurasDueToSpell(SPELL_SHIELD);
        }

    private:
        bool shielded;
        bool defeat;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_paletressAI>(creature);
    }
};

class npc_memory : public CreatureScript
{
public:
    npc_memory() : CreatureScript("npc_memory") { }

    struct npc_memoryAI : public ScriptedAI 
    {
        npc_memoryAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        enum
        {
            EMOTE_WAKING_NIGHTMARE          = 0,

            SPELL_OLD_WOUNDS                = 66620,
            SPELL_SHADOWS_PAST              = 66619,
            SPELL_WAKING_NIGHTMARE          = 66552
        };

        void Initialize()
        {
            oldWoundsTimer = 12000;
            shadowPastTimer = 5000;
            wakingNightmareTimer = 7000;
        }

        void Reset() override
        {
            Initialize();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (oldWoundsTimer <= diff)
            {
                DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f, true), SPELL_OLD_WOUNDS);
                oldWoundsTimer = 12000;
            }
            else
                oldWoundsTimer -= diff;

            if (wakingNightmareTimer <= diff)
            {
                Talk(EMOTE_WAKING_NIGHTMARE);
                DoCast(SPELL_WAKING_NIGHTMARE);
                wakingNightmareTimer = 7000;
            }
            else
                wakingNightmareTimer -= diff;

            if (shadowPastTimer <= diff)
            {
                DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true), SPELL_SHADOWS_PAST);
                shadowPastTimer = 5000;
            }
            else
                shadowPastTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 oldWoundsTimer;
        uint32 shadowPastTimer;
        uint32 wakingNightmareTimer;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_memoryAI(creature);
    }
};

Position const SoldierPositions[3][3] =
{
    {
        { 712.14f, 628.42f, 411.88f, 5.81f },
        { 742.44f, 650.29f, 411.79f, 4.60f },
        { 783.33f, 615.29f, 411.84f, 2.79f }
    },

    {
        { 713.12f, 632.97f, 411.90f, 5.81f },
        { 746.73f, 650.24f, 411.56f, 4.60f },
        { 781.32f, 610.54f, 411.82f, 2.79f }
    },

    {
        { 715.06f, 637.07f, 411.91f, 5.81f },
        { 750.72f, 650.20f, 411.77f, 4.60f },
        { 779.77f, 607.03f, 411.81f, 2.79f }
    }
};

class npc_argent_soldier : public CreatureScript
{
public:
    npc_argent_soldier() : CreatureScript("npc_argent_soldier") { }

    struct npc_argent_soldierAI : public ScriptedAI
    {
        npc_argent_soldierAI(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            // Lightwielder

            SPELL_BLAZING_LIGHT             = 67247,
            SPELL_CLEAVE                    = 68868,
            SPELL_UNBALANCING_STRIKE        = 67237,

            EVENT_BLAZING_LIGHT             = 1,
            EVENT_CLEAVE,
            EVENT_UNBALANCING_STRIKE,

            // Monk

            SPELL_FLURRY_OF_BLOWS           = 67233,
            SPELL_PUMMEL                    = 67235,
            SPELL_DIVINE_SHIELD             = 67251,
            SPELL_FINAL_MEDITATION          = 67255,

            EVENT_FLURRY_OF_BLOWS           = 4,
            EVENT_PUMMEL,
            EVENT_FINAL_MEDITATION,

            // Priestess

            SPELL_FOUNTAIN_OF_LIGHT         = 67194,
            SPELL_HOLY_SMITE                = 67289,
            SPELL_SHADOW_WORD_PAIN          = 65541,
            SPELL_MIND_CONTROL              = 67229,

            EVENT_FOUNTAIN_OF_LIGHT         = 7,
            EVENT_HOLY_SMITE,
            EVENT_SHADOW_WORD_PAIN,
            EVENT_MIND_CONTROL
        };

        void InitializeAI() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        }

        void SetData(uint32 type, uint32 /*uiData*/) override
        {
            switch (me->GetEntry())
            {
                case NPC_ARGENT_LIGHWIELDER:
                    me->GetMotionMaster()->MoveSplinePoint(SoldierPositions[0][type], 0.0f, false, false, (Unit*)0, SoldierPositions[0][type].GetOrientation());
                    break;
                case NPC_ARGENT_MONK:
                    me->GetMotionMaster()->MoveSplinePoint(SoldierPositions[1][type], 0.0f, false, false, (Unit*)0, SoldierPositions[0][type].GetOrientation());
                    break;
                case NPC_PRIESTESS:
                    me->GetMotionMaster()->MoveSplinePoint(SoldierPositions[2][type], 0.0f, false, false, (Unit*)0, SoldierPositions[0][type].GetOrientation());
                    break;
            }
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void EnterCombat(Unit* /*who*/) override
        {
            switch (me->GetEntry())
            {
                case NPC_ARGENT_LIGHWIELDER:
                    if (IsHeroic())
                        events.ScheduleEvent(SPELL_UNBALANCING_STRIKE, 5000);

                    events.ScheduleEvent(EVENT_BLAZING_LIGHT, 20000);
                    events.ScheduleEvent(EVENT_CLEAVE, 8000);
                    break;
                case NPC_ARGENT_MONK:
                    events.ScheduleEvent(EVENT_FLURRY_OF_BLOWS, 8000);
                    events.ScheduleEvent(EVENT_PUMMEL, 5000);
                    break;
                case NPC_PRIESTESS:
                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_MIND_CONTROL, 15000);

                    events.ScheduleEvent(EVENT_FOUNTAIN_OF_LIGHT, 10000);
                    events.ScheduleEvent(EVENT_HOLY_SMITE, 0);
                    events.ScheduleEvent(EVENT_SHADOW_WORD_PAIN, 5000);
                    break;
            }

            me->SetHomePosition(me->GetPosition());

            me->CallForHelp(10.0f);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                // Lightwielder
                case EVENT_BLAZING_LIGHT:
                    if (Unit* friendly = DoSelectLowestHpFriendly(50.0f, 5000))
                        DoCast(friendly, SPELL_BLAZING_LIGHT);

                    events.ScheduleEvent(EVENT_BLAZING_LIGHT, 25000);
                    break;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, 10000);
                    break;
                case EVENT_UNBALANCING_STRIKE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f, true), SPELL_UNBALANCING_STRIKE);
                    events.ScheduleEvent(EVENT_UNBALANCING_STRIKE, 15000);
                    break;
                // Monk
                case EVENT_FLURRY_OF_BLOWS:
                    DoCast(SPELL_FLURRY_OF_BLOWS);
                    events.ScheduleEvent(EVENT_FLURRY_OF_BLOWS, 20000);
                    break;
                case EVENT_PUMMEL:
                    if (me->GetVictim() && me->GetVictim()->HasUnitState(UNIT_STATE_CASTING))
                    {
                        DoCastVictim(SPELL_PUMMEL);
                        events.ScheduleEvent(EVENT_PUMMEL, 10000);
                    }
                    else
                        events.ScheduleEvent(EVENT_PUMMEL, 1000);
                    break;
                case EVENT_FINAL_MEDITATION:
                    DoCast(SPELL_FINAL_MEDITATION);
                    break;
                // Priestess
                case EVENT_FOUNTAIN_OF_LIGHT:
                    DoCast(SPELL_FOUNTAIN_OF_LIGHT);
                    events.ScheduleEvent(EVENT_FOUNTAIN_OF_LIGHT, 35000);
                    break;
                case EVENT_HOLY_SMITE:
                    if (me->GetVictim()->IsWithinDist(me, 50.0f) && me->GetPower(POWER_MANA) >= 75)
                    {
                        SetCombatMovement(false);
                        DoCastVictim(SPELL_HOLY_SMITE);
                    }
                    else
                        SetCombatMovement(true);

                    events.ScheduleEvent(EVENT_HOLY_SMITE, 3200);
                    break;
                case EVENT_SHADOW_WORD_PAIN:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_SHADOW_WORD_PAIN);
                    events.ScheduleEvent(EVENT_SHADOW_WORD_PAIN, 15000);
                    break;
                case EVENT_MIND_CONTROL:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_MIND_CONTROL);
                    events.ScheduleEvent(EVENT_MIND_CONTROL, 25000);
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            if (IsCombatMovementAllowed())
                DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetEntry() == NPC_ARGENT_MONK && !divineShielded && damage >= me->GetHealth())
            {
                divineShielded = true;
                damage = me->GetHealth() - 1;
                DoCast(me,SPELL_DIVINE_SHIELD, true);
                events.Reset();
                events.ScheduleEvent(EVENT_FINAL_MEDITATION, 1000);
            }
        }

    private:
        EventMap events;
        bool divineShielded;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_argent_soldierAI>(creature);
    }
};

class npc_fountain_of_light : public CreatureScript
{
public:
    npc_fountain_of_light() : CreatureScript("npc_fountain_of_light") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), healingDone(0) 
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_DISABLE_MOVE);
        }

        enum
        {
            SPELL_LIGHT_RAIN          = 67196,
            SPELL_LIGHT_RAIN_PROC     = 67197,
            SPELL_LIGHT_RAIN_PROC_H   = 67292
        };

        void InitializeAI() override
        {
            DoCast(SPELL_LIGHT_RAIN);

            if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(DUNGEON_MODE(SPELL_LIGHT_RAIN_PROC, SPELL_LIGHT_RAIN_PROC)))
                limit = spellInfo->Effects[EFFECT_1].BasePoints;
        }

        void HealDone(Unit* /*done_to*/, uint32& addhealth) override
        {
            healingDone += addhealth;

            if (healingDone > limit)
                me->DespawnOrUnsummon();
        }

    private:
        uint32 healingDone;
        uint32 limit;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

class OrientationCheck : public std::unary_function<Unit*, bool>
{
public:
    explicit OrientationCheck(Unit* _caster) : caster(_caster) { }
    bool operator()(WorldObject* object)
    {
        return !object->isInFront(caster, 2.5f) || !object->IsWithinDist(caster, 40.0f);
    }

private:
    Unit* caster;
};

class spell_eadric_radiance : public SpellScriptLoader
{
public:
    spell_eadric_radiance() : SpellScriptLoader("spell_eadric_radiance") { }
    class spell_eadric_radiance_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_eadric_radiance_SpellScript);

        void FilterTargets(WorldObjectList& unitList)
        {
            unitList.remove_if(OrientationCheck(GetCaster()));
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_eadric_radiance_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_eadric_radiance_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_eadric_radiance_SpellScript();
    }
};

class spell_eadric_hammer_of_the_righteous : public SpellScriptLoader
{
public:
    spell_eadric_hammer_of_the_righteous() : SpellScriptLoader("spell_eadric_hammer_of_the_righteous") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        enum
        {
            SPELL_HAMMER_OF_JUSTICE         = 66940,
            SPELL_HAMMER_OF_THE_RIGHTEOUS   = 66904
        };

        void HandleEffect(SpellEffIndex effIndex)
        {
            Player* player = GetHitPlayer();
            Creature* caster = GetCreatureCaster();

            if (!player || !caster)
                return;

            if (!player->HasAura(SPELL_HAMMER_OF_JUSTICE))
            {
                PreventHitDefaultEffect(effIndex);
                caster->CastSpell(player, SPELL_HAMMER_OF_THE_RIGHTEOUS, true);
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

enum Spells
{
    SPELL_MEMORY_ALGALON        = 66715,
    SPELL_MEMORY_ARCHIMONDE     = 66704,
    SPELL_MEMORY_CHROMAGGUS     = 66697,
    SPELL_MEMORY_CYANIGOSA      = 66709,
    SPELL_MEMORY_DELRISSA       = 66706,
    SPELL_MEMORY_ECK            = 66710,
    SPELL_MEMORY_ENTROPIUS      = 66707,
    SPELL_MEMORY_GRUUL          = 66702,
    SPELL_MEMORY_HAKKAR         = 66698,
    SPELL_MEMORY_HEIGAN         = 66712,
    SPELL_MEMORY_HEROD          = 66694,
    SPELL_MEMORY_HOGGER         = 66543,
    SPELL_MEMORY_IGNIS          = 66713,
    SPELL_MEMORY_ILLIDAN        = 66705,
    SPELL_MEMORY_INGVAR         = 66708,
    SPELL_MEMORY_KALITHRESH     = 66700,
    SPELL_MEMORY_LUCIFRON       = 66695,
    SPELL_MEMORY_MALCHEZAAR     = 66701,
    SPELL_MEMORY_MUTANUS        = 66692,
    SPELL_MEMORY_ONYXIA         = 66711,
    SPELL_MEMORY_THUNDERAAN     = 66696,
    SPELL_MEMORY_VANCLEEF       = 66691,
    SPELL_MEMORY_VASHJ          = 66703,
    SPELL_MEMORY_VEKNILASH      = 66699,
    SPELL_MEMORY_VEZAX          = 66714
};

uint32 const memorySpellId[25] =
{
    SPELL_MEMORY_ALGALON,
    SPELL_MEMORY_ARCHIMONDE,
    SPELL_MEMORY_CHROMAGGUS,
    SPELL_MEMORY_CYANIGOSA,
    SPELL_MEMORY_DELRISSA,
    SPELL_MEMORY_ECK,
    SPELL_MEMORY_ENTROPIUS,
    SPELL_MEMORY_GRUUL,
    SPELL_MEMORY_HAKKAR,
    SPELL_MEMORY_HEIGAN,
    SPELL_MEMORY_HEROD,
    SPELL_MEMORY_HOGGER,
    SPELL_MEMORY_IGNIS,
    SPELL_MEMORY_ILLIDAN,
    SPELL_MEMORY_INGVAR,
    SPELL_MEMORY_KALITHRESH,
    SPELL_MEMORY_LUCIFRON,
    SPELL_MEMORY_MALCHEZAAR,
    SPELL_MEMORY_MUTANUS,
    SPELL_MEMORY_ONYXIA,
    SPELL_MEMORY_THUNDERAAN,
    SPELL_MEMORY_VANCLEEF,
    SPELL_MEMORY_VASHJ,
    SPELL_MEMORY_VEKNILASH,
    SPELL_MEMORY_VEZAX
};

// 66545 - Summon Memory
class spell_paletress_summon_memory : public SpellScriptLoader
{
    public:
        spell_paletress_summon_memory() : SpellScriptLoader("spell_paletress_summon_memory") { }

        class spell_paletress_summon_memory_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_paletress_summon_memory_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                targets.clear();
                targets.push_back(target);
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                GetHitUnit()->CastSpell(GetHitUnit(), memorySpellId[urand(0, 24)], true, NULL, NULL, GetCaster()->GetGUID());
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_paletress_summon_memory_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_paletress_summon_memory_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_paletress_summon_memory_SpellScript();
        }
};

void AddSC_boss_argent_challenge()
{
    new boss_eadric();
    new boss_paletress();
    new npc_memory();
    new npc_argent_soldier();
    new npc_fountain_of_light();
    new spell_eadric_radiance();
    new spell_eadric_hammer_of_the_righteous();
    new spell_paletress_summon_memory();
}

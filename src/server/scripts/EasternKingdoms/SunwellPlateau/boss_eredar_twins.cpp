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
#include "sunwell_plateau.h"

enum
{
    YELL_INTRO_SAC_1            = 0,
    YELL_INTRO_SAC_3            = 1,
    YELL_INTRO_SAC_5            = 2,
    YELL_INTRO_SAC_7            = 3,
    YELL_SAC_DEAD               = 4,
    EMOTE_SHADOW_NOVA           = 5,
    YELL_ENRAGE                 = 6,
    YELL_SISTER_ALYTHESS_DEAD   = 7,
    YELL_SAC_KILL               = 8,
    YELL_SHADOW_NOVA            = 9,
    YELL_SAC_CONFLAG            = 10,
    EMOTE_SAC_CONFLAG           = 11,

    YELL_INTRO_ALY_2            = 0,
    YELL_INTRO_ALY_4            = 1,
    YELL_INTRO_ALY_6            = 2,
    YELL_INTRO_ALY_8            = 3,
    EMOTE_CONFLAGRATION         = 4,
    YELL_ALY_KILL               = 5,
    YELL_ALY_DEAD               = 6,
    YELL_SISTER_SACROLASH_DEAD  = 7,
    YELL_CANFLAGRATION          = 8,
    YELL_BERSERK                = 9,
    YELL_ALY_NOVA               = 10,
    EMOTE_ALY_NOVA              = 11,

    //Lady Sacrolash spells
    SPELL_DARK_TOUCHED          = 45347,
    SPELL_SHADOW_BLADES         = 45248, //10 secs
    SPELL_DARK_STRIKE           = 45271,
    SPELL_SHADOW_NOVA           = 45329, //30-35 secs
    SPELL_CONFOUNDING_BLOW      = 45256, //25 secs
    SPELL_FIREFORM              = 45457,

    //Shadow Image spells
    SPELL_SHADOW_FURY           = 45270,
    SPELL_IMAGE_VISUAL          = 45263,

    //Misc spells
    SPELL_ENRAGE                = 46587,
    SPELL_EMPOWER               = 45366,
    SPELL_DARK_FLAME            = 45345,

    //Grand Warlock Alythess spells
    SPELL_PYROGENICS            = 45230, //15secs
    SPELL_FLAME_TOUCHED         = 45348,
    SPELL_CONFLAGRATION         = 45342, //30-35 secs
    SPELL_BLAZE                 = 45235, //on main target every 3 secs
    SPELL_FLAME_SEAR            = 46771,
    SPELL_BLAZE_SUMMON          = 45236, //187366 GO
    SPELL_BLAZE_BURN            = 45246,
    SPELL_SHADOWFORM            = 45455
};

enum eEvents : uint32
{
    EVENT_SHADOW_BLADES     = 1,
    EVENT_SHADOW_NOVA,
    EVENT_CONFOUNDING_BLOW,
    EVENT_SHADOW_IMAGE,
    EVENT_ENRAGE,

    EVENT_PYROGENICS,
    EVENT_FLAME_SEAR,
    EVENT_CONFLAGRATION,
    EVENT_BLAZE,

    EVENT_DIE
};

static const std::pair<uint32, uint32> talkPair[2][4] = 
{
    {
        { YELL_INTRO_SAC_1, 1000 },
        { YELL_INTRO_SAC_3, 3000 },
        { YELL_INTRO_SAC_5, 6000 },
        { YELL_INTRO_SAC_7, 9000 },
    },
    {
        { YELL_INTRO_ALY_2, 2000 },
        { YELL_INTRO_ALY_4, 5000 },
        { YELL_INTRO_ALY_6, 8000 },
        { YELL_INTRO_ALY_8, 12000 },
    }
};

class boss_twin_eredar : public BossAI
{
public:
    boss_twin_eredar(Creature* pCreature) : BossAI(pCreature, DATA_EREDAR_TWINS) { }

    void Reset() override
    {
        _Reset();

        me->AddAura(me->GetEntry() == NPC_LADY_SACROLASH ? SPELL_SHADOWFORM : SPELL_FIREFORM, me);
    }

    void EnterCombat(Unit* who) override
    {
        _EnterCombat();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (damage >= me->GetHealth())
        {
            if (Creature* pOtherBoss = GetOtherBoss())
            {
                if (pOtherBoss->IsAlive())
                {
                    damage = 0;
                    me->SetHealth(1);

                    if (me->HasUnitState(UNIT_STATE_CASTING) || pOtherBoss->HasAura(SPELL_EMPOWER))
                        return;

                    if (boss_twin_eredar* pAI = dynamic_cast<boss_twin_eredar*>(pOtherBoss->AI()))
                        pAI->SetPhaseTwo();

                    events.Reset();
                    me->AttackStop();
                    events.ScheduleEvent(EVENT_DIE, 1500);
                }
            }
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(me->GetEntry() == NPC_LADY_SACROLASH ? YELL_SAC_DEAD : YELL_ALY_DEAD);

        if (Creature* pOtherBoss = GetOtherBoss())
        {
            if (pOtherBoss->IsAlive())
                me->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
            else
            {
                _JustDied();

                if (boss_twin_eredar* pAI = dynamic_cast<boss_twin_eredar*>(pOtherBoss->AI()))
                    pAI->summons.DespawnAll();

                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FLAME_TOUCHED);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DARK_TOUCHED);
            }

        }
    }

    void DoAction(int32 iAction) override
    {
        switch (iAction)
        {
        case NPC_LADY_SACROLASH:
            for (int i = 0; i < 4; ++i)
                me->m_Events.AddEvent(new DelayEventTalkTo(me, talkPair[0][i].first, ObjectGuid::Empty, false), me->m_Events.CalculateTime(talkPair[0][i].second), true, DEFAULT_BASIC_EVENT_ID - (i*32));
            break;
        case NPC_GRAND_WARLOCK_ALYTHESS:
            for (int i = 0; i < 4; ++i)
                me->m_Events.AddEvent(new DelayEventTalkTo(me, talkPair[1][i].first, ObjectGuid::Empty, false), me->m_Events.CalculateTime(talkPair[1][i].second), true, DEFAULT_BASIC_EVENT_ID - (i * 32));
            break;
        }
    }

protected:

    Creature* GetOtherBoss() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(me->GetEntry() == NPC_LADY_SACROLASH ? NPC_GRAND_WARLOCK_ALYTHESS : NPC_LADY_SACROLASH)); }
    void SetPhaseTwo()
    {
        me->SetFullHealth();

        if (me->GetEntry() == NPC_LADY_SACROLASH)
        {
            Talk(YELL_SISTER_ALYTHESS_DEAD);
            events.ScheduleEvent(EVENT_CONFLAGRATION, 5000 + rand32() % 20000);
        }
        else
        {
            Talk(YELL_SISTER_SACROLASH_DEAD);
            events.ScheduleEvent(EVENT_SHADOW_NOVA, 5000 + rand32() % 20000);
        }

        DoCast(me, SPELL_EMPOWER, true);
    }

    void HandleTouchedSpells(Unit* target, uint32 TouchedType)
    {
        switch (TouchedType)
        {
        case SPELL_FLAME_TOUCHED:
            if (!target->HasAura(SPELL_DARK_FLAME))
            {
                if (target->HasAura(SPELL_DARK_TOUCHED))
                {
                    target->RemoveAurasDueToSpell(SPELL_DARK_TOUCHED);
                    target->CastSpell(target, SPELL_DARK_FLAME, true);
                }
                else
                    target->CastSpell(target, SPELL_FLAME_TOUCHED, true);
            }
            break;
        case SPELL_DARK_TOUCHED:
            if (!target->HasAura(SPELL_DARK_FLAME))
            {
                if (target->HasAura(SPELL_FLAME_TOUCHED))
                {
                    target->RemoveAurasDueToSpell(SPELL_FLAME_TOUCHED);
                    target->CastSpell(target, SPELL_DARK_FLAME, true);
                }
                else
                    target->CastSpell(target, SPELL_DARK_TOUCHED, true);
            }
            break;
        }
    }

    void CastShadowNova(Unit* pTarget)
    {
        ASSERT(pTarget);

        Talk(me->GetEntry() == NPC_LADY_SACROLASH ? EMOTE_SHADOW_NOVA : EMOTE_ALY_NOVA, pTarget);
        Talk(me->GetEntry() == NPC_LADY_SACROLASH ? YELL_SHADOW_NOVA : YELL_ALY_NOVA);

        DoCast(pTarget, SPELL_SHADOW_NOVA);
    }

    void CastConflagration(Unit* pTarget)
    {
        ASSERT(pTarget);

        Talk(me->GetEntry() == NPC_LADY_SACROLASH ? EMOTE_SAC_CONFLAG : EMOTE_CONFLAGRATION, pTarget);
        Talk(me->GetEntry() == NPC_LADY_SACROLASH ? YELL_SAC_CONFLAG : YELL_CANFLAGRATION);

        DoCast(pTarget, SPELL_CONFLAGRATION);
    }

    void DoShadowNova()
    {
        events.ScheduleEvent(EVENT_SHADOW_NOVA, 25000 + rand32() % 8000);

        Unit* pTarget = NULL;

        if (me->GetEntry() == NPC_LADY_SACROLASH)
        {
            if (Creature* pOther = GetOtherBoss())
            {
                if (pOther->IsAIEnabled())
                    pTarget = pOther->AI()->SelectTarget(SELECT_TARGET_TOPAGGRO, 2);

                if (pTarget)
                {
                    CastShadowNova(pTarget);
                    return;
                }
            }
        }

        if (pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0))
                CastShadowNova(pTarget);
    }

    void DoConflagration()
    {
        events.ScheduleEvent(EVENT_CONFLAGRATION, 25000 + rand32() % 8000);

        Unit* pTarget = NULL;

        if (me->GetEntry() == NPC_GRAND_WARLOCK_ALYTHESS)
        {
            if (Creature* pOther = GetOtherBoss())
            {
                if (pOther->IsAIEnabled())
                    pTarget = pOther->AI()->SelectTarget(SELECT_TARGET_TOPAGGRO, 2);

                if (pTarget)
                {
                    CastConflagration(pTarget);
                    return;
                }
            }
        }

        if (pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0))
                CastConflagration(pTarget);
    }

};

class boss_sacrolash : public CreatureScript
{
    public:
        boss_sacrolash() : CreatureScript("boss_sacrolash") { }

        struct boss_sacrolashAI : public boss_twin_eredar
        {
            boss_sacrolashAI(Creature* creature) : boss_twin_eredar(creature)
            {
            }

            void ScheduleTasks()
            {
                events.ScheduleEvent(EVENT_SHADOW_BLADES, 10000);
                events.ScheduleEvent(EVENT_SHADOW_NOVA, 20000 + rand32() % 20000);
                events.ScheduleEvent(EVENT_CONFOUNDING_BLOW, 10000 + rand32() % 5000);
                events.ScheduleEvent(EVENT_SHADOW_IMAGE, 20000);
                events.ScheduleEvent(EVENT_ENRAGE, 6 * MINUTE*IN_MILLISECONDS);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                if (rand32() % 4 == 0)
                    Talk(YELL_SAC_KILL);
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_SHADOW_BLADES:
                    case SPELL_SHADOW_NOVA:
                    case SPELL_CONFOUNDING_BLOW:
                    case SPELL_SHADOW_FURY:
                        HandleTouchedSpells(target, SPELL_DARK_TOUCHED);
                        break;
                    case SPELL_CONFLAGRATION:
                        HandleTouchedSpells(target, SPELL_FLAME_TOUCHED);
                        break;
                }
            }

            void HandleTouchedSpells(Unit* target, uint32 TouchedType)
            {
                switch (TouchedType)
                {
                    case SPELL_FLAME_TOUCHED:
                        if (!target->HasAura(SPELL_DARK_FLAME))
                        {
                            if (target->HasAura(SPELL_DARK_TOUCHED))
                            {
                                target->RemoveAurasDueToSpell(SPELL_DARK_TOUCHED);
                                target->CastSpell(target, SPELL_DARK_FLAME, true);
                            } else target->CastSpell(target, SPELL_FLAME_TOUCHED, true);
                        }
                        break;
                    case SPELL_DARK_TOUCHED:
                        if (!target->HasAura(SPELL_DARK_FLAME))
                        {
                            if (target->HasAura(SPELL_FLAME_TOUCHED))
                            {
                                target->RemoveAurasDueToSpell(SPELL_FLAME_TOUCHED);
                                target->CastSpell(target, SPELL_DARK_FLAME, true);
                            } else target->CastSpell(target, SPELL_DARK_TOUCHED, true);
                        }
                        break;
                }
            }

            void DoMeleeAttackIfReady() override
            {
                if (Unit* pVictim = me->GetVictim())
                {
                    if (me->isAttackReady() && !me->IsNonMeleeSpellCasted(false))
                    {
                        //If we are within range melee the target
                        if (me->IsWithinMeleeRange(pVictim))
                        {
                            HandleTouchedSpells(pVictim, SPELL_DARK_TOUCHED);
                            me->AttackerStateUpdate(pVictim);
                            me->resetAttackTimer();
                        }
                    }
                }
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                case EVENT_SHADOW_NOVA:
                    DoShadowNova();
                    break;
                case EVENT_CONFLAGRATION:
                    DoConflagration();
                    break;
                case EVENT_CONFOUNDING_BLOW:
                    DoCastVictim(SPELL_CONFOUNDING_BLOW);
                    events.ScheduleEvent(EVENT_CONFOUNDING_BLOW, 25000 + rand32() % 8000);
                    break;
                case EVENT_SHADOW_BLADES:
                    DoCast(SPELL_SHADOW_BLADES);
                    events.ScheduleEvent(EVENT_SHADOW_BLADES, 6000 + rand32() % 3000);
                    break;
                case EVENT_SHADOW_IMAGE:
                    for (uint8 i = 0; i < 3; ++i)
                    {
                        Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0);
                        Creature* temp = DoSpawnCreature(NPC_SHADOW_IMAGE, 0, 0, 0, 0, TEMPSUMMON_TIMED_DESPAWN, 10000);
                        if (temp && target)
                        {
                            temp->AddThreat(target, 100000.0f);

                            if (temp->IsAIEnabled())
                                temp->AI()->AttackStart(target);
                        }
                    }
                    events.ScheduleEvent(EVENT_SHADOW_IMAGE, 12000 + rand32() % 6000);
                    break;
                case EVENT_ENRAGE:
                    Talk(YELL_ENRAGE);
                    DoCast(me, SPELL_ENRAGE, true);
                    break;
                case EVENT_DIE:
                    me->setDeathState(JUST_DIED);
                    JustDied(me);
                    break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<boss_sacrolashAI>(creature);
        };
};

class boss_alythess : public CreatureScript
{
    public:
        boss_alythess() : CreatureScript("boss_alythess") { }

        struct boss_alythessAI : public boss_twin_eredar
        {
            boss_alythessAI(Creature* creature) : boss_twin_eredar(creature) {}

            bool CanBlaze(Unit* pVictim) const
            {
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_BLAZE);

                if (me->GetDistance(*pVictim) > spellInfo->GetMaxRange(true) ||
                    me->GetDistance(*pVictim) < spellInfo->GetMinRange(true) ||
                    !me->IsWithinLOSInMap(pVictim))
                    return false;

                return true;
            }

            void HandleBlaze(Unit* pVictim)
            {
                if (!CanBlaze(pVictim))
                {
                    if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                    {
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                        me->GetMotionMaster()->MoveChase(pVictim);
                    }

                    events.ScheduleEvent(EVENT_BLAZE, 500);
                }
                else
                {
                    me->StopMoving();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    DoCast(pVictim, SPELL_BLAZE);
                    events.ScheduleEvent(EVENT_BLAZE, 3000);
                }
            }

            void ScheduleTasks() override
            {
                events.ScheduleEvent(EVENT_BLAZE, 500);
                events.ScheduleEvent(EVENT_PYROGENICS, 100);
                events.ScheduleEvent(EVENT_CONFLAGRATION, 20000 + rand32() % 20000);
                events.ScheduleEvent(EVENT_FLAME_SEAR, 10000);
                events.ScheduleEvent(EVENT_ENRAGE, 6 * MINUTE*IN_MILLISECONDS);
            }

            void AttackStart(Unit* pWho) override
            {
                AttackStartNoMove(pWho);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                if (rand32() % 4 == 0)
                    Talk(YELL_ALY_KILL);
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_BLAZE:
                        target->CastSpell(target, SPELL_BLAZE_SUMMON, true);
                        break;
                    case SPELL_CONFLAGRATION:
                    case SPELL_FLAME_SEAR:
                        HandleTouchedSpells(target, SPELL_FLAME_TOUCHED);
                        break;
                    case SPELL_SHADOW_NOVA:
                        HandleTouchedSpells(target, SPELL_DARK_TOUCHED);
                        break;
                }
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                case EVENT_SHADOW_NOVA:
                    DoShadowNova();
                    break;
                case EVENT_CONFLAGRATION:
                    DoConflagration();
                    break;
                case EVENT_FLAME_SEAR:
                    DoCast(SPELL_FLAME_SEAR);
                    events.ScheduleEvent(EVENT_FLAME_SEAR, 10000 + rand32() % 8000);
                    break;
                case EVENT_BLAZE:
                    if (me->GetVictim())
                        HandleBlaze(me->GetVictim());
                    else
                        events.ScheduleEvent(EVENT_BLAZE, 500);
                    break;
                case EVENT_PYROGENICS:
                    DoCast(SPELL_PYROGENICS);
                    events.ScheduleEvent(EVENT_PYROGENICS, 15000);
                    break;
                case EVENT_ENRAGE:
                    Talk(YELL_ENRAGE);
                    break;
                case EVENT_DIE:
                    me->setDeathState(JUST_DIED);
                    JustDied(me);
                    break;
                }
            }

            void DoMeleeAttackIfReady() override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<boss_alythessAI>(creature);
        };
};

class npc_shadow_image : public CreatureScript
{
    public:
        npc_shadow_image() : CreatureScript("npc_shadow_image") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_shadow_imageAI(creature);
        };

        struct npc_shadow_imageAI : public ScriptedAI
        {
            npc_shadow_imageAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                ShadowfuryTimer = 5000 + (rand32() % 15000);
                DarkstrikeTimer = 3000;
                KillTimer = 15000;
            }

            uint32 ShadowfuryTimer;
            uint32 KillTimer;
            uint32 DarkstrikeTimer;

            void Reset() override
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                Initialize();
            }

            void EnterCombat(Unit* /*who*/) override { }

            void SpellHitTarget(Unit* target, const SpellInfo* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_SHADOW_FURY:
                    case SPELL_DARK_STRIKE:
                        if (!target->HasAura(SPELL_DARK_FLAME))
                        {
                            if (target->HasAura(SPELL_FLAME_TOUCHED))
                            {
                                target->RemoveAurasDueToSpell(SPELL_FLAME_TOUCHED);
                                target->CastSpell(target, SPELL_DARK_FLAME, true);
                            } else target->CastSpell(target, SPELL_DARK_TOUCHED, true);
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!me->HasAura(SPELL_IMAGE_VISUAL))
                    DoCast(me, SPELL_IMAGE_VISUAL);

                if (KillTimer <= diff)
                {
                    me->DisappearAndDie();
                    return;
                }
                else
                    KillTimer -= diff;

                if (!UpdateVictim())
                    return;

                if (ShadowfuryTimer <= diff)
                {
                    DoCast(me, SPELL_SHADOW_FURY);
                    ShadowfuryTimer = 10000;
                }
                else 
                    ShadowfuryTimer -= diff;

                if (DarkstrikeTimer <= diff)
                {
                    if (!me->IsNonMeleeSpellCasted(false))
                    {
                        //If we are within range melee the target
                        if (me->IsWithinMeleeRange(me->GetVictim()))
                            DoCastVictim(SPELL_DARK_STRIKE);
                    }
                    DarkstrikeTimer = 3000;
                }
                else
                    DarkstrikeTimer -= diff;
            }
        };
};

class at_eredartwins_intro : public AreaTriggerScript
{
public:
    at_eredartwins_intro() : AreaTriggerScript("at_eredartwins_intro") {}

    bool OnTrigger(Player* pPlayer, AreaTriggerEntry const*)
    {
        if (pPlayer->IsGameMaster())
            return false;

        if (InstanceScript* instance = pPlayer->GetInstanceScript())
        {
            if (instance->GetData(DATA_EREDAR_TWINS_INTRO) == DONE)
                return true;

            if (Creature* pCreature = ObjectAccessor::GetCreature(*pPlayer, instance->GetGuidData(NPC_LADY_SACROLASH)))
                if (pCreature->IsAIEnabled())
                {
                    pCreature->AI()->DoAction(NPC_LADY_SACROLASH);
                    instance->SetData(DATA_EREDAR_TWINS_INTRO, DONE);
                }

            if (Creature* pCreature = ObjectAccessor::GetCreature(*pPlayer, instance->GetGuidData(NPC_GRAND_WARLOCK_ALYTHESS)))
                if (pCreature->IsAIEnabled())
                    pCreature->AI()->DoAction(NPC_GRAND_WARLOCK_ALYTHESS);
        }
        return true;
    }
};

void AddSC_boss_eredar_twins()
{
    new boss_sacrolash();
    new boss_alythess();
    new npc_shadow_image();

    new at_eredartwins_intro();
}

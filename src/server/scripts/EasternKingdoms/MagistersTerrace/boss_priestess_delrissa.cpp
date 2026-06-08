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

#include "ScriptedCreature.h"
#include "magisters_terrace.h"

uint8 teamDeath[4] = { 1, 2, 3, 5 };

uint8 playerDeath[5] = { 5, 6, 7, 8, 9 };

Position const spawnLocations[4] =
{
    { 123.770f, 17.6007f, -19.921f, 5.074f },
    { 131.731f, 15.0827f, -19.921f, 4.128f},
    { 121.563f, 15.6213f, -19.921f, 5.370f},
    { 129.988f, 17.2355f, -19.921f, 4.389f},
};

#define MAX_TEAM_NUMBER 4

class boss_priestess_delrissa : public CreatureScript
{
public:
    boss_priestess_delrissa() : CreatureScript("boss_priestess_delrissa") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_priestess_delrissaAI>(creature);
    }

    struct boss_priestess_delrissaAI : public BossAI
    {
        boss_priestess_delrissaAI(Creature* creature) : BossAI(creature, DATA_DELRISSA)
        {
            playerDeathCount = 0;
        }

        enum Spells
        {
            SAY_AGGRO                       = 0,
            SAY_DEATH                       = 10,

            SPELL_DISPEL_MAGIC              = 27609,
            SPELL_FLASH_HEAL                = 17843,
            SPELL_SW_PAIN_NORMAL            = 14032,
            SPELL_SW_PAIN_HEROIC            = 15654,
            SPELL_SHIELD                    = 36052,
            SPELL_RENEW_NORMAL              = 44174,
            SPELL_RENEW_HEROIC              = 46192,
            SPELL_PSYCHIC_SCREAM            = 8122,
            SPELL_MEDALLION_OF_IMMUNITY     = 46227,

            EVENT_FLASH_HEAL                = 1,
            EVENT_RENEW,
            EVENT_POWER_WORD_SHIELD,
            EVENT_SHADOW_WORD_PAIN,
            EVENT_DISPEL_MAGIC,
            EVENT_PSYCHIC_SCREAM,
            EVENT_MEDALLION,
            EVENT_CHECK_POSITION
        };

        GuidVector companionGUID;
        uint8 playerDeathCount;
        uint8 teamDeathCount;

        void Reset() override
        {
            playerDeathCount = 0;
            teamDeathCount = 0;
            ResetOrSpawnTeam();
            _Reset();
        }

        void EnterCombat(Unit* who) override
        {
            Talk(SAY_AGGRO);
            me->CallForHelp(20.0f);
            _EnterCombat();

            events.ScheduleEvent(EVENT_FLASH_HEAL, 15000);
            events.ScheduleEvent(EVENT_RENEW, 10000);
            events.ScheduleEvent(EVENT_POWER_WORD_SHIELD, 2000);
            events.ScheduleEvent(EVENT_SHADOW_WORD_PAIN, 5000);
            events.ScheduleEvent(EVENT_DISPEL_MAGIC, 7500);
            events.ScheduleEvent(EVENT_PSYCHIC_SCREAM, 15000);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_MEDALLION, 20000);
            events.ScheduleEvent(EVENT_CHECK_POSITION, 5000);
        }

        void ResetOrSpawnTeam()
        {
            if (!me->IsAlive())
                return;

            if (companionGUID.empty())
            {
                std::list<uint32> addEntriesList =
                {
                    24557,  // Kagani Nightstrike
                    24558,  // Elris Duskhallow
                    24554,  // Eramas Brightblaze
                    24561,  // Yazzaj
                    24559,  // Warlord Salaris
                    24555,  // Garaxxas
                    24553,  // Apoko
                    24556,  // Zelfan
                };

                Trinity::Containers::RandomResizeList(addEntriesList, MAX_TEAM_NUMBER);

                uint8 i = 0;
                for (auto entry : addEntriesList)
                    if (Creature* add = me->SummonCreature(entry, spawnLocations[i++], TEMPSUMMON_DEAD_DESPAWN))
                    {
                        add->SetHomePosition(add->GetPosition());
                        companionGUID.push_back(add->GetGUID());
                    }

                return;
            }

            for (auto& guid : companionGUID)
                if (Creature* add = ObjectAccessor::GetCreature(*me, guid))
                {
                    if (add->isDead())
                    {
                        add->Respawn();
                        add->NearTeleportTo(add->GetHomePosition());
                    }
                    else
                        add->AI()->EnterEvadeMode();
                }
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() != TYPEID_PLAYER)
                return;

            Talk(playerDeath[playerDeathCount]);

            if (playerDeathCount < 4)
                ++playerDeathCount;
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            if (teamDeathCount == MAX_TEAM_NUMBER)
            {
                me->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
                events.Reset();
                return;
            }

            _JustDied();
        }

        void JustSummoned(Creature*) override { }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            Talk(teamDeath[teamDeathCount]);

            if (++teamDeathCount == MAX_TEAM_NUMBER && me->isDead())
            {
                _JustDied();
                me->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
            }
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_FLASH_HEAL:
                    DoCast(DoSelectLowestHpFriendly(40.0f), SPELL_FLASH_HEAL);
                    events.ScheduleEvent(EVENT_FLASH_HEAL, 15000);
                    break;
                case EVENT_RENEW:
                    DoCast(DoSelectLowestHpFriendly(40.0f), IsHeroic() ? SPELL_RENEW_HEROIC : SPELL_RENEW_NORMAL);
                    events.ScheduleEvent(EVENT_RENEW, 5000);
                    break;
                case EVENT_POWER_WORD_SHIELD:
                    DoCast(DoSelectLowestHpFriendly(40.0f), SPELL_SHIELD);
                    events.ScheduleEvent(EVENT_POWER_WORD_SHIELD, 7500);
                    break;
                case EVENT_DISPEL_MAGIC:
                    DoCast(urand(0, 1) ? SelectTarget(SELECT_TARGET_RANDOM) : DoSelectLowestHpFriendly(40.0f), SPELL_DISPEL_MAGIC);
                    events.ScheduleEvent(EVENT_DISPEL_MAGIC, 12000);
                    break;
                case EVENT_SHADOW_WORD_PAIN:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), IsHeroic() ? SPELL_SW_PAIN_HEROIC : SPELL_SW_PAIN_NORMAL);
                    events.ScheduleEvent(EVENT_SHADOW_WORD_PAIN, 10000);
                    break;
                case EVENT_PSYCHIC_SCREAM:
                    DoCast(SPELL_PSYCHIC_SCREAM);
                    events.ScheduleEvent(EVENT_PSYCHIC_SCREAM, urand(20000, 25000));
                    break;
                case EVENT_MEDALLION:
                    if (me->HasAuraType(SPELL_AURA_MOD_CONFUSE) || me->HasAuraType(SPELL_AURA_MOD_FEAR) || me->HasAuraType(SPELL_AURA_MOD_STUN)
                        || me->HasAuraType(SPELL_AURA_MOD_ROOT) || me->HasAuraType(SPELL_AURA_TRANSFORM))
                    {
                        DoCast(me, SPELL_MEDALLION_OF_IMMUNITY);
                        events.ScheduleEvent(SPELL_MEDALLION_OF_IMMUNITY, 20000);
                    }
                    else
                        events.ScheduleEvent(SPELL_MEDALLION_OF_IMMUNITY, 3000);
                    break;
                case EVENT_CHECK_POSITION:
                    if (me->GetPositionZ() > me->GetHomePosition().GetPositionZ() + 10.0f)
                    {
                        EnterEvadeMode();
                        return;
                    }
                    events.ScheduleEvent(EVENT_CHECK_POSITION, 5000);
                    break;
            }
        }
    };
};

struct DelrissaCompanionAI : public ScriptedAI
{
    DelrissaCompanionAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        Init();
    }

    void Init()
    {
        resetThreatTimer = urand(5000, 20000);
        medallionTimer = 20000;
        usedPotion = false;
    }

    InstanceScript* instance;
    EventMap events;

    uint32 resetThreatTimer;
    uint32 medallionTimer;

    bool usedPotion;

    enum Misc
    {
        SPELL_HEALING_POTION               = 15503,
        SPELL_MEDALLION_OF_IMMUNITY        = 46227
    };

    void Reset() override
    {
        _Reset();
    }

    void _Reset()
    {
        events.Reset();
        Init();
        instance->SetData(DATA_DELRISSA, FAIL);
    }

    void _EnterCombat()
    {
        me->CallForHelp(20.0f);
    }

    void KilledUnit(Unit* victim) override
    {
        if (Creature* Delrissa = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DELRISSA)))
            Delrissa->AI()->KilledUnit(victim);
    }

    virtual void ExecuteEvent(uint32 eventId) { }
    virtual void DoMeleeAttackIfReady() { }
    
    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            return;
        }

        if (!usedPotion && HealthBelowPct(25))
        {
            DoCast(me, SPELL_HEALING_POTION);
            usedPotion = true;
        }

        if (resetThreatTimer <= diff)
        {
            DoResetThreat();
            resetThreatTimer = urand(5000, 20000);
            return;
        }
        else
            resetThreatTimer -= diff;

        if (IsHeroic() && medallionTimer <= diff)
        {
            if (me->HasAuraType(SPELL_AURA_MOD_CONFUSE) || me->HasAuraType(SPELL_AURA_MOD_FEAR) || me->HasAuraType(SPELL_AURA_MOD_STUN)
                || me->HasAuraType(SPELL_AURA_MOD_ROOT) || me->HasAuraType(SPELL_AURA_TRANSFORM))
            {
                DoCast(me, SPELL_MEDALLION_OF_IMMUNITY, true);
                medallionTimer = 20000;
            }
            else
                medallionTimer = 3000;
        }
        else
            medallionTimer -= diff;

        DoMeleeAttackIfReady();
    }
};



class boss_kagani_nightstrike : public CreatureScript
{
public:
    boss_kagani_nightstrike() : CreatureScript("boss_kagani_nightstrike") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_kagani_nightstrikeAI>(creature);
    }

    struct boss_kagani_nightstrikeAI : public DelrissaCompanionAI
    {
        boss_kagani_nightstrikeAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum RogueSpells
        {
            SPELL_CRIPPLING_POISON  = 44289,
            SPELL_KIDNEY_SHOT       = 27615,
            SPELL_GOUGE             = 12540,
            SPELL_KICK              = 27613,
            SPELL_VANISH            = 44290,
            SPELL_BACKSTAB          = 15657,
            SPELL_EVISCERATE        = 27611,

            EVENT_CRIPPLING_POISON  = 1,
            EVENT_KIDNEY_SHOT,
            EVENT_GOUGE,
            EVENT_KICK,
            EVENT_VANISH,
            EVENT_BACKSTAB,
            EVENT_EVISCERATE
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CRIPPLING_POISON, 2000);
            events.ScheduleEvent(EVENT_GOUGE, 5500);
            events.ScheduleEvent(EVENT_KICK, 7000);
            events.ScheduleEvent(EVENT_VANISH, 2000);
            events.ScheduleEvent(EVENT_EVISCERATE, 6000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            if (me->HasAura(1784)) // Stealth
                return;

            switch (eventId)
            {
                case EVENT_CRIPPLING_POISON:
                    DoCastVictim(SPELL_CRIPPLING_POISON);
                    events.ScheduleEvent(EVENT_CRIPPLING_POISON, urand(7000, 10000));
                    break;
                case EVENT_GOUGE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f), SPELL_GOUGE);
                    events.ScheduleEvent(EVENT_GOUGE, 5500);
                    break;
                case EVENT_KICK:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f), SPELL_KICK);
                    events.ScheduleEvent(EVENT_KICK, 7000);
                    break;
                case EVENT_VANISH:
                    {
                        DoCast(SPELL_VANISH);
                        Unit* target = SelectTarget(SELECT_TARGET_RANDOM);
                        DoResetThreat();
                        if (target)
                            me->AddThreat(target, 1000.0f);
                        events.ScheduleEvent(EVENT_VANISH, 30000);
                        break;
                    }
                case EVENT_KIDNEY_SHOT:
                    DoCastVictim(SPELL_KIDNEY_SHOT);
                    break;
                case EVENT_EVISCERATE:
                    DoCastVictim(SPELL_EVISCERATE);
                    events.ScheduleEvent(EVENT_EVISCERATE, 4000);
                    break;
            }
        }

        void DoMeleeAttackIfReady()
        {
            if (!me->isAttackReady() || me->IsNonMeleeSpellCasted(false))
                return;

            if (!me->IsWithinMeleeRange(me->GetVictim()))
                return;

            if (me->HasAura(1784)) // Stealth
            {
                DoCastVictim(SPELL_BACKSTAB, true);
                events.ScheduleEvent(EVENT_KIDNEY_SHOT, 2000);
                return;
            }

            me->AttackerStateUpdate(me->GetVictim());
            me->setAttackTimer(BASE_ATTACK, 2000);
            me->resetAttackTimer();
        }
    };
};

class boss_ellris_duskhallow : public CreatureScript
{
public:
    boss_ellris_duskhallow() : CreatureScript("boss_ellris_duskhallow") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_ellris_duskhallowAI>(creature);
    }

    struct boss_ellris_duskhallowAI : public DelrissaCompanionAI
    {
        boss_ellris_duskhallowAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum WarlockSpells
        {
            SPELL_IMMOLATE              = 44267,
            SPELL_SHADOW_BOLT           = 12471,
            SPELL_SEED_OF_CORRUPTION    = 44141,
            SPELL_CURSE_OF_AGONY        = 14875,
            SPELL_FEAR                  = 38595,
            SPELL_DEATH_COIL            = 47541,
            SPELL_SUMMON_IMP            = 44163,

            EVENT_IMMOLATE              = 1,
            EVENT_SHADOW_BOLT,
            EVENT_SEED_OF_CORRUPTION,
            EVENT_CURSE_OF_AGONY,
            EVENT_FEAR,
            EVENT_DEATH_COIL
        };

        void Reset() override
        {
            DoCast(SPELL_SUMMON_IMP);
            _Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_IMMOLATE, 6000);
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 3000);
            events.ScheduleEvent(EVENT_SEED_OF_CORRUPTION, 1000);
            events.ScheduleEvent(EVENT_CURSE_OF_AGONY, 0);
            events.ScheduleEvent(EVENT_FEAR, 10000);
            events.ScheduleEvent(EVENT_DEATH_COIL, 20000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_IMMOLATE:
                    DoCastVictim(SPELL_IMMOLATE);
                    events.ScheduleEvent(EVENT_IMMOLATE, 10000);
                    break;
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 5000);
                    break;
                case EVENT_SEED_OF_CORRUPTION:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_SEED_OF_CORRUPTION);
                    events.ScheduleEvent(EVENT_SEED_OF_CORRUPTION, 10000);
                    break;
                case EVENT_CURSE_OF_AGONY:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_CURSE_OF_AGONY);
                    events.ScheduleEvent(EVENT_CURSE_OF_AGONY, 13000);
                    break;
                case EVENT_FEAR:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_FEAR);
                    events.ScheduleEvent(EVENT_FEAR, 10000);
                    break;
                case EVENT_DEATH_COIL:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_DEATH_COIL, true);
                    events.ScheduleEvent(EVENT_DEATH_COIL, 20000);
                    break;
            }
        }
    };
};

class boss_eramas_brightblaze : public CreatureScript
{
public:
    boss_eramas_brightblaze() : CreatureScript("boss_eramas_brightblaze") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_eramas_brightblazeAI>(creature);
    }

    struct boss_eramas_brightblazeAI : public DelrissaCompanionAI
    {
        boss_eramas_brightblazeAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum Monk
        {
            SPELL_KNOCKDOWN                 = 11428,
            SPELL_SNAP_KICK                 = 46182,
            SPELL_FISTS_OF_ARCANE_FURY      = 44120,

            EVENT_KNOCKDOWN                 = 1,
            EVENT_SNAP_KICK,
            EVENT_FISTS_OF_ARCANE_FURY
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_KNOCKDOWN, 6000);
            events.ScheduleEvent(EVENT_SNAP_KICK, 4500);
            events.ScheduleEvent(EVENT_FISTS_OF_ARCANE_FURY, urand(10000, 15000));

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_KNOCKDOWN:
                    DoCastVictim(SPELL_KNOCKDOWN);
                    events.ScheduleEvent(EVENT_KNOCKDOWN, 6000);
                    break;
                case EVENT_SNAP_KICK:
                    DoCastVictim(SPELL_SNAP_KICK);
                    events.ScheduleEvent(EVENT_SNAP_KICK, 4500);
                case EVENT_FISTS_OF_ARCANE_FURY:
                    DoCast(SPELL_FISTS_OF_ARCANE_FURY);
                    events.ScheduleEvent(EVENT_FISTS_OF_ARCANE_FURY, urand(15000, 20000));
            }
        }
    };
};

class boss_yazzai : public CreatureScript
{
public:
    boss_yazzai() : CreatureScript("boss_yazzai") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_yazzaiAI>(creature);
    }

    struct boss_yazzaiAI : public DelrissaCompanionAI
    {
        boss_yazzaiAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum MageSpells
        {
            SPELL_POLYMORPH             = 13323,
            SPELL_ICE_BLOCK             = 27619,
            SPELL_BLIZZARD              = 44178,
            SPELL_ICE_LANCE             = 46194,
            SPELL_CONE_OF_COLD          = 38384,
            SPELL_FROSTBOLT             = 15043,
            SPELL_BLINK                 = 14514,
            SPELL_FROST_NOVA            = 44177,

            EVENT_POLYMORPH             = 1,
            EVENT_BLIZZARD,
            EVENT_ICE_LANCE,
            EVENT_CONE_OF_COLD,
            EVENT_FROSTBOLT,
            EVENT_FROST_NOVA,
            EVENT_BLINK
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_POLYMORPH, 1000);
            events.ScheduleEvent(EVENT_BLIZZARD, 8000);
            events.ScheduleEvent(EVENT_BLIZZARD, 12000);
            events.ScheduleEvent(EVENT_CONE_OF_COLD, 10000);
            events.ScheduleEvent(EVENT_FROSTBOLT, 3000);
            events.ScheduleEvent(EVENT_FROST_NOVA, 15000);
            events.ScheduleEvent(EVENT_BLINK, 8000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_POLYMORPH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_POLYMORPH);
                    events.ScheduleEvent(EVENT_POLYMORPH, 20000);
                    break;
                case EVENT_BLIZZARD:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_BLIZZARD);
                    events.ScheduleEvent(EVENT_BLIZZARD, 10000);
                    break;
                case EVENT_ICE_LANCE:
                    DoCastVictim(SPELL_ICE_LANCE);
                    events.ScheduleEvent(EVENT_ICE_LANCE, 12000);
                    break;
                case EVENT_CONE_OF_COLD:
                    if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 10.0f))
                        if (me->isInFront(target))
                            DoCast(SPELL_CONE_OF_COLD);
                    events.ScheduleEvent(EVENT_CONE_OF_COLD, 10000);
                    break;
                case EVENT_FROSTBOLT:
                    DoCastVictim(SPELL_FROSTBOLT);
                    events.ScheduleEvent(EVENT_FROSTBOLT, 8000);
                    break;
                case EVENT_FROST_NOVA:
                    if (SelectTarget(SELECT_TARGET_NEAREST, 0, 10.0f))
                        DoCast(SPELL_FROST_NOVA);
                    events.ScheduleEvent(EVENT_FROST_NOVA, 8000);
                    events.ScheduleEvent(EVENT_BLINK, 1000);
                    break;
                case EVENT_BLINK:
                    if (SelectTarget(SELECT_TARGET_NEAREST, 0, 5.0f))
                        DoCast(SPELL_BLINK);
                    break;
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!iceBlocked && me->HealthBelowPctDamaged(35, damage))
            {
                DoCast(me, SPELL_ICE_BLOCK);
                iceBlocked = true;
            }
        }

        bool iceBlocked;
    };
};

class boss_warlord_salaris : public CreatureScript
{
public:
    boss_warlord_salaris() : CreatureScript("boss_warlord_salaris") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_warlord_salarisAI>(creature);
    }

    struct boss_warlord_salarisAI : public DelrissaCompanionAI
    {
        boss_warlord_salarisAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum WarriorSpells
        {
            SPELL_INTERCEPT_STUN        = 27577,
            SPELL_DISARM                = 27581,
            SPELL_PIERCING_HOWL         = 23600,
            SPELL_FRIGHTENING_SHOUT     = 19134,
            SPELL_HAMSTRING             = 27584,
            SPELL_BATTLE_SHOUT          = 27578,
            SPELL_MORTAL_STRIKE         = 44268,

            EVENT_INTERCEPT             = 1,
            EVENT_DISARM,
            EVENT_PIERCING_HOWL,
            EVENT_FRIGHTENING_SHOUT,
            EVENT_HAMSTRING,
            EVENT_BATTLE_SHOUT,
            EVENT_MORTAL_STRIKE
        };

        void EnterCombat(Unit* /*who*/) override
        {
            DoCast(me, SPELL_BATTLE_SHOUT);

            events.ScheduleEvent(EVENT_INTERCEPT, 500);
            events.ScheduleEvent(EVENT_DISARM, 6000);
            events.ScheduleEvent(EVENT_PIERCING_HOWL, 10000);
            events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 18000);
            events.ScheduleEvent(EVENT_HAMSTRING, 4500);
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, 8000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_INTERCEPT:
                    if (!SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f))
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, -5.0f), SPELL_INTERCEPT_STUN);
                    events.ScheduleEvent(EVENT_INTERCEPT, 10000);
                    break;
                case EVENT_DISARM:
                    DoCastVictim(SPELL_DISARM);
                    events.ScheduleEvent(EVENT_DISARM, 10000);
                    break;
                case EVENT_HAMSTRING:
                    DoCastVictim(SPELL_HAMSTRING);
                    events.ScheduleEvent(EVENT_HAMSTRING, 5000);
                    break;
                case EVENT_MORTAL_STRIKE:
                    DoCastVictim(SPELL_MORTAL_STRIKE);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, 5000);
                case EVENT_PIERCING_HOWL:
                    DoCast(SPELL_PIERCING_HOWL);
                    events.ScheduleEvent(EVENT_PIERCING_HOWL, 10000);
                    break;
                case EVENT_FRIGHTENING_SHOUT:
                    DoCast(SPELL_FRIGHTENING_SHOUT);
                    events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 18000);
                    break;
            }
        }
    };
};

class boss_garaxxas : public CreatureScript
{
public:
    boss_garaxxas() : CreatureScript("boss_garaxxas") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_garaxxasAI>(creature);
    }

    struct boss_garaxxasAI : public DelrissaCompanionAI
    {
        boss_garaxxasAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum HunterSpells
        {
            SPELL_AIMED_SHOT            = 44271,
            SPELL_SHOOT                 = 15620,
            SPELL_CONCUSSIVE_SHOT       = 27634,
            SPELL_MULTI_SHOT            = 31942,
            SPELL_WING_CLIP             = 44286,
            SPELL_FREEZING_TRAP         = 44136,

            EVENT_AIMED_SHOT            = 1,
            EVENT_SHOOT,
            EVENT_CONCUSSIVE_SHOT,
            EVENT_MULTI_SHOT,
            EVENT_WING_CLIP,
            EVENT_FREEZING_TRAP,

            NPC_SLIVER                  = 24552
        };

        void Reset() override
        {
            _Reset();

            SetCombatMovement(false);

            if (silverGuid && ObjectAccessor::GetCreature(*me, silverGuid))
                return;

            if (Creature* silver = DoSummon(NPC_SLIVER, me->GetNearPosition(PET_FOLLOW_DIST, PET_FOLLOW_ANGLE)))
                silverGuid = silver->GetGUID();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_AIMED_SHOT, 6000);
            events.ScheduleEvent(EVENT_SHOOT, 100);
            events.ScheduleEvent(EVENT_CONCUSSIVE_SHOT, 8000);
            events.ScheduleEvent(EVENT_MULTI_SHOT, 10000);
            events.ScheduleEvent(EVENT_FREEZING_TRAP, 15000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_AIMED_SHOT:
                    DoCastVictim(SPELL_AIMED_SHOT);
                    events.ScheduleEvent(EVENT_AIMED_SHOT, 6000);
                    break;
                case EVENT_SHOOT:
                    DoCastVictim(SPELL_SHOOT);
                    events.ScheduleEvent(EVENT_SHOOT, 2500);
                    break;
                case EVENT_CONCUSSIVE_SHOT:
                    DoCastVictim(SPELL_CONCUSSIVE_SHOT);
                    events.ScheduleEvent(EVENT_CONCUSSIVE_SHOT, 8000);
                    break;
                case EVENT_MULTI_SHOT:
                    DoCastVictim(SPELL_MULTI_SHOT);
                    events.ScheduleEvent(EVENT_MULTI_SHOT, 10000);
                    break;
                case EVENT_FREEZING_TRAP:
                    DoCast(SPELL_FREEZING_TRAP);
                    events.ScheduleEvent(EVENT_FREEZING_TRAP, 15000);
                    break;
                case EVENT_WING_CLIP:
                    wingClipCD = false;
                    events.ScheduleEvent(EVENT_WING_CLIP, 8000);
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            DelrissaCompanionAI::UpdateAI(diff);

            if (!me->GetVictim())
                return;

            if (me->IsWithinDistInMap(me->GetVictim(), 5.0f))
            {
                if (!wingClipCD)
                {
                    wingClipCD = true;
                    DoCastVictim(SPELL_WING_CLIP);
                    me->AttackStop();
                    me->GetMotionMaster()->MoveSplinePoint(me->GetRandomNearPosition(20.0f), 0.0f, false);
                    events.DelayEvents(me->GetSplineDuration() + 250);
                    events.RescheduleEvent(EVENT_FREEZING_TRAP, me->GetSplineDuration() / 3);
                }
            }
        }

        ObjectGuid silverGuid;
        bool wingClipCD;
    };
};

class boss_apoko : public CreatureScript
{
public:
    boss_apoko() : CreatureScript("boss_apoko") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_apokoAI>(creature);
    }

    struct boss_apokoAI : public DelrissaCompanionAI
    {
        boss_apokoAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum Apoko
        {
            SPELL_WINDFURY_TOTEM            = 27621,
            SPELL_WAR_STOMP                 = 46026,
            SPELL_PURGE                     = 27626,
            SPELL_LESSER_HEALING_WAVE       = 44256,
            SPELL_FROST_SHOCK               = 21401,
            SPELL_FIRE_NOVA_TOTEM           = 44257,
            SPELL_EARTHBIND_TOTEM           = 15786,

            EVENT_SUMMON_TOTEM              = 1,
            EVENT_WAR_STOMP,
            EVENT_PURGE,
            EVENT_LESSER_HEALING_WAVE,
            EVENT_FROST_SHOCK,
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_SUMMON_TOTEM, 2000);
            events.ScheduleEvent(EVENT_WAR_STOMP, 10000);
            events.ScheduleEvent(EVENT_PURGE, 8000);
            events.ScheduleEvent(EVENT_LESSER_HEALING_WAVE, 5000);
            events.ScheduleEvent(EVENT_FROST_SHOCK, 7000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_SUMMON_TOTEM:
                    DoCast(me, RAND(SPELL_WINDFURY_TOTEM, SPELL_FIRE_NOVA_TOTEM, SPELL_EARTHBIND_TOTEM));
                    events.ScheduleEvent(EVENT_SUMMON_TOTEM, 10000);
                    break;
                case EVENT_WAR_STOMP:
                    if (SelectTarget(SELECT_TARGET_NEAREST, 0, 8.0f))
                        DoCast(SPELL_WAR_STOMP);
                    events.ScheduleEvent(EVENT_WAR_STOMP, 10000);
                    break;
                case EVENT_PURGE:
                    DoCastVictim(SPELL_PURGE);
                    events.ScheduleEvent(EVENT_PURGE, 15000);
                    break;
                case EVENT_FROST_SHOCK:
                    DoCastVictim(SPELL_FROST_SHOCK);
                    events.ScheduleEvent(EVENT_FROST_SHOCK, 7000);
                    break;
                case EVENT_LESSER_HEALING_WAVE:
                    DoCast(DoSelectLowestHpFriendly(40.0f), SPELL_LESSER_HEALING_WAVE);
                    events.ScheduleEvent(EVENT_LESSER_HEALING_WAVE, 15000);
                    break;
            }
        }
    };
};

class boss_zelfan : public CreatureScript
{
public:
    boss_zelfan() : CreatureScript("boss_zelfan") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_zelfanAI>(creature);
    }

    struct boss_zelfanAI : public DelrissaCompanionAI
    {
        boss_zelfanAI(Creature* creature) : DelrissaCompanionAI(creature) { }

        enum EngineerSpells
        {
            SPELL_GOBLIN_DRAGON_GUN         = 44272,
            SPELL_ROCKET_LAUNCH             = 44137,
            SPELL_RECOMBOBULATE             = 44274,
            SPELL_HIGH_EXPLOSIVE_SHEEP      = 44276,
            SPELL_FEL_IRON_BOMB             = 46024,
            SPELL_SHEEP_EXPLOSION           = 44279,

            EVENT_GOBLIN_DRAGON_GUN         = 1,
            EVENT_ROCKET_LAUNCH,
            EVENT_RECOMBOBULATE,
            EVENT_HIGH_EXPLOSIVE_SHEEP,
            EVENT_FEL_IRON_BOMB,
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_GOBLIN_DRAGON_GUN, 20000);
            events.ScheduleEvent(EVENT_ROCKET_LAUNCH, 7000);
            events.ScheduleEvent(EVENT_RECOMBOBULATE, 8000);
            events.ScheduleEvent(EVENT_HIGH_EXPLOSIVE_SHEEP, 10000);
            events.ScheduleEvent(EVENT_FEL_IRON_BOMB, 15000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_GOBLIN_DRAGON_GUN:
                    DoCastVictim(SPELL_GOBLIN_DRAGON_GUN);
                    events.ScheduleEvent(EVENT_GOBLIN_DRAGON_GUN, 10000);
                    break;
                case EVENT_ROCKET_LAUNCH:
                    DoCastVictim(SPELL_ROCKET_LAUNCH);
                    events.ScheduleEvent(EVENT_ROCKET_LAUNCH, 9000);
                    break;
                case EVENT_RECOMBOBULATE:
                    {
                        std::list<Creature*> friendlyList = DoFindFriendlyCC(30.0f);
                        if (!friendlyList.empty())
                            DoCast(Trinity::Containers::SelectRandomContainerElement(friendlyList), SPELL_RECOMBOBULATE);
                        events.ScheduleEvent(EVENT_RECOMBOBULATE, 8000);
                        break;
                    }
                case EVENT_HIGH_EXPLOSIVE_SHEEP:
                    DoCast(SPELL_HIGH_EXPLOSIVE_SHEEP);
                    events.ScheduleEvent(EVENT_HIGH_EXPLOSIVE_SHEEP, 50000);
                    break;
                case EVENT_FEL_IRON_BOMB:
                    DoCastVictim(SPELL_FEL_IRON_BOMB);
                    events.ScheduleEvent(EVENT_FEL_IRON_BOMB, 15000);
                    break;
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            if (summoned->GetEntry() != 24715)  // Explosive Sheep
                return;

            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
            {
                summoned->GetMotionMaster()->MoveSplinePoint(target->GetPosition(), 0.0f, false);
                summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_SHEEP_EXPLOSION, target->GetGUID()), summoned->m_Events.CalculateTime(summoned->GetSplineDuration()));
            }

            summoned->DespawnOrUnsummon(25000);
        }
    };
};

void AddSC_boss_priestess_delrissa()
{
    new boss_priestess_delrissa();
    new boss_kagani_nightstrike();
    new boss_ellris_duskhallow();
    new boss_eramas_brightblaze();
    new boss_yazzai();
    new boss_warlord_salaris();
    new boss_garaxxas();
    new boss_apoko();
    new boss_zelfan();
}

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

/* ScriptData
SDName: Arcatraz
SD%Complete: 60
SDComment: Warden Mellichar, event controller for Skyriss event. Millhouse Manastorm. @todo make better combatAI for Millhouse.
SDCategory: Tempest Keep, The Arcatraz
EndScriptData */

/* ContentData
npc_millhouse_manastorm
npc_warden_mellichar
npc_zerekethvoidzone
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "arcatraz.h"

/*#####
# npc_millhouse_manastorm
#####*/

enum MillhouseSays
{
    SAY_INTRO_1                = 0,
    SAY_INTRO_2                = 1,
    SAY_WATER                  = 2,
    SAY_BUFFS                  = 3,
    SAY_DRINK                  = 4,
    SAY_READY                  = 5,
    SAY_KILL                   = 6,
    SAY_PYRO                   = 7,
    SAY_ICEBLOCK               = 8,
    SAY_LOWHP                  = 9,
    SAY_DEATH                  = 10,
    SAY_COMPLETE               = 11,
};

enum MillhouseSpells
{
    SPELL_CONJURE_WATER        = 36879,
    SPELL_ARCANE_INTELLECT     = 36880,
    SPELL_ICE_ARMOR            = 36881,
    SPELL_ARCANE_MISSILES      = 33833,
    SPELL_CONE_OF_COLD         = 12611,
    SPELL_FIRE_BLAST           = 36339,
    SPELL_FIREBALL             = 37111,
    SPELL_FROSTBOLT            = 36279,
    SPELL_PYROBLAST            = 36277,
};

class npc_millhouse_manastorm : public CreatureScript
{
    public:
        npc_millhouse_manastorm() : CreatureScript("npc_millhouse_manastorm") { }

        struct npc_millhouse_manastormAI : public ScriptedAI
        {
            npc_millhouse_manastormAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
                instance = creature->GetInstanceScript();
            }

            void Initialize()
            {
                EventProgress_Timer = 2000;
                LowHp = false;
                Init = false;
                Phase = 1;

                Pyroblast_Timer = 1000;
                Fireball_Timer = 2500;
            }

            InstanceScript* instance;

            uint32 EventProgress_Timer;
            uint32 Phase;
            bool Init;
            bool LowHp;

            uint32 Pyroblast_Timer;
            uint32 Fireball_Timer;

            void FollowPlayer()
            {
                std::list<Player*> m_players;
                GetPlayerListInGrid(m_players, me, 100.f);

                m_players.remove_if([this](Player* pPlayer) -> bool
                {
                    return !pPlayer->IsAlive();
                });

                if (!m_players.empty())
                    if (Player* pTarget = Trinity::Containers::SelectRandomContainerElement(m_players))
                        me->GetMotionMaster()->MoveFollow(pTarget, 6.f, 0.f);
            }

            void Reset() override
            {
                Initialize();

                if (instance->GetData(DATA_WARDEN_2) == DONE)
                    Init = true;

                if (instance->GetBossState(DATA_HARBINGER_SKYRISS) == DONE)
                    Talk(SAY_COMPLETE);
            }

            void EnterEvadeMode() override
            {

            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_DEATH);

                /*for questId 10886 (heroic mode only)
                if (instance->GetBossState(DATA_HARBINGER_SKYRISS) != DONE)
                ->FailQuest();*/
            }

            bool CanBolt(Unit* victim) const
            {
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_FIREBALL);
                int32 mana = me->GetPower(POWER_MANA);

                if (me->GetDistance(*victim) > spellInfo->GetMaxRange(true) ||
                    me->GetDistance(*victim) < spellInfo->GetMinRange(true) ||
                    !me->IsWithinLOSInMap(victim) ||
                    mana < spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask()))
                    return false;

                return true;
            }

            void HandleLightningBolt(Unit* victim)
            {
                if (!CanBolt(victim))
                {
                    if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                    {
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                        me->GetMotionMaster()->MoveChase(victim);
                    }

                    Fireball_Timer = 500;
                }
                else
                {
                    me->StopMoving();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    DoCast(victim, RAND(SPELL_FIREBALL, SPELL_FROSTBOLT));
                    Fireball_Timer = 2200;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!Init)
                {
                    if (EventProgress_Timer <= diff)
                    {
                        if (Phase < 8)
                        {
                            switch (Phase)
                            {
                            case 1:
                                Talk(SAY_INTRO_1);
                                EventProgress_Timer = 18000;
                                break;
                            case 2:
                                Talk(SAY_INTRO_2);
                                EventProgress_Timer = 18000;
                                break;
                            case 3:
                                Talk(SAY_WATER);
                                DoCast(me, SPELL_CONJURE_WATER);
                                EventProgress_Timer = 7000;
                                break;
                            case 4:
                                Talk(SAY_BUFFS);
                                DoCast(me, SPELL_ICE_ARMOR);
                                EventProgress_Timer = 7000;
                                break;
                            case 5:
                                Talk(SAY_DRINK);
                                DoCast(me, SPELL_ARCANE_INTELLECT);
                                EventProgress_Timer = 7000;
                                break;
                            case 6:
                                Talk(SAY_READY);
                                EventProgress_Timer = 6000;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                                FollowPlayer();
                                break;
                            case 7:
                                instance->SetData(DATA_WARDEN_2, DONE);
                                Init = true;

                                break;
                            }
                            ++Phase;
                        }
                    }
                    else
                        EventProgress_Timer -= diff;
                }

                if (!UpdateVictim())
                    return;
                if (!LowHp && HealthBelowPct(20))
                {
                    Talk(SAY_LOWHP);
                    LowHp = true;
                    DoCast(me, 36911, true);
                }

                if (Pyroblast_Timer <= diff)
                {
                    if (me->IsNonMeleeSpellCasted(false))
                        return;

                    Talk(SAY_PYRO);

                    DoCastVictim(SPELL_PYROBLAST);
                    Pyroblast_Timer = 40000;
                }
                else
                    Pyroblast_Timer -=diff;

                if (Fireball_Timer <= diff)
                {
                    if (me->GetVictim())
                        HandleLightningBolt(me->GetVictim());
                    else
                        Fireball_Timer = 500;
                }
                else
                    Fireball_Timer -=diff;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetArcatrazAI<npc_millhouse_manastormAI>(creature);
        }
};
/*#####
# npc_warden_mellichar
#####*/

enum WardenSays
{
    YELL_INTRO1         = 0,
    YELL_INTRO2         = 1,
    YELL_RELEASE1       = 2,
    YELL_RELEASE2A      = 3,
    YELL_RELEASE2B      = 4,
    YELL_RELEASE3       = 5,
    YELL_RELEASE4       = 6,
    YELL_WELCOME        = 7,
};

enum WardenUnits
{
    //phase 2(acid mobs)
    ENTRY_TRICKSTER    = 20905,
    ENTRY_PH_HUNTER    = 20906,
    //phase 3
    ENTRY_MILLHOUSE    = 20977,
    //phase 4(acid mobs)
    ENTRY_AKKIRIS      = 20908,
    ENTRY_SULFURON     = 20909,
    //phase 5(acid mobs)
    ENTRY_TW_DRAK      = 20910,
    ENTRY_BL_DRAK      = 20911,
    //phase 6
    ENTRY_SKYRISS      = 20912,
};

enum WardenSpells
{
    //TARGET_SCRIPT
    SPELL_TARGET_ALPHA  = 36856,
    SPELL_TARGET_BETA   = 36854,
    SPELL_TARGET_DELTA  = 36857,
    SPELL_TARGET_GAMMA  = 36858,
    SPELL_TARGET_OMEGA  = 36852,
    SPELL_BUBBLE_VISUAL = 36849,
};

class npc_warden_mellichar : public CreatureScript
{
    public:
        npc_warden_mellichar() : CreatureScript("npc_warden_mellichar") { }

        struct npc_warden_mellicharAI : public ScriptedAI
        {
            npc_warden_mellicharAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
                instance = creature->GetInstanceScript();
            }

            void Initialize()
            {
                IsRunning = false;
                CanSpawn = false;

                EventProgress_Timer = 22000;
                Phase = 1;
            }

            InstanceScript* instance;

            bool IsRunning;
            bool CanSpawn;

            uint32 EventProgress_Timer;
            uint32 Phase;

            ObjectGuid milhouseGuid;

            void Reset() override
            {
                Initialize();

                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                DoCast(me, SPELL_TARGET_OMEGA);

                instance->SetBossState(DATA_HARBINGER_SKYRISS, NOT_STARTED);

                milhouseGuid.Clear();
            }

            void AttackStart(Unit* /*who*/) override { }

            void MoveInLineOfSight(Unit* who) override
            {
                if (IsRunning)
                    return;

                if (!me->GetVictim() && me->canCreatureAttack(who))
                {
                    if (!me->CanFly() && me->GetDistanceZ(who) > CREATURE_Z_ATTACK_RANGE)
                        return;
                    if (who->GetTypeId() != TYPEID_PLAYER)
                        return;

                    float attackRadius = me->GetAttackDistance(who)/10;
                    if (me->IsWithinDistInMap(who, attackRadius) && me->IsWithinLOSInMap(who))
                        EnterCombat(who);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(YELL_INTRO1);
                DoCast(me, SPELL_BUBBLE_VISUAL);

                instance->SetBossState(DATA_HARBINGER_SKYRISS, IN_PROGRESS);
                instance->HandleGameObject(instance->GetGuidData(DATA_WARDENS_SHIELD), false);
                IsRunning = true;
            }

            void JustSummoned(Creature* summon) override
            {
                if (summon->GetEntry() != ENTRY_MILLHOUSE)
                    DoZoneInCombat(summon);
                else if (Creature* pCreature = GetMillhouse())
                {
                    if (pCreature->AI())
                        pCreature->AI()->AttackStart(summon);
                }
            }

            bool CanProgress()
            {
                if (Phase == 7 && instance->GetData(DATA_WARDEN_4) == DONE)
                    return true;
                if (Phase == 6 && instance->GetData(DATA_WARDEN_3) == DONE)
                    return true;
                if (Phase == 5 && instance->GetData(DATA_WARDEN_2) == DONE)
                    return true;
                if (Phase == 4)
                    return true;
                if (Phase == 3 && instance->GetData(DATA_WARDEN_1) == DONE)
                    return true;
                if (Phase == 2 && instance->GetBossState(DATA_HARBINGER_SKYRISS) == IN_PROGRESS)
                    return true;
                if (Phase == 1 && instance->GetBossState(DATA_HARBINGER_SKYRISS) == IN_PROGRESS)
                    return true;

                return false;
            }

            Creature* GetMillhouse() const
            {
                return ObjectAccessor::GetCreature(*me, milhouseGuid);
            }

            void DoPrepareForPhase()
            {
                me->InterruptNonMeleeSpells(true);
                me->RemoveAurasByType(SPELL_AURA_DUMMY);

                switch (Phase)
                {
                    case 2:
                        DoCast(me, SPELL_TARGET_ALPHA);
                        instance->SetData(DATA_WARDEN_1, IN_PROGRESS);
                        instance->HandleGameObject(instance->GetGuidData(DATA_WARDENS_SHIELD), false);
                        break;
                    case 3:
                        DoCast(me, SPELL_TARGET_BETA);
                        instance->SetData(DATA_WARDEN_2, IN_PROGRESS);
                        break;
                    case 5:
                        DoCast(me, SPELL_TARGET_DELTA);
                        instance->SetData(DATA_WARDEN_3, IN_PROGRESS);
                        break;
                    case 6:
                        DoCast(me, SPELL_TARGET_GAMMA);
                        instance->SetData(DATA_WARDEN_4, IN_PROGRESS);
                        break;
                    case 7:
                        instance->SetData(DATA_WARDEN_5, IN_PROGRESS);
                        break;
                }
                CanSpawn = true;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!IsRunning)
                    return;

                if (EventProgress_Timer <= diff)
                {
                    if (instance->GetBossState(DATA_HARBINGER_SKYRISS) == FAIL)
                    {
                        Reset();
                        return;
                    }

                    if (CanSpawn)
                    {
                        //continue beam omega pod, unless we are about to summon skyriss
                        if (Phase != 7)
                            DoCast(me, SPELL_TARGET_OMEGA);

                        switch (Phase)
                        {
                        case 2:
                            switch (urand(0, 1))
                            {
                            case 0:
                                me->SummonCreature(ENTRY_TRICKSTER, 478.326f, -148.505f, 42.56f, 3.19f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                                break;
                            case 1:
                                me->SummonCreature(ENTRY_PH_HUNTER, 478.326f, -148.505f, 42.56f, 3.19f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                                break;
                            }
                            break;
                        case 3:
                            if (Creature* pCreature = me->SummonCreature(ENTRY_MILLHOUSE, 413.292f, -148.378f, 42.56f, 6.27f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000))
                                milhouseGuid = pCreature->GetGUID();
                            break;
                        case 4:
                            Talk(YELL_RELEASE2B);
                            break;
                        case 5:
                            switch (urand(0, 1))
                            {
                            case 0:
                                me->SummonCreature(ENTRY_AKKIRIS, 420.179f, -174.396f, 42.58f, 0.02f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                                break;
                            case 1:
                                me->SummonCreature(ENTRY_SULFURON, 420.179f, -174.396f, 42.58f, 0.02f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                                break;
                            }
                            break;
                        case 6:
                            switch (urand(0, 1))
                            {
                            case 0:
                                me->SummonCreature(ENTRY_TW_DRAK, 471.795f, -174.58f, 42.58f, 3.06f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                                break;
                            case 1:
                                me->SummonCreature(ENTRY_BL_DRAK, 471.795f, -174.58f, 42.58f, 3.06f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                                break;
                            }
                            break;
                        case 7:
                            me->SummonCreature(ENTRY_SKYRISS, 445.763f, -191.639f, 44.64f, 1.60f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 600000);
                            Talk(YELL_WELCOME);
                            break;
                        }
                        CanSpawn = false;
                        ++Phase;
                    }
                    if (CanProgress())
                    {
                        switch (Phase)
                        {
                        case 1:
                            Talk(YELL_INTRO2);
                            EventProgress_Timer = 10000;
                            ++Phase;
                            break;
                        case 2:
                            Talk(YELL_RELEASE1);
                            DoPrepareForPhase();
                            EventProgress_Timer = 7000;
                            break;
                        case 3:
                            Talk(YELL_RELEASE2A);
                            DoPrepareForPhase();
                            EventProgress_Timer = 10000;
                            break;
                        case 4:
                            DoPrepareForPhase();
                            EventProgress_Timer = 15000;
                            break;
                        case 5:
                            Talk(YELL_RELEASE3);
                            DoPrepareForPhase();
                            EventProgress_Timer = 15000;
                            break;
                        case 6:
                            Talk(YELL_RELEASE4);
                            DoPrepareForPhase();
                            EventProgress_Timer = 15000;
                            break;
                        case 7:
                            DoPrepareForPhase();
                            EventProgress_Timer = 15000;
                            break;
                        }
                    }
                }
                else
                    EventProgress_Timer -= diff;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetArcatrazAI<npc_warden_mellicharAI>(creature);
        }
};

/*#####
# npc_zerekethvoidzone (this script probably not needed in future -> `creature_template_addon`.`auras`='36120 0')
#####*/

enum ZerekethSpell
{
    SPELL_VOID_ZONE_DAMAGE = 36120,
};

class npc_zerekethvoidzone : public CreatureScript
{
    public:

        npc_zerekethvoidzone() : CreatureScript("npc_zerekethvoidzone")
        {
        }
        struct npc_zerekethvoidzoneAI : public ScriptedAI
        {
            npc_zerekethvoidzoneAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                me->setFaction(16);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
                me->SetReactState(REACT_PASSIVE);

                DoCast(me, SPELL_VOID_ZONE_DAMAGE);
            }

            void EnterCombat(Unit* /*who*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_zerekethvoidzoneAI(creature);
        }
};

class WarderAI : public ScriptedAI
{
public:
    WarderAI(Creature* pCreature) : ScriptedAI(pCreature) {}

    EventMap m_mEvents;

    virtual void CallWarderCastSpell(uint32 m_spell, Unit* pTarget) { }
    virtual bool WarderOccupied() const { return false; }

protected:
    enum eSpells : uint32
    {
        SPELL_ARCANE_SHOT       = 38807,
        SPELL_ARCANE_SHOT_C     = 38808,
        SPELL_IMPROVED_WING_CLIP= 35963,
        SPELL_SHOOT             = 22907,
        SPELL_IMMOLATE          = 38806,
        SPELL_INFECTED_BLOOD    = 38812,
        SPELL_INFECTIOUS_POISON = 38811
    };

    enum eEvents : uint32
    {
        EVENT_IMMOLATE          = 1,
        EVENT_INFECTED_BLOOD
    };
};

class npc_arcatraz_warder : public CreatureScript
{
    enum eEvents : uint32
    {
        EVENT_SHOOT_TARGET      = 1,
        EVENT_SHOOT,
        EVENT_ARC_SHOT,
        EVENT_WING_CLIP
    };
public:
    npc_arcatraz_warder() : CreatureScript("npc_arcatraz_warder") {}

    class ai_impl : public WarderAI
    {
    public:
        ai_impl(Creature* pCreature) : WarderAI(pCreature)
        {
            SetCombatMovement(false);
        }

        EventMap nCEvents;
        uint32 m_warderOccupiedTimer;

        void Reset() override
        {
            m_mEvents.Reset();
            nCEvents.Reset();

            nCEvents.ScheduleEvent(EVENT_SHOOT_TARGET, 2000 + rand() % 6000);
        }

        void EnterCombat(Unit* /*pWho*/) override
        {
            m_mEvents.ScheduleEvent(EVENT_SHOOT, 500);
            m_mEvents.ScheduleEvent(EVENT_ARC_SHOT, 3000 + rand() % 6000);
        }

        bool WarderOccupied() const override
        {
            return m_warderOccupiedTimer > 0;
        }

        void CallWarderCastSpell(uint32 m_spell, Unit* pTarget) override
        {
            me->CastSpell(pTarget, m_spell);
            m_warderOccupiedTimer = 5000;
        }

        bool CanShoot(Unit* victim) const
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_SHOOT);
            int32 mana = me->GetPower(POWER_MANA);

            if (me->GetDistance(*victim) > 50 ||
                me->GetDistance(*victim) < 5 ||
                !me->IsWithinLOSInMap(victim) ||
                mana < spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask()))
                return false;

            return true;
        }

        void HandleShoot(Unit* victim)
        {
            if (!CanShoot(victim))
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->MoveChase(victim);
                }

                m_mEvents.ScheduleEvent(EVENT_SHOOT, 500);
            }
            else
            {
                me->StopMoving();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                DoCast(victim, SPELL_SHOOT);
                m_mEvents.ScheduleEvent(EVENT_SHOOT, 2000);
            }
        }

        void UpdateAI(uint32 uiDiff)
        {
            if (m_warderOccupiedTimer)
            {
                if (m_warderOccupiedTimer <= uiDiff)
                    m_warderOccupiedTimer = 0;
                else
                    m_warderOccupiedTimer -= uiDiff;
            }

            if (!me->IsInCombat())
            {
                nCEvents.Update(uiDiff);

                switch (nCEvents.ExecuteEvent())
                {
                case EVENT_SHOOT_TARGET:
                    DoCast(36327);
                    nCEvents.ScheduleEvent(EVENT_SHOOT_TARGET, 3000 + rand() % 3000);
                    break;
                }
            }
            else
            {
                if (UpdateVictim())
                {
                    m_mEvents.Update(uiDiff);

                    if (uint32 eventId = m_mEvents.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                        case EVENT_SHOOT:
                            if (me->GetVictim())
                                HandleShoot(me->GetVictim());
                            else
                                m_mEvents.ScheduleEvent(EVENT_SHOOT, 200);
                            break;
                        case EVENT_ARC_SHOT:
                            DoCastVictim(urand(0, 1) ? SPELL_ARCANE_SHOT : SPELL_ARCANE_SHOT_C, true);
                            break;
                        case EVENT_WING_CLIP:
                            DoCastVictim(SPELL_IMPROVED_WING_CLIP);
                            m_mEvents.ScheduleEvent(EVENT_WING_CLIP, 12000 + rand() % 8000);
                            break;
                        }
                    }

                    if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                        DoMeleeAttackIfReady();
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

class npc_arcatraz_defender : public CreatureScript
{
public:
    npc_arcatraz_defender() : CreatureScript("npc_arcatraz_defender") {}

    class ai_impl : public WarderAI
    {
    public:
        ai_impl(Creature* pCreature) : WarderAI(pCreature), eventsScheduled(false) {}

        bool eventsScheduled;

        void Reset() override
        {
            if (!eventsScheduled)
            {
                eventsScheduled = true;
                m_mEvents.ScheduleEvent(EVENT_IMMOLATE, 5000 + rand() % 2000);
                m_mEvents.ScheduleEvent(EVENT_INFECTED_BLOOD, 2000 + rand() % 2000);
                m_mEvents.ScheduleEvent(3, 1000 + rand() % 6000);
            }

            me->SetFullHealth();
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (attacker->GetTypeId() != TYPEID_PLAYER)
            {
                if (HealthBelowPct(42))
                    damage = 0;
                else
                    damage /= 4;
            }
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (victim->GetTypeId() != TYPEID_PLAYER)
                damage *= 3;
        }

        void CallWarderIfPossible(Unit* pTarget)
        {
            std::list<Creature*> m_warders;
            GetCreatureListWithEntryInGrid(m_warders, me, 20859, 60.f);

            m_warders.remove_if([this](Creature* pCreature) -> bool
            {
                if (pCreature->AI())
                    if (WarderAI* wAI = CAST_AI(WarderAI, pCreature->AI()))
                        return wAI->WarderOccupied();
                return true;
            });

            if (!m_warders.empty())
                if (Creature* pWarder = Trinity::Containers::SelectRandomContainerElement(m_warders))
                    CAST_AI(WarderAI, pWarder->AI())->CallWarderCastSpell(!urand(0, 3) ? RAND(SPELL_ARCANE_SHOT, SPELL_ARCANE_SHOT_C) : SPELL_SHOOT, pTarget);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            m_mEvents.Update(uiDiff);

            if (uint32 eventId = m_mEvents.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_IMMOLATE:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                        DoCast(pTarget, SPELL_IMMOLATE);
                    m_mEvents.ScheduleEvent(EVENT_IMMOLATE, 7000 + rand() % 5000);
                    break;
                case EVENT_INFECTED_BLOOD:
                    DoCastVictim(SPELL_INFECTIOUS_POISON);
                    m_mEvents.ScheduleEvent(EVENT_INFECTED_BLOOD, 4000 + rand() % 4000);
                    break;
                case 3:
                    if (me->GetVictim())   
                        CallWarderIfPossible(me->GetVictim());
                    m_mEvents.ScheduleEvent(3, 2000 + rand() % 4000);
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

class npc_arcatraz_corpse : public CreatureScript
{
public:
    npc_arcatraz_corpse() : CreatureScript("npc_arcatraz_corpse") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), bursted(false) {}

        bool bursted;

        void Reset() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            DoZoneInCombat(pSummoned);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            damage = 0;
        }

        void MoveInLineOfSight(Unit* pWho) override
        {
            if (me->IsHostileTo(pWho) && pWho->GetExactDist(me) < 26.f)
                AttackStart(pWho);
        }

        void EnterCombat(Unit* /*pWho*/) override
        {
            if (bursted)
                return;

            bursted = true;
            DoCast(me, 36593, true);
            me->DespawnOrUnsummon(500);
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

class npc_arcatraz_sentinel : public CreatureScript
{
public:
    npc_arcatraz_sentinel() : CreatureScript("npc_arcatraz_sentinel") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), m_bExploding(false), m_init(false) {}

        bool m_bExploding;
        bool m_init;

        EventMap events;

        void Reset() override
        {
            if (!m_init)
            {
                me->AddAura(31261, me);
                m_init = true;
            }

            me->SetFullHealth();
            me->AddAura(38828, me);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);

            m_bExploding = false;
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth())
            {
                if (attacker->GetGUID() == me->GetGUID())
                    me->Kill(me);
                else
                {
                    me->SetHealth(1);
                    damage = 0;
                }
            }

            if (!m_bExploding && HealthBelowPct(10))
            {
                m_bExploding = true;
                DoCast(me, 38830, true);
            }
        }

        void JustDied(Unit* /*pKiller*/) override
        {
            if (Creature* pCreature = me->SummonCreature(21761, *me, TEMPSUMMON_TIMED_DESPAWN, 30000))
            {
                pCreature->RemoveAllAurasOnEvade();
                pCreature->AddAura(38828, pCreature);
            }
        }

        void EnterCombat(Unit* /*pWho*/) override
        {
            me->SetHealth(me->CountPctFromMaxHealth(37 + rand() % 8));
            me->RemoveAura(31261);
            me->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_TAPPED);
            
            events.ScheduleEvent(1, 6000 + rand() % 4000);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(uiDiff);

            switch (events.ExecuteEvent())
            {
            case 1:
                DoResetThreat();
                events.ScheduleEvent(1, 7000 + rand() % 5000);
                break;
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

class spell_infectious_poison : public SpellScriptLoader
{
public:
    spell_infectious_poison() : SpellScriptLoader("spell_infectious_poison") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex /*effIdx*/)
        {
            Unit* pUnit = GetHitUnit();
            Unit* pCaster = GetCaster();

            if (pCaster && pUnit)
            {
                pUnit->CastSpell(pUnit, 38812, true, 0, 0, pCaster->GetGUID());
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_explode_arcatraz : public SpellScriptLoader
{
public:
    spell_explode_arcatraz() : SpellScriptLoader("spell_explode_arcatraz") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnRemove(AuraEffect const* /*AurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pOwner = GetUnitOwner())
                pOwner->CastSpell(pOwner, 38831, true);
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::HandleOnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

void AddSC_arcatraz()
{
    new npc_millhouse_manastorm();
    new npc_warden_mellichar();
    new npc_zerekethvoidzone();
    new npc_arcatraz_defender();
    new npc_arcatraz_warder();
    new npc_arcatraz_corpse();
    new npc_arcatraz_sentinel();

    new spell_infectious_poison();
    new spell_explode_arcatraz();
}

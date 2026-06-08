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
#include "blackwing_lair.h"

enum
{
    ACTION_SUMMON_CONSTRUCTS    = -1,
};

Position const DrakonidSP[2] =
{
    { -7591.151855f, -1204.051880f, 476.800476f, 3.0f },
    { -7514.598633f, -1150.448853f, 476.796570f, 3.0f },
};

Position const NefarianSP = { -7348.849f, -1495.134f, 552.5152f, 2.11796f };

class boss_victor_nefarius : public CreatureScript
{
    public:
        boss_victor_nefarius() : CreatureScript("boss_victor_nefarius") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        class BonesEvent : public BasicEvent
        {
            public:
                BonesEvent(Creature* creature)
                    : BasicEvent()
                    , me(creature)
                { }

                bool Execute(uint64 /*eventTime*/, uint32 /*diff*/)
                {
                    if (me->IsSummon())
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            summoner->SummonGameObject(179804, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation() + M_PI, 0, 0, 0, 0, 0);

                    me->DespawnOrUnsummon();
                    return true;
                }

            private:
                Creature* me;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_NEFARIAN) { }

            enum
            {
                EVENT_SPAWN_ADD             = 1,
                EVENT_SHADOW_BOLT           = 2,
                EVENT_FEAR                  = 3,
                EVENT_MIND_CONTROL          = 4,
                EVENT_TELEPORT              = 5,
                EVENT_SHADOWBOLT_VOLLEY     = 6,

                SPELL_SHADOWBOLT            = 22677,
                SPELL_SHADOWBOLT_VOLLEY     = 22665,
                SPELL_SHADOW_COMMAND        = 22667,
                SPELL_FEAR                  = 22678,
                SPELL_SHADOWBLINK           = 22664,

                SPELL_NEFARIANS_BARRIER     = 22663,

                NPC_BRONZE_DRAKONID         = 14263,
                NPC_BLUE_DRAKONID           = 14261,
                NPC_RED_DRAKONID            = 14264,
                NPC_GREEN_DRAKONID          = 14262,
                NPC_BLACK_DRAKONID          = 14265,
                NPC_CHROMATIC_DRAKONID      = 14302,
                NPC_BONE_CONSTRUCT          = 14605,

                SAY_GAMESBEGIN_1            = 12,
                SAY_GAMESBEGIN_2            = 13,
                // SAY_VAEL_INTRO              = 14, when he corrupts Vaelastrasz

                ACTION_START_ENCOUNTER      = 1,
                ACTION_START_PHASE_TWO      = 2,

                GOSSIP_ID                   = 21332,
                GOSSIP_OPTION_ID            = 0,

                NEFARIAN_STAGE_ONE          = 1,
                NEFARIAN_STAGE_TWO          = 2,

                NEFARIAN_STAGE_ONE_MASK     = 0x1,
                NEFARIAN_STAGE_TWO_MASK     = 0x2,
            };

            GuidList bonesGUID;
            uint8 minionsKilled;
            uint8 minionsSpawned;

            void InitializeAI() override
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                minionsKilled = 0;
                minionsSpawned = 0;
                me->setFaction(35);
                me->SetReactState(REACT_PASSIVE);
                me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->SetStandState(UNIT_STAND_STATE_SIT_HIGH_CHAIR);
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_NEFARIAN, FAIL);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
                DespawnGOContainer(bonesGUID);
            }

            void sGossipSelect(Player* player, uint32 sender, uint32 action) override
            {
                if (sender == GOSSIP_ID && action == GOSSIP_OPTION_ID)
                {
                    player->CLOSE_GOSSIP_MENU();
                    Talk(SAY_GAMESBEGIN_1);
                    me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ENCOUNTER), me->m_Events.CalculateTime(7000));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->setFaction(103);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_SUMMON_CONSTRUCTS:
                        {
                            for (auto guid : bonesGUID)
                            {
                                if (GameObject* go = ObjectAccessor::GetGameObject(*me, guid))
                                {
                                    me->SummonCreature(NPC_BONE_CONSTRUCT, *go);
                                    go->Delete();
                                }
                            }

                            bonesGUID.clear();
                        }
                        break;
                    case ACTION_START_PHASE_TWO:
                        me->SetVisible(false);
                        me->SummonCreature(NPC_NEFARIAN, NefarianSP);
                        break;
                }
            }

            void JustSummonedGO(GameObject* go)
            {
                if (go->GetEntry() == 179804)
                    bonesGUID.push_back(go->GetGUID());
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_NEFARIAN)
                    return;

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
            {
                if (summon->GetEntry() != NPC_NEFARIAN)
                {
                    summon->m_Events.AddEvent(new BonesEvent(summon), summon->m_Events.CalculateTime(5000));

                    ++minionsKilled;

                    if (minionsKilled == 42)
                    {
                        events.Reset();
                        events.SetPhase(NEFARIAN_STAGE_TWO);
                        me->CastStop();
                        me->CastSpell(me, 22681, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_PHASE_TWO), me->m_Events.CalculateTime(1000));
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(SAY_GAMESBEGIN_2);
                DoCast(me, SPELL_NEFARIANS_BARRIER);
                events.SetPhase(NEFARIAN_STAGE_ONE);
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 4000);
                events.ScheduleEvent(EVENT_TELEPORT, 2000);
                events.ScheduleEvent(EVENT_SPAWN_ADD, 10000);
                events.ScheduleEvent(EVENT_FEAR, urand(10000, 20000));
                events.ScheduleEvent(EVENT_MIND_CONTROL, urand(30000, 35000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (events.GetPhaseMask() == NEFARIAN_STAGE_TWO_MASK || !UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TELEPORT:
                            DoCast(SPELL_SHADOWBLINK);
                            events.ScheduleEvent(EVENT_TELEPORT, 10000 + rand() % 5000);
                            events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, 2000);
                            break;
                        case EVENT_SHADOW_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_SHADOWBOLT);
                                else
                                    events.RescheduleEvent(EVENT_TELEPORT, 0);

                                events.ScheduleEvent(EVENT_SHADOW_BOLT, 2500);
                            }
                            break;
                        case EVENT_SHADOWBOLT_VOLLEY:
                            DoCast(SPELL_SHADOWBOLT_VOLLEY);
                            break;
                        case EVENT_FEAR:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40, true))
                                    DoCast(target, SPELL_FEAR);

                                events.ScheduleEvent(EVENT_FEAR, urand(10000, 20000));
                            }
                            break;
                        case EVENT_MIND_CONTROL:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30, true))
                                    DoCast(target, SPELL_SHADOW_COMMAND);

                                events.ScheduleEvent(EVENT_MIND_CONTROL, urand(30000, 35000));
                            }
                            break;
                        case EVENT_SPAWN_ADD:
                            {
                                for (uint8 i = 0; i < 2; ++i)
                                {
                                    if (roll_chance_i(25))
                                        me->SummonCreature(NPC_CHROMATIC_DRAKONID, DrakonidSP[i]);
                                    else
                                    {
                                        uint32 drakonidEntry = 0;

                                        switch (instance->GetData(TYPE_CHROMAGGUS_BREATH1 + i))
                                        {
                                            case 23308:
                                                drakonidEntry = NPC_BLACK_DRAKONID;
                                                break;
                                            case 23310:
                                                drakonidEntry = NPC_BRONZE_DRAKONID;
                                                break;
                                            case 23313:
                                                drakonidEntry = NPC_GREEN_DRAKONID;
                                                break;
                                            case 23315:
                                                drakonidEntry = NPC_RED_DRAKONID;
                                                break;
                                            case 23187:
                                                drakonidEntry = NPC_BLUE_DRAKONID;
                                                break;
                                        }

                                        me->SummonCreature(drakonidEntry, DrakonidSP[i]);
                                    }
                                }

                                minionsSpawned += 2;

                                if (minionsSpawned < 60)
                                    events.ScheduleEvent(EVENT_SPAWN_ADD, 500);
                            }
                            break;
                    }
                }
            }
        };
};

class boss_nefarian : public CreatureScript
{
    public:
        boss_nefarian() : CreatureScript("boss_nefarian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_NEFARIAN) { }

            enum
            {
                EVENT_FEAR                  = 1,
                EVENT_SHADOWFLAME           = 2,
                EVENT_VEILOFSHADOW          = 3,
                EVENT_CLEAVE                = 4,
                EVENT_TAILLASH              = 5,
                EVENT_CLASSCALL             = 6,

                SPELL_SHADOWFLAME_INITIAL   = 22992,
                SPELL_SHADOWFLAME           = 22539,
                SPELL_BELLOWINGROAR         = 22686,
                SPELL_VEILOFSHADOW          = 7068,
                SPELL_CLEAVE                = 19983,
                SPELL_TAILLASH              = 23364,

                SPELL_MAGE                  = 23410,     // wild magic
                SPELL_WARRIOR               = 23397,     // beserk
                SPELL_DRUID                 = 23398,     // cat form
                SPELL_PRIEST                = 23401,     // corrupted healing
                SPELL_PALADIN               = 23418,     // syphon blessing
                SPELL_SHAMAN                = 23425,     // totems
                SPELL_WARLOCK               = 23427,     // infernals
                SPELL_HUNTER                = 23436,     // bow broke
                SPELL_ROGUE                 = 23414,     // Paralise
                SPELL_DEATH_KNIGHT          = 53276,     // Death Grip

                SAY_AGGRO                   = 0,
                SAY_RAISE_SKELETONS         = 1,
                SAY_SLAY                    = 2,
                SAY_DEATH                   = 3,
                SAY_MAGE                    = 4,
                SAY_WARRIOR                 = 5,
                SAY_DRUID                   = 6,
                SAY_PRIEST                  = 7,
                SAY_PALADIN                 = 8,
                SAY_SHAMAN                  = 9,
                SAY_WARLOCK                 = 10,
                SAY_HUNTER                  = 11,
                SAY_ROGUE                   = 12,
                SAY_DEATH_KNIGHT            = 13,
                SAY_LOW                     = 14,
                SAY_SHADOWFLAME             = 15,

                ACTION_LANDING              = 1,
                ACTION_START_FIGHT          = 2,
            };

            uint8 eventHealthPct;

            void Reset() override
            {
                eventHealthPct = 50;
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_NEFARIAN, FAIL);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                Talk(SAY_AGGRO, ObjectGuid::Empty, false, 350.f);
                me->CastSpell(me, SPELL_SHADOWFLAME_INITIAL, false);

                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->SetInCombatWithZone();

                me->GetMotionMaster()->MoveSplinePath(1, true, false, 25.f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LANDING), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_LANDING:
                        Talk(SAY_SHADOWFLAME);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_START_FIGHT:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_SHADOWFLAME, 12000);
                        events.ScheduleEvent(EVENT_FEAR, urand(25000, 35000));
                        events.ScheduleEvent(EVENT_VEILOFSHADOW, urand(25000, 35000));
                        events.ScheduleEvent(EVENT_CLEAVE, 7000);
                        events.ScheduleEvent(EVENT_TAILLASH, 10000);
                        events.ScheduleEvent(EVENT_CLASSCALL, urand(30000, 35000));
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override { }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (eventHealthPct && me->HealthBelowPctDamaged(eventHealthPct, damage))
                {
                    switch (eventHealthPct)
                    {
                        case 50:
                            Talk(SAY_LOW);
                            eventHealthPct = 20;
                            break;
                        case 20:
                            {
                                Talk(SAY_RAISE_SKELETONS);
                                eventHealthPct = 0;

                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_SUMMON_CONSTRUCTS);
                            }
                            break;
                    }
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (rand32() % 5)
                    return;

                Talk(SAY_SLAY, victim);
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
                        case EVENT_SHADOWFLAME:
                            DoCastVictim(SPELL_SHADOWFLAME);
                            events.ScheduleEvent(EVENT_SHADOWFLAME, 15000 + rand() % 5000);
                            Talk(SAY_SHADOWFLAME);
                            break;
                        case EVENT_FEAR:
                            me->CastSpell((Unit*)NULL, SPELL_BELLOWINGROAR, false);
                            events.ScheduleEvent(EVENT_FEAR, urand(25000, 35000));
                            break;
                        case EVENT_VEILOFSHADOW:
                            DoCastVictim(SPELL_VEILOFSHADOW);
                            events.ScheduleEvent(EVENT_VEILOFSHADOW, urand(25000, 35000));
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, 7000);
                            break;
                        case EVENT_TAILLASH:
                            {
                                DoublePredicateSelector<BehindTargetSelector, DefaultTargetSelector> checker(BehindTargetSelector(me), DefaultTargetSelector(me, 30.f, 0.f, true));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                    DoCast(target, SPELL_TAILLASH);


                                events.ScheduleEvent(EVENT_TAILLASH, 10000);
                            }
                            break;
                        case EVENT_CLASSCALL:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                {
                                    switch (target->getClass())
                                    {
                                        case CLASS_MAGE:
                                            Talk(SAY_MAGE);
                                            DoCast(me, SPELL_MAGE);
                                            break;
                                        case CLASS_WARRIOR:
                                            Talk(SAY_WARRIOR);
                                            DoCast(me, SPELL_WARRIOR);
                                            break;
                                        case CLASS_DRUID:
                                            Talk(SAY_DRUID);
                                            DoCast(target, SPELL_DRUID);
                                            break;
                                        case CLASS_PRIEST:
                                            Talk(SAY_PRIEST);
                                            DoCast(me, SPELL_PRIEST);
                                            break;
                                        case CLASS_PALADIN:
                                            Talk(SAY_PALADIN);
                                            DoCast(me, SPELL_PALADIN);
                                            break;
                                        case CLASS_SHAMAN:
                                            Talk(SAY_SHAMAN);
                                            DoCast(me, SPELL_SHAMAN);
                                            break;
                                        case CLASS_WARLOCK:
                                            Talk(SAY_WARLOCK);
                                            DoCast(me, SPELL_WARLOCK);
                                            break;
                                        case CLASS_HUNTER:
                                            Talk(SAY_HUNTER);
                                            DoCast(me, SPELL_HUNTER);
                                            break;
                                        case CLASS_ROGUE:
                                            Talk(SAY_ROGUE);
                                            DoCast(me, SPELL_ROGUE);
                                            break;
                                        case CLASS_DEATH_KNIGHT:
                                            Talk(SAY_DEATH_KNIGHT);
                                            DoCastAOE(SPELL_DEATH_KNIGHT);
                                            break;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CLASSCALL, urand(30000, 35000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_nefarian_infernal : public CreatureScript
{
    public:
        npc_nefarian_infernal() : CreatureScript("npc_nefarian_infernal") { }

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
                ACTION_APPEAR   = 1,
            };

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FIRE, true);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->SetVisible(false);
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_APPEAR), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_APPEAR)
                {
                    me->SetVisible(true);
                    me->SetInCombatWithZone();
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

class spell_nefarian_shadowblink : public SpellScriptLoader
{
    public:
        spell_nefarian_shadowblink() : SpellScriptLoader("spell_nefarian_shadowblink") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, 22668 + rand() % 8, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class NefarianClassFilter
{
    public:
        NefarianClassFilter(uint8 playerClass)
            : m_playerClass(playerClass)
        { }

        bool operator()(WorldObject* target)
        {
            if (Player* player = target->ToPlayer())
                return player->getClass() != m_playerClass;

            return true;
        }

    private:
        uint8 m_playerClass;
};

class nefarian_class_call_spell_script_impl : public SpellScript
{
    PrepareSpellScript(nefarian_class_call_spell_script_impl);

public:
    nefarian_class_call_spell_script_impl(uint8 playerClass)
        : m_playerClass(playerClass)
    { }

private:
    uint8 m_playerClass;

    void SelectTarget(WorldObjectList& targets)
    {
        if (Unit* caster = GetCaster())
            targets.remove_if(NefarianClassFilter(m_playerClass));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(nefarian_class_call_spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_nefarian_class_call : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call(const char* scriptName, uint8 playerClass)
            : SpellScriptLoader(scriptName)
            , m_playerClass(playerClass)
        { }

    private:
        uint8 m_playerClass;

        SpellScript* GetSpellScript() const override
        {
            return new nefarian_class_call_spell_script_impl(m_playerClass);
        }
};

class spell_nefarian_class_call_warrior : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call_warrior() : SpellScriptLoader("spell_nefarian_class_call_warrior") {}

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList sharedTargets;

            void SelectTarget(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(NefarianClassFilter(CLASS_WARRIOR));

                sharedTargets = targets;
            }

            void FilterTargetsSubsequently(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequently, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequently, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_nefarian_class_call_druid : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call_druid() : SpellScriptLoader("spell_nefarian_class_call_druid") {}

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList sharedTargets;

            void SelectTarget(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(NefarianClassFilter(CLASS_WARRIOR));

                sharedTargets = targets;
            }

            void FilterTargetsSubsequently(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequently, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_nefarian_class_call_warlock : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call_warlock() : SpellScriptLoader("spell_nefarian_class_call_warlock") {}

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const*, AuraEffectHandleModes)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                    for (uint8 i = 0; i < 2; ++i)
                        target->CastSpell((Unit*)NULL, 23426, true, NULL, NULL, caster->GetGUID());
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }

        SpellScript* GetSpellScript() const override
        {
            return new nefarian_class_call_spell_script_impl(CLASS_WARLOCK);
        }
};

class spell_nefarian_class_call_shaman : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call_shaman() : SpellScriptLoader("spell_nefarian_class_call_shaman") {}

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* /*aureff*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    static const uint32 totemSpells[4] = { 23419, 23420, 23422, 23423 };
                    uint32 spellId = totemSpells[0 + rand() % 3];
                    target->CastSpell(target, spellId, true, NULL, NULL, caster->GetGUID());
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }

        SpellScript* GetSpellScript() const override
        {
            return new nefarian_class_call_spell_script_impl(CLASS_SHAMAN);
        }
};

class spell_nefarian_class_call_priest : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call_priest() : SpellScriptLoader("spell_nefarian_class_call_priest") {}

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* originalCaster = GetCaster();
                Unit* target = eventInfo.GetActionTarget();
                Unit* caster = eventInfo.GetActor();

                if (target && caster && originalCaster)
                    caster->CastSpell(target, 23402, true, NULL, NULL, originalCaster->GetGUID());
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_OVERRIDE_CLASS_SCRIPTS);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }

        SpellScript* GetSpellScript() const override
        {
            return new nefarian_class_call_spell_script_impl(CLASS_PRIEST);
        }
};

class spell_nefarian_class_call_death_knight : public SpellScriptLoader
{
    public:
        spell_nefarian_class_call_death_knight() : SpellScriptLoader("spell_nefarian_class_call_death_knight") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_DK_DEATH_GRIP = 49560,
            };

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, SPELL_DK_DEATH_GRIP, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_nefarian()
{
    new boss_victor_nefarius();
    new boss_nefarian();
    new npc_nefarian_infernal();

    new spell_nefarian_shadowblink();
    new spell_nefarian_class_call("spell_nefarian_class_call_mage", CLASS_MAGE);
    new spell_nefarian_class_call("spell_nefarian_class_call_paladin", CLASS_PALADIN);
    new spell_nefarian_class_call("spell_nefarian_class_call_hunter", CLASS_HUNTER);
    new spell_nefarian_class_call("spell_nefarian_class_call_rogue", CLASS_ROGUE);
    new spell_nefarian_class_call_warrior();
    new spell_nefarian_class_call_druid();
    new spell_nefarian_class_call_warlock();
    new spell_nefarian_class_call_shaman();
    new spell_nefarian_class_call_priest();
    new spell_nefarian_class_call_death_knight();
}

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

#include "Group.h"
#include "ScriptMgr.h"
#include "scarlet_monastery.h"
#include "LFGMgr.h"

enum
{
    // Spells
    SPELL_SHAKE_CAMERA_MEDIUM           = 42909,
    SPELL_SHAKE_CAMERA_SMALL            = 42910,
    SPELL_HORSEMAN_VISUAL               = 42575,
    SPELL_SUMMONING_RHYME_TARGET        = 42878,
    SPELL_HEAD_VISUAL                   = 42413,
    SPELL_EARTH_EXPLOSION               = 42427,
    SPELL_HORSEMAN_CLEAVE               = 42587,
    SPELL_HORSEMAN_BODY_REGEN           = 42403,
    SPELL_HORSEMAN_BODY_REGEN_CONFUSE   = 43105,
    SPELL_HORSEMAN_IMMUNITY             = 42556,
    SPELL_HEAD_DAMAGED_INFO             = 43101,
    SPELL_BODY_RESTORED_INFO            = 42405,
    SPELL_HEAD_VISUAL_LAND              = 44241,
    SPELL_THROW_HEAD                    = 42399,
    SPELL_THROW_HEAD_BACK               = 42401,
    SPELL_HORSEMAN_BODY_PHASE           = 42547,
    SPELL_HORSEMAN_SPEAKS               = 43129,
    SPELL_HORSEMAN_WHIRLWIND            = 43116,
    SPELL_HORSEMAN_CONFLAGRATION        = 42380,
    SPELL_SUMMON_PUMPKIN                = 42552,
    SPELL_PUMPKIN_VISUAL                = 42280,
    SPELL_SQUASH_SOUL                   = 42514,
    SPELL_SPROUTING                     = 42281,
    SPELL_PUMPKIN_AURA                  = 42294,
    SPELL_BURNING_BODY                  = 43184,
    SPELL_JACK_O_LANTERNED              = 44185,

    // NP
    SPELL_HORSEMAN_SMOKE                = 42355,
    SPELL_SPIRIT_PARTICLES_GREEN_CHEST  = 43161,
    SPELL_SPIRIT_PARTICLES_GREEN        = 43167,

    // Events
    EVENT_HH_PLAYER_TALK                = 1,
    EVENT_HORSEMAN_CLEAVE               = 2,
    EVENT_HORSEMAN_WHIRLWIND            = 3,
    EVENT_HORSEMAN_CHECK_HEALTH         = 4,
    EVENT_HORSEMAN_CONFLAGRATION        = 5,
    EVENT_SUMMON_PUMPKIN                = 6
};

const Position HorsemeSP = { 1754.00f, 1346.00f, 17.50f, 0.0f };

const Position SirThomasSP = { 1763.2f, 1347.75f, 17.5598f, 0.0596464f };

class boss_headless_horseman : public CreatureScript
{
    public:
        boss_headless_horseman() : CreatureScript("boss_headless_horseman") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_HORSEMAN_EVENT) { }

            enum
            {
                SAY_IT_IS_OVER      = 5,

                ACTION_EVENT_UNFOLD = 100,
            };

            ObjectGuid playerGUID;
            uint32 headsHealth;
            uint8 phase;
            bool withHead;

            void InitializeAI() override
            {
                Reset();
                me->SetVisible(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void Reset()
            {
                _Reset();
                phase = 0;
                headsHealth = 0;
                withHead = true;
            }

            void EnterEvadeMode() override
            {
                _JustDied();
                me->DespawnOrUnsummon();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EVENT_UNFOLD + 0:
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                player->Say("Horseman rise...", LANG_UNIVERSAL);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_UNFOLD + 1), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_EVENT_UNFOLD + 1:
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                player->Say("Your time is nigh...", LANG_UNIVERSAL);

                            if (Creature* trigger = me->SummonTrigger(1765.28f, 1347.46f, 17.5514f, 0.0f, 15000))
                                trigger->CastSpell(trigger, SPELL_EARTH_EXPLOSION, true);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_UNFOLD + 2), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_EVENT_UNFOLD + 2:
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                player->Say("You felt death once...", LANG_UNIVERSAL);

                            me->SetVisible(true);
                            Talk(SAY_IT_IS_OVER);
                            DoCast(me, SPELL_HEAD_VISUAL, true);
                            DoCast((Unit*)NULL, SPELL_SHAKE_CAMERA_SMALL, true);
                            me->SetDisableGravity(true);
                            me->GetMotionMaster()->MoveSplinePath(1, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_UNFOLD + 3), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_EVENT_UNFOLD + 3:
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                player->Say("Now, know demise!", LANG_UNIVERSAL);

                            me->CastSpell(me, SPELL_SHAKE_CAMERA_MEDIUM, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_UNFOLD + 4), me->m_Events.CalculateTime(me->GetSplineDuration() + 500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_EVENT_UNFOLD + 4:
                        {
                            me->SetDisableGravity(false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            {
                                me->CombatStart(player);
                                me->AddThreat(player, 100000.f);
                                player->AddThreat(me, 100000.f);
                            }
                        }
                        break;
                    case ACTION_EVENT_UNFOLD + 5:
                        {
                            if (Creature* thomas = me->SummonCreature(NPC_SIR_THOMAS, SirThomasSP, TEMPSUMMON_TIMED_DESPAWN, 120000))
                                if (thomas->IsAIEnabled())
                                    thomas->AI()->Talk(0);
                        }
                        break;
                }
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spellInfo)
            {
                if (spellInfo->Id == SPELL_SUMMONING_RHYME_TARGET)
                {
                    playerGUID = target->GetGUID();
                    instance->SetBossState(DATA_HORSEMAN_EVENT, SPECIAL);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_UNFOLD + 0), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void SpellHit(Unit* caster, const SpellInfo* spellInfo)
            {
                switch (spellInfo->Id)
                {
                    case SPELL_THROW_HEAD_BACK:
                        {
                            Talk(6);
                            withHead = true;
                            me->SetHealth(me->GetMaxHealth());
                            DoCast(me, SPELL_HEAD_VISUAL, true);
                            me->RemoveAura(SPELL_HORSEMAN_IMMUNITY);
                            me->RemoveAura(SPELL_HORSEMAN_BODY_REGEN);
                            me->RemoveAura(SPELL_HORSEMAN_BODY_REGEN_CONFUSE);
                            me->RemoveAura(SPELL_HORSEMAN_WHIRLWIND);

                            events.CancelEvent(EVENT_HORSEMAN_CHECK_HEALTH);
                            events.CancelEvent(EVENT_HORSEMAN_WHIRLWIND);
                            events.CancelEvent(EVENT_HORSEMAN_CONFLAGRATION);
                            events.CancelEvent(EVENT_SUMMON_PUMPKIN);

                            if (phase == 1)
                                events.ScheduleEvent(EVENT_HORSEMAN_CONFLAGRATION, 6000);
                            else if (phase == 2)
                                events.ScheduleEvent(EVENT_SUMMON_PUMPKIN, 6000);
                        }
                        break;
                    case SPELL_HEAD_DAMAGED_INFO:
                        headsHealth = caster->GetHealth();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_HORSEMAN_CLEAVE, 7000);
            }

            void KilledUnit(Unit* who)
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(7);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;
                    me->SetHealth(1);

                    if (withHead)
                    {
                        withHead = false;
                        Talk(10);
                        me->RemoveAura(SPELL_HEAD_VISUAL);
                        me->CastSpell(me, SPELL_HORSEMAN_IMMUNITY, true);
                        me->CastSpell(me, SPELL_HORSEMAN_BODY_REGEN, true);
                        me->CastSpell(me, SPELL_HORSEMAN_BODY_REGEN_CONFUSE, true);
                        events.CancelEvent(EVENT_HORSEMAN_CLEAVE);

                        // Summon Head
                        const Position pos = me->GetNearPosition(15.0f, frand(0, float(M_PI * 2)));

                        if (Creature* head = me->SummonCreature(NPC_HORSEMAN_HEAD, pos))
                        {
                            me->CastSpell(head, SPELL_THROW_HEAD, true);
                            head->CastSpell(head, SPELL_HORSEMAN_BODY_PHASE + phase, true);

                            if (headsHealth)
                                head->SetHealth(headsHealth);

                            if (phase < 2)
                                phase++;

                            events.ScheduleEvent(EVENT_HORSEMAN_CHECK_HEALTH, 1000);
                            events.ScheduleEvent(EVENT_HORSEMAN_WHIRLWIND, 6000);
                        }
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(8);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_UNFOLD + 5), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);

                auto const& players = me->GetMap()->GetPlayers();

                if (!players.isEmpty())
                    if (Group* group = players.begin()->GetSource()->GetGroup())
                        if (group->isLFGGroup())
                            sLFGMgr->FinishDungeon(group->GetGUID(), 285);

                for (auto itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_JACK_O_LANTERNED, player->GetGUID()), me->m_Events.CalculateTime(50));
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
                        case EVENT_HORSEMAN_CLEAVE:
                            DoCastVictim(SPELL_HORSEMAN_CLEAVE);
                            events.ScheduleEvent(EVENT_HORSEMAN_CLEAVE, 8000);
                            break;
                        case EVENT_HORSEMAN_WHIRLWIND:
                            {
                                if (me->HasAuraEffect(SPELL_HORSEMAN_WHIRLWIND, EFFECT_0))
                                {
                                    me->RemoveAura(SPELL_HORSEMAN_WHIRLWIND);
                                    events.ScheduleEvent(EVENT_HORSEMAN_WHIRLWIND, 15000);
                                    return;
                                }

                                DoCast(me, SPELL_HORSEMAN_WHIRLWIND, true);
                                events.ScheduleEvent(EVENT_HORSEMAN_WHIRLWIND, 6000);
                            }
                            break;
                        case EVENT_HORSEMAN_CHECK_HEALTH:
                            {
                                if (me->GetHealth() == me->GetMaxHealth())
                                {
                                    DoCastAOE(SPELL_BODY_RESTORED_INFO, true);
                                    return;
                                }

                                events.ScheduleEvent(EVENT_HORSEMAN_CHECK_HEALTH, 1000);
                            }
                            break;
                        case EVENT_HORSEMAN_CONFLAGRATION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 30.f, true))
                                {
                                    Talk(11);
                                    DoCast(target, SPELL_HORSEMAN_CONFLAGRATION);
                                }

                                events.ScheduleEvent(EVENT_HORSEMAN_CONFLAGRATION, 12500);
                            }
                            break;
                        case EVENT_SUMMON_PUMPKIN:
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                    DoCast(SPELL_SUMMON_PUMPKIN);

                                Talk(9);
                                events.ScheduleEvent(EVENT_SUMMON_PUMPKIN, 15000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class boss_headless_horseman_head : public CreatureScript
{
    public:
        boss_headless_horseman_head() : CreatureScript("boss_headless_horseman_head") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) 
            {
                me->SetReactState(REACT_PASSIVE);
            }

            enum
            {
                ACTION_RUN_AWAY     = 1,
                ACTION_RANDOM_TALK  = 2,
            };

            uint8 eventHealthPct;
            bool handled;

            void Reset()
            {
                me->SetInCombatWithZone();
                eventHealthPct = 0;
                handled = false;
            }

            Unit* GetSummoner()
            {
                if (me->IsSummon())
                    return me->ToTempSummon()->GetSummoner();

                return NULL;
            }

            void ThrowHeadBack()
            {
                if (!handled)
                {
                    if (Unit* owner = GetSummoner())
                        DoCast(owner, SPELL_THROW_HEAD_BACK);

                    handled = true;
                    me->RemoveAllAuras();
                    DoCastAOE(SPELL_HEAD_DAMAGED_INFO, true);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                }
            }

            void SpellHit(Unit* caster, const SpellInfo* spellInfo)
            {
                switch (spellInfo->Id)
                {
                    case SPELL_BODY_RESTORED_INFO:
                        ThrowHeadBack();
                        break;
                    case SPELL_THROW_HEAD:
                        DoCast(me, SPELL_HEAD_VISUAL, true);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RUN_AWAY), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_TALK), me->m_Events.CalculateTime(25000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case SPELL_HORSEMAN_BODY_PHASE:
                        eventHealthPct = 60;
                        break;
                    case SPELL_HORSEMAN_BODY_PHASE + 1:
                        eventHealthPct = 30;
                        break;
                    case SPELL_HORSEMAN_BODY_PHASE + 2:
                        eventHealthPct = 0;
                        break;
                    case SPELL_THROW_HEAD_BACK:
                        me->DespawnOrUnsummon(1000);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RUN_AWAY:
                        {
                            if (Player* player = me->SelectNearestPlayer(50.0f))
                                me->GetMotionMaster()->MoveFleeing(player);
                        }
                        break;
                    case ACTION_RANDOM_TALK:
                        Talk(2);
                        me->CastSpell(me, SPELL_HORSEMAN_SPEAKS, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_TALK), me->m_Events.CalculateTime(urand(15000, 30000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (eventHealthPct && me->HealthBelowPctDamaged(eventHealthPct, damage))
                {
                    damage = 0;
                    me->SetHealth(me->CountPctFromMaxHealth(eventHealthPct));
                    ThrowHeadBack();
                }
            }

            void JustDied(Unit* killer)
            {
                if (Creature* body = me->ToTempSummon()->GetSummonerCreature())
                {
                    body->CastSpell(body, SPELL_BURNING_BODY, true);
                    body->LowerPlayerDamageReq(body->GetMaxHealth());
                    body->SetLootRecipient(me->GetLootRecipient());
                    killer->Kill(body);
                }

                me->DespawnOrUnsummon();
            }

            void AttackStart(Unit* /*victim*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_headless_horseman_pumpkin : public CreatureScript
{
    public:
        npc_headless_horseman_pumpkin() : CreatureScript("npc_headless_horseman_pumpkin") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset()
            {
                if (Player* player = me->SelectNearestPlayer(3.0f))
                    me->CastSpell(player, SPELL_SQUASH_SOUL, true);

                me->CastSpell(me, SPELL_PUMPKIN_AURA, true);
                me->CastSpell(me, SPELL_PUMPKIN_VISUAL, true);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SPROUTING, me->GetGUID()), me->m_Events.CalculateTime(3000));
            }

            void SpellHit(Unit* caster, const SpellInfo* spellInfo)
            {
                if (spellInfo->Id == SPELL_SPROUTING)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        summoner->SummonCreature(NPC_PUMPKIN_FIEND, *me, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);

                    me->DespawnOrUnsummon(50);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class go_headless_horseman_pumpkin_shrine : public GameObjectScript
{
    public:
        go_headless_horseman_pumpkin_shrine() : GameObjectScript("go_headless_horseman_pumpkin_shrine") { }

    private:
        bool OnGossipSelect(Player* player, GameObject* go, uint32 /*sender*/, uint32 /*action*/)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                if (instance->GetGuidData(DATA_HORSEMAN).IsEmpty())
                    if (Creature* horseman = go->SummonCreature(NPC_HEADLESS_HORSEMAN_MOUNTED, HorsemeSP, TEMPSUMMON_MANUAL_DESPAWN, 0))
                        horseman->CastSpell(player, SPELL_SUMMONING_RHYME_TARGET, true);

            player->CLOSE_GOSSIP_MENU();
            return false;
        }
};

class go_headless_horseman_loosely_turned_soil : public GameObjectScript
{
    public:
        go_headless_horseman_loosely_turned_soil() : GameObjectScript("go_headless_horseman_loosely_turned_soil") { }

    private:
        enum
        {
            QUEST_CALL_THE_HEADLESS_HORSEMAN = 11405,
        };

        bool OnQuestReward(Player* player, GameObject* go, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() == QUEST_CALL_THE_HEADLESS_HORSEMAN)
                if (InstanceScript* instance = go->GetInstanceScript())
                    if (instance->GetGuidData(DATA_HORSEMAN).IsEmpty())
                        if (Creature* horseman = go->SummonCreature(NPC_HEADLESS_HORSEMAN_MOUNTED, HorsemeSP, TEMPSUMMON_MANUAL_DESPAWN, 0))
                            horseman->CastSpell(player, SPELL_SUMMONING_RHYME_TARGET, true);

            return true;
        }
};

class spell_headless_horseman_conflagration : public SpellScriptLoader
{
    public:
        spell_headless_horseman_conflagration() : SpellScriptLoader("spell_headless_horseman_conflagration") { }

    private:
        class aura_script_impl : public SpellScript
        {
            PrepareSpellScript(aura_script_impl);

            void HandleAfterHit()
            {
                Aura* aura = GetHitAura();
                Unit* target = GetHitUnit();

                if (aura && target)
                    if (AuraEffect* aurEff = aura->GetEffect(EFFECT_0))
                        aurEff->SetAmount(target->CountPctFromMaxHealth(5));
            }

            void Register() override
            {
                AfterHit += SpellHitFn(aura_script_impl::HandleAfterHit);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_headless_horseman()
{
    new boss_headless_horseman();
    new boss_headless_horseman_head();
    new npc_headless_horseman_pumpkin();

    new go_headless_horseman_pumpkin_shrine();
    new go_headless_horseman_loosely_turned_soil();

    new spell_headless_horseman_conflagration();
}

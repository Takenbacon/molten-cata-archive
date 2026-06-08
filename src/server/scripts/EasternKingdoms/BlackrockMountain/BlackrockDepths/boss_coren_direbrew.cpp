#include "ScriptedCreature.h"
#include "GameObjectAI.h"
#include "Group.h"
#include "LFGMgr.h"

enum
{
    NPC_COREN_DIREBREW          = 23872,
    NPC_DARK_IRON_ANTAGONIST    = 23795,
    NPC_ILSA_DIREBREW           = 26764,
    NPC_URSULA_DIREBREW         = 26822,
    NPC_DIREBREW_MINION         = 26776,

    ACTION_RP_TALK_1            = 1,
    ACTION_RP_TALK_2,
    ACTION_RP_TALK_3,
    ACTION_RP_TALK_4,
    ACTION_RP_TALK_5,
    ACTION_START_ENCOUNTER,

    SPELL_DIREBREWS_DISARM_PRE  = 47407,
    SPELL_DIREBREWS_DISARM      = 47310,
    SPELL_SUMMON_MOLE_MACHINE   = 47690,
    SPELL_MOLE_MACHINE_EMERGE   = 50313,

    SPELL_SEND_FIRST_MUG        = 47333,
    SPELL_SEND_SECOND_MUG       = 47339,
    SPELL_CHUCK_MUG             = 50276,
    SPELL_BARRELED              = 47442,

    EVENT_DIREBREW_DISARM       = 1,
    EVENT_SPAWN_DRILL,
    EVENT_SPAWN_URSULA,

    EVENT_SEND_FIRST_MUG        = 1,
    EVENT_SEND_SECOND_MUG,
    EVENT_CHUCK_MUG,
    EVENT_BARRELED,

    EVENT_MOLE_MACHINE_EMERGE   = 1,
    EVENT_MOLE_MACHINE_SPAWN,
    EVENT_MOLE_MACHINE_DESPAWN
};

class npc_coren_direbrew : public CreatureScript
{
public:
    npc_coren_direbrew() : CreatureScript("npc_coren_direbrew") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Insult Coren Direbrew's brew.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(15858, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->PlayerTalkClass->ClearMenus();
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Fight.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Apologize.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(15859, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
            {
                player->CLOSE_GOSSIP_MENU();

                std::list<Creature*> antagonists;
                creature->GetCreatureListWithEntryInGrid(antagonists, NPC_DARK_IRON_ANTAGONIST, 20.0f);
                for (Creature* antagonist : antagonists)
                    antagonist->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_ROAR);

                creature->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_ROAR);
                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                creature->m_Events.AddEvent(new DelayEventDoAction(creature, ACTION_START_ENCOUNTER), creature->m_Events.CalculateTime(2000));
                break;
            }
            case GOSSIP_ACTION_INFO_DEF + 3:
                player->CLOSE_GOSSIP_MENU();
                break;
        }

        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), phase(0), summons(creature) { }
            
        void Reset() override
        {
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

            std::list<Creature*> antagonists;
            me->GetCreatureListWithEntryInGrid(antagonists, NPC_DARK_IRON_ANTAGONIST, 20.0f);
            for (Creature* antagonist : antagonists)
            {
                antagonist->Respawn();
                antagonist->RestoreFaction();
            }

            me->RestoreFaction();
            events.Reset();
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_TALK_1), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
            summons.DespawnAll();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            events.ScheduleEvent(EVENT_DIREBREW_DISARM, 20000);
            events.ScheduleEvent(EVENT_SPAWN_DRILL, 10000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if ((phase == 0 && me->HealthBelowPctDamaged(66, damage)) ||
                (phase == 1 && me->HealthBelowPctDamaged(33, damage)))
            {
                phase++;
                Position pos = me->GetNearPosition(5.0f, PET_FOLLOW_ANGLE);
                me->SummonCreature(phase == 1 ? NPC_ILSA_DIREBREW : NPC_URSULA_DIREBREW, pos);
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_RP_TALK_1:
                    Talk(0);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_TALK_2), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_RP_TALK_2:
                    Talk(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_TALK_3), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_RP_TALK_3:
                {
                    std::list<Creature*> antagonists;
                    me->GetCreatureListWithEntryInGrid(antagonists, NPC_DARK_IRON_ANTAGONIST, 20.0f);
                    for (Creature* antagonist : antagonists)
                        if (antagonist->IsAIEnabled())
                            antagonist->AI()->Talk(0);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_TALK_4), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                }
                case ACTION_RP_TALK_4:
                    Talk(2);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_TALK_5), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_RP_TALK_5:
                {
                    std::list<Creature*> antagonists;
                    me->GetCreatureListWithEntryInGrid(antagonists, NPC_DARK_IRON_ANTAGONIST, 20.0f);
                    for (Creature* antagonist : antagonists)
                        if (antagonist->IsAIEnabled())
                            antagonist->AI()->Talk(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_TALK_1), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                }
                case ACTION_START_ENCOUNTER:
                {
                    me->setFaction(14);
                    DoZoneInCombat();

                    std::list<Creature*> antagonists;
                    me->GetCreatureListWithEntryInGrid(antagonists, NPC_DARK_IRON_ANTAGONIST, 20.0f);
                    for (Creature* antagonist : antagonists)
                    {
                        antagonist->setFaction(14);
                        antagonist->AI()->DoZoneInCombat();
                    }
                    break;
                }
            }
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
                    case EVENT_DIREBREW_DISARM:
                        DoCast(SPELL_DIREBREWS_DISARM_PRE);
                        DoCast(SPELL_DIREBREWS_DISARM);
                        events.ScheduleEvent(EVENT_DIREBREW_DISARM, 30000);
                        break;
                    case EVENT_SPAWN_DRILL:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            DoCast(target, SPELL_SUMMON_MOLE_MACHINE);
                        events.ScheduleEvent(EVENT_SPAWN_DRILL, 25000);
                        break;
                    case EVENT_SPAWN_URSULA:
                    {
                        Position pos = me->GetNearPosition(5.0f, PET_FOLLOW_ANGLE);
                        me->SummonCreature(NPC_URSULA_DIREBREW, pos);
                        break;
                    }
                }
            }

            DoMeleeAttackIfReady();
        }

        void JustSummoned(Creature* summoned) override
        {
            summons.Summon(summoned);
            summoned->AI()->DoZoneInCombat();
        }

        void JustDied(Unit* /*who*/) override
        {
            summons.DespawnAll();

            auto const& players = me->GetMap()->GetPlayers();

            if (!players.isEmpty())
                if (Group* group = players.begin()->GetSource()->GetGroup())
                    if (group->isLFGGroup())
                        sLFGMgr->FinishDungeon(group->GetGUID(), 287);
        }

        void SummonedCreatureDespawn(Creature* summoned) override
        {
            summons.Despawn(summoned);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            if (summoned->GetEntry() == NPC_URSULA_DIREBREW)
                events.ScheduleEvent(EVENT_SPAWN_URSULA, 20000);
        }

    private:
        SummonList summons;
        EventMap events;
        uint8 phase;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

class go_mole_machine_minion_summoner : public GameObjectScript
{
public:
    go_mole_machine_minion_summoner() : GameObjectScript("go_mole_machine_minion_summoner") { }

    struct go_script_impl : public GameObjectAI
    {
        go_script_impl(GameObject* gameObject) : GameObjectAI(gameObject) { }

        void InitializeAI() override
        {
            events.ScheduleEvent(EVENT_MOLE_MACHINE_EMERGE, 2000);
            events.ScheduleEvent(EVENT_MOLE_MACHINE_SPAWN, 2500);
            events.ScheduleEvent(EVENT_MOLE_MACHINE_DESPAWN, 4000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MOLE_MACHINE_EMERGE:
                        go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    case EVENT_MOLE_MACHINE_SPAWN:
                        if (Creature* coren = go->FindNearestCreature(NPC_COREN_DIREBREW, 100.0f))
                        {
                            if (coren->IsInCombat())
                                if (Creature* minion = coren->SummonCreature(NPC_DIREBREW_MINION, go->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 180000))
                                    minion->CastSpell(minion, SPELL_MOLE_MACHINE_EMERGE);
                        }
                        break;
                    case EVENT_MOLE_MACHINE_DESPAWN:
                        go->SetGoState(GO_STATE_READY);
                        break;
                }
            }
        }

    private:
        EventMap events;
    };

private:
    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_script_impl(go);
    }
};

class npc_direbrew_brewmaidens : public CreatureScript
{
public:
    npc_direbrew_brewmaidens() : CreatureScript("npc_direbrew_brewmaidens") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_SEND_FIRST_MUG, 10000);
            events.ScheduleEvent(EVENT_CHUCK_MUG, 5000);

            if (me->GetEntry() == NPC_URSULA_DIREBREW)
                events.ScheduleEvent(EVENT_BARRELED, 18000);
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
                    case EVENT_SEND_FIRST_MUG:
                        if (Unit* target = SelectTarget(me->GetEntry() == NPC_ILSA_DIREBREW ? SELECT_TARGET_RANDOM : SELECT_TARGET_TOPAGGRO, 0, 100.0f, true))
                        {
                            DoCast(target, SPELL_SEND_FIRST_MUG);
                            mugTarget = target->GetGUID();
                        }
                        events.ScheduleEvent(EVENT_SEND_SECOND_MUG, 10000);
                        break;
                    case EVENT_SEND_SECOND_MUG:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, mugTarget))
                            DoCast(player, SPELL_SEND_SECOND_MUG);
                        events.ScheduleEvent(EVENT_SEND_FIRST_MUG, 15000);
                        break;
                    case EVENT_CHUCK_MUG:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                            DoCast(target, SPELL_CHUCK_MUG);
                        events.ScheduleEvent(EVENT_CHUCK_MUG, 15000);
                        break;
                    case EVENT_BARRELED:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f, true))
                            DoCast(target, SPELL_BARRELED);
                        events.ScheduleEvent(EVENT_BARRELED, 18000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        ObjectGuid mugTarget;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

class spell_send_first_mug : public SpellScriptLoader
{
public:
    spell_send_first_mug() : SpellScriptLoader("spell_send_first_mug") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void ExtraEffect(SpellEffIndex effIndex)
        {
            if (Player* target = GetHitPlayer())
                target->CastSpell(target, 47331, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
        }
    };

    SpellScript *GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class spell_send_second_mug : public SpellScriptLoader
{
public:
    spell_send_second_mug() : SpellScriptLoader("spell_send_second_mug") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void ExtraEffect()
        {
            if (Player* target = GetHitPlayer())
                target->RemoveAurasDueToSpell(47331);
        }

        void Register()
        {
            AfterHit += SpellHitFn(spell_script_impl::ExtraEffect);
        }
    };

    SpellScript *GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_coren_direbrew()
{
    new npc_coren_direbrew();
    new npc_direbrew_brewmaidens();
    new go_mole_machine_minion_summoner();
    new spell_send_first_mug();
    new spell_send_second_mug();
}

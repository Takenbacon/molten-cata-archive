#include "throne_of_the_tides.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "ScriptMgr.h"

class at_tott_first_tunnel : public AreaTriggerScript
{
public:
    at_tott_first_tunnel() : AreaTriggerScript("at_tott_first_tunnel") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        InstanceScript* instance = player->GetInstanceScript();
        instance->SetData(DATA_FIRST_TUNNEL, 1);
        return true;
    }
};

class at_tott_second_tunnel : public AreaTriggerScript
{
public:
    at_tott_second_tunnel() : AreaTriggerScript("at_tott_second_tunnel") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        InstanceScript* instance = player->GetInstanceScript();
        instance->SetData(DATA_SECOND_TUNNEL, 1);
        return true;
    }
};

class at_tott_tentacle_right : public AreaTriggerScript
{
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (instance->GetBossState(DATA_LADY_NAZJAR_EVENT) == DONE)
            return false;

        player->KnockbackFrom(-311.159546f, 762.284607f, 15.0f, 15.0f);
        return true;
    }

public:
    at_tott_tentacle_right() : AreaTriggerScript("at_tott_tentacle_right") { }
};

class at_tott_tentacle_left : public AreaTriggerScript
{
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (instance->GetBossState(DATA_LADY_NAZJAR_EVENT) == DONE)
            return false;

        player->KnockbackFrom(-310.266449f, 855.526184f, 15.0f, 15.0f);
        return true;
    }

public:
    at_tott_tentacle_left() : AreaTriggerScript("at_tott_tentacle_left") { }
};

class at_tott_ulthok_room : public AreaTriggerScript
{
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (instance->GetBossState(DATA_LADY_NAZJAR_EVENT) != DONE ||
            instance->GetBossState(DATA_COMMANDER_ULTHOK_EVENT) != NOT_STARTED)
            return false;

        instance->SetData(DATA_ULTHOK_ROOM, 1);
        return true;
    }

public:
    at_tott_ulthok_room() : AreaTriggerScript("at_tott_ulthok_room") { }
};

class at_toott_nazjar_gauntlet : public AreaTriggerScript
{
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        InstanceScript* instance = player->GetInstanceScript();

        instance->SetData(DATA_NAZJAR_GAUNTLET, 1);
        return true;
    }

public:
    at_toott_nazjar_gauntlet() : AreaTriggerScript("at_toott_nazjar_gauntlet") { }
};

TottBossAI::TottBossAI(Creature* creature, uint32 boss_id) : BossAI(creature, boss_id),
    _homeAreaId(creature->GetWMOAreaId()) { }

void TottBossAI::Reset()
{
    _areaCheckTimer = 5000;
    _Reset();
}

void TottBossAI::CheckCurrentArea(uint32 diff)
{
    if (_areaCheckTimer <= diff)
    {
        if (me->GetWMOAreaId() != _homeAreaId)
            EnterEvadeMode();

        _areaCheckTimer = 5000;
    }else _areaCheckTimer -= diff;
}

class npc_ozumat_cinematic : public CreatureScript
{
    enum
    {
        EVENT_SHOCK_DEFENSE     = 1,
        EVENT_TENTACLE_1,
        EVENT_TENTACLE_2,
        EVENT_ESCAPE,
        EVENT_ESCAPE_MOVE
    };

    struct npc_ozumat_cinematicAI : public ScriptedAI
    {
        npc_ozumat_cinematicAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        InstanceScript * instance;

        void Reset()
        {
            cinematicInProgress = false;
            events.Reset();
        }

        void DoAction(int32 action)
        {
            TC_LOG_FATAL("misc", "ToTT: starting cinematic");
            if (action == ACTION_START_CINEMATIC)
            {
                cinematicInProgress= true;
                events.ScheduleEvent(EVENT_SHOCK_DEFENSE, 100);
                events.ScheduleEvent(EVENT_TENTACLE_1, 16000);
                events.ScheduleEvent(EVENT_TENTACLE_2, 21000);
                events.ScheduleEvent(EVENT_ESCAPE_MOVE, 27000);
                events.ScheduleEvent(EVENT_ESCAPE, 29000);
            }
        }

        void DestroyTentacle(GameObject * tentacle)
        {
            tentacle->SendObjectDeSpawnAnim(tentacle->GetGUID());
            tentacle->RemoveFromWorld();

            const Map::PlayerList & players = me->GetMap()->GetPlayers();
            // hacky - force update manually
            for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            {
                Player * player = itr->GetSource();
                if (player->GetCurrentCinematic() != 0)
                {
                    tentacle->DestroyForPlayer(player);
                    //player->UpdateVisibilityOf(tentacle);
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!cinematicInProgress || !me->GetVehicle())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SHOCK_DEFENSE:
                    vehicle = me->GetVehicle()->GetBase();
                    me->EnterVehicle(vehicle, 1);
                    break;
                case EVENT_TENTACLE_1:
                    if (GameObject * tentacle = GameObject::GetGameObject(*me, instance->GetGuidData(DATA_TENTACLE_1)))
                        DestroyTentacle(tentacle);
                    break;
                case EVENT_TENTACLE_2:
                    if (GameObject * tentacle = GameObject::GetGameObject(*me, instance->GetGuidData(DATA_TENTACLE_2)))
                        DestroyTentacle(tentacle);
                    break;
                case EVENT_ESCAPE:
                    me->EnterVehicle(vehicle, 2);
                    break;
                case EVENT_ESCAPE_MOVE:
                    if (Vehicle * veh = me->GetVehicle())
                    {
                        if (Unit* base = veh->GetBase())
                        {
                            Movement::MoveSplineInit init(base);
                            init.MoveTo(377.5203f, 982.3252f, 511.5184f, false, true);
                            init.SetOrientationFixed(true);
                            init.SetWalk(false);
                            init.SetVelocity(72.0f);
                            init.Launch();

                            base->ToCreature()->ForcedDespawn(base->GetSplineDuration() + 8000);
                            me->ForcedDespawn(base->GetSplineDuration() + 8000);
                            me->SetRespawnDelay(DAY);
                            instance->SetData(DATA_OZUMAT_CINEMATIC, DONE);
                        }
                    }
                    break;
                }
            }
        }

    private:
        bool cinematicInProgress;
        EventMap events;
        Unit* vehicle;
    };
public:
    npc_ozumat_cinematic() : CreatureScript("npc_ozumat_cinematic") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ozumat_cinematicAI(creature);
    }
};

static Position teleportPos[2] =
{
    {-560.2465f, 819.1996f, 245.3967f, 4.904375f},
    {-14.53993f, 796.316f, 808.2356f, 1.58825f}
};

class npc_throne_of_the_tides_teleporter : public CreatureScript
{
    enum
    {
        NPC_TELEPORTER_1        = 51395
    };

    struct ai_impl : public ScriptedAI
    {
        ai_impl(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 50331648);
            if (me->GetInstanceScript()->GetData(DATA_SECOND_TUNNEL) == 1)
                DoAction(1);
        }

        void DoAction(int32 action)
        {
            if (action == 1)
            {
                DoCast(me, SPELL_TELEPORTER_VISUAL, true);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            }
        }

        virtual void OnSpellClick(Unit* clicker, bool& /*result*/)
        {
            Position * pos = &teleportPos[me->GetEntry() != NPC_TELEPORTER_1];
            clicker->NearTeleportTo(pos->GetPositionX(), pos->GetPositionY(), pos->GetPositionZ(), 0.0f);
        }
    };

public:
    npc_throne_of_the_tides_teleporter() : CreatureScript("npc_throne_of_the_tides_teleporter") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new ai_impl(creature);
    }
};

class npc_gilgoblin_hunter : public CreatureScript
{
    enum
    {
        SPELL_POISONED_SPEAR        = 76516
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
        }

        void EnterCombat(Unit* who)
        {
            DoCast(who, SPELL_POISONED_SPEAR, false);
        }
    };

public:
    npc_gilgoblin_hunter() : CreatureScript("npc_gilgoblin_hunter") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_faceless_watcher : public CreatureScript
{
    enum
    {
        SPELL_GROUND_POUND          = 76590,
        SPELL_VOID_RIP              = 76604
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            voidTimer = 5000;
            poundTimer = 8000;
        }

        void EnterCombat(Unit* who)
        {
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (voidTimer <= diff)
            {
                DoCast(me, SPELL_VOID_RIP, false);
                voidTimer = urand(15000, 17000);
                poundTimer = 4000;
            } else voidTimer -= diff;

            if (poundTimer)
            {
                if (poundTimer <= diff)
                {
                    if (me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                        return;

                    DoCast(me, SPELL_GROUND_POUND, false);
                    poundTimer = 0;
                } else poundTimer -= diff;
            }

            DoMeleeAttackIfReady();

        }
    private:
        uint32 poundTimer;
        uint32 voidTimer;
    };

public:
    npc_faceless_watcher() : CreatureScript("npc_faceless_watcher") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_nazjar_spirit_witch : public CreatureScript
{
    enum
    {
        SPELL_LIGHTNING_SURGE       = 75992,
        SPELL_CHAIN_LIGHTNING       = 75813
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->m_CombatDistance = 40.0f;
            chainTimer = 2000;
            surgeTimer = 5000;
        }

        void AttackStart(Unit* victim)
        {
            AttackStartCaster(victim, 30.0f);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (chainTimer <= diff)
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;
                DoCastVictim(SPELL_CHAIN_LIGHTNING, false);
                chainTimer = urand(3000, 4000);
            } else chainTimer -= diff;

            if (surgeTimer <= diff)
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;
                DoCastVictim(SPELL_LIGHTNING_SURGE, false);
                surgeTimer = urand(13000, 18000);
            } else surgeTimer -= diff;
        }

    private:
        uint32 chainTimer;
        uint32 surgeTimer;
    };

public:
    npc_nazjar_spirit_witch() : CreatureScript("npc_nazjar_spirit_witch") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

void AddSC_throne_of_the_tides()
{
    new npc_ozumat_cinematic();
    new at_tott_first_tunnel();
    new at_tott_tentacle_right();
    new at_tott_tentacle_left();
    new at_tott_second_tunnel();
    new at_tott_ulthok_room();
    new at_toott_nazjar_gauntlet();
    new npc_throne_of_the_tides_teleporter();
    new npc_gilgoblin_hunter();
    new npc_faceless_watcher();
    new npc_nazjar_spirit_witch();
}

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

enum
{
    ACTION_PORTAL_OPENED             = -1,
    ACTION_SUMMON_MINION             = -2,
    ACTION_DESPAWN                   = -3,
};

const Position PortalSpawnPos[5]=
{
    {-534.2986f, 27.90278f, 343.99f, 5.60250f},
    {-476.3125f, 27.87153f, 343.99f, 3.66519f},
    {-538.6979f, -8.96875f, 343.98f, 0.52359f},
    {-504.5712f, -15.3958f, 344.03f, 1.62315f},
    {-469.1267f, -8.63020f, 343.98f, 2.40855f},
};

class boss_setesh : public CreatureScript
{
    public:
        boss_setesh() : CreatureScript("boss_setesh") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_SETESH) { }

            enum
            {
                EVENT_REIGN_OF_CHAOS            = 1,
                EVENT_ACTIVATE_CHAOS_PORTAL     = 2,
                EVENT_CHAOS_BOLT                = 3,
                EVENT_CHAOS_BLAST               = 4,
                EVENT_SEED_OF_CHAOS             = 5,

                SPELL_CHAOS_BOLT                = 77069,
                SPELL_SEED_OF_CHAOS_VISUAL      = 76865,
                SPELL_SEED_OF_CHAOS_SUMMON      = 76888,
                SPELL_SEED_OF_CHAOS_DAMAGE      = 76870,
                SPELL_CHAOS_BLAST_SUMMON        = 76674,
                SPELL_CHAOS_BLAST_VISUAL        = 76676,

                SPELL_CHAOS_BURN                = 77128,
                SPELL_CHANNEL_CHAOS_PORTAL      = 76784,
                SPELL_NIGHTMARE_PORTAL_VISUAL   = 76714,
                SPELL_REIGN_OF_CHAOS            = 77023,

                NPC_CHAOS_PORTAL                = 41055,
                NPC_CHAOS_BLAST                 = 41041,

                NPC_CHAOS_SEED                  = 41126,

                SETESH_YELL_DIED                = 0,
                SETESH_YELL_START               = 1,
                SETESH_YELL_EVENT               = 2,
                SETESH_YELL_KILL_PLAYER         = 3,

                ACTION_OPEN_PORTAL              = 1,
            };

            GuidVector portalsGUID;
            ObjectGuid currentPortalGUID;
            bool moving;

            void Reset()
            {
                _Reset();
                DespawPortals();
                moving = false;
                currentPortalGUID.Clear();
                me->SetReactState(REACT_DEFENSIVE);
            }

            void DespawPortals()
            {
                for (GuidVector::const_iterator itr = portalsGUID.begin(); itr != portalsGUID.end(); ++itr)
                    if (Creature* portal = Unit::GetCreature(*me, (*itr)))
                        if (portal->IsAIEnabled())
                            portal->AI()->DoAction(ACTION_DESPAWN);

                portalsGUID.clear();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_OPEN_PORTAL:
                        {
                            if (Creature* portal = Unit::GetCreature(*me, currentPortalGUID))
                            {
                                Talk(SETESH_YELL_EVENT);
                                portal->RemoveAllAuras();
                                me->CastSpell(portal, SPELL_CHANNEL_CHAOS_PORTAL, false);
                            }
                        }
                        break;
                    case ACTION_PORTAL_OPENED:
                        moving = false;
                        me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
                        events.ScheduleEvent(EVENT_ACTIVATE_CHAOS_PORTAL, 30000);
                        break;
                }
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SETESH_YELL_KILL_PLAYER);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(SETESH_YELL_START);
                events.ScheduleEvent(EVENT_CHAOS_BOLT, 0);
                events.ScheduleEvent(EVENT_CHAOS_BLAST, 3000);
                events.ScheduleEvent(EVENT_ACTIVATE_CHAOS_PORTAL, 5000);
                events.ScheduleEvent(EVENT_SEED_OF_CHAOS, urand(10000, 50000));
                events.ScheduleEvent(EVENT_REIGN_OF_CHAOS, urand(10000, 50000));

                for (int i = 0; i < 5; ++i)
                    if (Creature* portal = me->SummonCreature(NPC_CHAOS_PORTAL, PortalSpawnPos[i]))
                        portalsGUID.push_back(portal->GetGUID());
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_CHAOS_PORTAL:
                        return;
                    case NPC_CHAOS_BLAST:
                        me->CastSpell(summoned, SPELL_CHAOS_BLAST_VISUAL, false);
                        break;
                }

                summons.Summon(summoned);
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
                Talk(SETESH_YELL_DIED);
                DespawPortals();
            }

            void SelectPortal()
            {
                std::random_shuffle(portalsGUID.begin(), portalsGUID.end());

                for (GuidVector::const_iterator itr = portalsGUID.begin(); itr != portalsGUID.end(); ++itr)
                {
                    if ((*itr) != currentPortalGUID)
                    {
                        if (Creature* portal = Unit::GetCreature(*me, (*itr)))
                        {
                            if (!(portal->HasAura(SPELL_CHAOS_BURN) || portal->HasAura(SPELL_NIGHTMARE_PORTAL_VISUAL)))
                            {
                                currentPortalGUID = (*itr);
                                return;
                            }
                        }
                    }
                }

                currentPortalGUID.Clear();
                return;
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || moving)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_REIGN_OF_CHAOS:
                            me->CastSpell(me, SPELL_REIGN_OF_CHAOS, false);
                            events.ScheduleEvent(EVENT_REIGN_OF_CHAOS, urand(10000, 50000));
                            break;
                        case EVENT_ACTIVATE_CHAOS_PORTAL:
                            {
                                me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN);
                                SelectPortal();

                                if (Creature* portal = Unit::GetCreature(*me, currentPortalGUID))
                                {
                                    moving = true;
                                    float _x, _y, x, y, z = portal->GetPositionZ();
                                    me->GetPosition(_x, _y);
                                    portal->GetNearPoint2D(x, y, 15.0f, portal->GetAngle(_x, _y));
                                    me->GetMotionMaster()->MovePoint(0, x, y, z);
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OPEN_PORTAL), me->m_Events.CalculateTime(me->GetSplineDuration()));
                                }
                            }
                            break;
                        case EVENT_CHAOS_BLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_CHAOS_BLAST_SUMMON, false);

                                events.ScheduleEvent(EVENT_CHAOS_BLAST, urand(20000, 30000));
                            }
                            break;
                        case EVENT_SEED_OF_CHAOS:
                            events.ScheduleEvent(EVENT_SEED_OF_CHAOS, urand(10000, 50000));
                            me->CastSpell((Unit*)NULL, SPELL_SEED_OF_CHAOS_SUMMON, false, NULL, NULL, me->GetGUID());
                            break;
                        case EVENT_CHAOS_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_CHAOS_BOLT, false);

                                events.ScheduleEvent(EVENT_CHAOS_BOLT, 3000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_setesh_reign_of_chaos : public CreatureScript
{
    public:
        npc_setesh_reign_of_chaos() : CreatureScript("npc_setesh_reign_of_chaos") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DESPAWN               = 1,
                SPELL_REIGN_OF_CHAOS_DAMAGE = 77213,
            };

            EventMap events;

            void InitializeAI()
            {
                events.ScheduleEvent(EVENT_DESPAWN, 5000);
                me->CastSpell(me, 77026, false);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_DESPAWN)
                {
                    me->CastSpell(me, SPELL_REIGN_OF_CHAOS_DAMAGE, false);
                    me->RemoveAllAuras();
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_setesh_chaos_blast : public CreatureScript
{
    public:
        npc_setesh_chaos_blast() : CreatureScript("npc_setesh_chaos_blast") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ACTIVATED     = 1,
                SPELL_CHAOS_BLAST   = 76681,
            };

            EventMap events;

            void InitializeAI()
            {
                events.ScheduleEvent(EVENT_ACTIVATED, 7000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ACTIVATED)
                    me->CastSpell(me, SPELL_CHAOS_BLAST, false);
            }
        };
};

class npc_setesh_seed_of_chaos : public CreatureScript
{
    public:
        npc_setesh_seed_of_chaos() : CreatureScript("npc_setesh_seed_of_chaos") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ACTIVATED             = 1,
                EVENT_CHECK_PLAYER_DIST     = 2,

                SPELL_SEED_OF_CHAOS_VISUAL  = 76865,
                SPELL_SEED_OF_CHAOS_DAMAGE  = 76870,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetInCombatWithZone();
                me->SetDisableGravity(true);
                events.ScheduleEvent(EVENT_ACTIVATED, 2000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ACTIVATED:
                            {
                                me->SetDisableGravity(false);
                                me->GetMotionMaster()->MoveFall();
                                events.ScheduleEvent(EVENT_CHECK_PLAYER_DIST, 3000);
                            }
                            break;
                        case EVENT_CHECK_PLAYER_DIST:
                            {
                                if (Unit* target = me->SelectNearestPlayer(1.5f))
                                {
                                    me->CastSpell(target, SPELL_SEED_OF_CHAOS_DAMAGE, false);
                                    me->RemoveAura(SPELL_SEED_OF_CHAOS_VISUAL);
                                    me->DespawnOrUnsummon(2000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_CHECK_PLAYER_DIST, 250);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_setesh_chaos_portal : public CreatureScript
{
    public:
        npc_setesh_chaos_portal() : CreatureScript("npc_setesh_chaos_portal") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_ACTIVATED                 = 1,
                EVENT_SUMMON_MINION             = 2,
                EVENT_MINION_SUMMONED           = 3,
                EVENT_DEACTIVATED               = 4,

                SPELL_NIGHTMARE_PORTAL_VISUAL   = 76714,
                SPELL_CHAOS_PORTAL              = 77607,

                NPC_ADD_STALKER                 = 41479,
                NPC_VOID_WURM                   = 41212,
                NPC_VOID_SEEKER                 = 41148,
                NPC_VOID_SENTINEL               = 41208,
            };

            SummonList summons;
            EventMap events;
            ObjectGuid stalkerGUID;
            uint8 minionId;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
                stalkerGUID.Clear();
                minionId = 0;
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
                summoned->SetInCombatWithZone();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    events.ScheduleEvent(EVENT_DEACTIVATED, 500);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PORTAL_OPENED:
                        {
                            stalkerGUID.Clear();
                            minionId = 0;
                            events.Reset();
                            me->CastSpell(me, SPELL_NIGHTMARE_PORTAL_VISUAL, false);
                            events.ScheduleEvent(EVENT_ACTIVATED, 1000);

                            if (IsHeroic())
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case ACTION_DESPAWN:
                        summons.DespawnAll();
                        me->DespawnOrUnsummon();
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ACTIVATED:
                            {
                                events.ScheduleEvent(EVENT_SUMMON_MINION, 500);

                                if (Creature* Stalker = me->SummonCreature(NPC_ADD_STALKER, *me))
                                    stalkerGUID = Stalker->GetGUID();
                            }
                            break;
                        case EVENT_SUMMON_MINION:
                            {
                                if (Creature* Stalker = Unit::GetCreature(*me, stalkerGUID))
                                    Stalker->CastSpell(me, SPELL_CHAOS_PORTAL, false);

                                ++minionId;
                                events.ScheduleEvent(EVENT_MINION_SUMMONED, 2000);
                            }
                            break;
                        case EVENT_MINION_SUMMONED:
                            {
                                switch (minionId)
                                {
                                    case 1:
                                        {
                                            if (IsHeroic())
                                            {
                                                me->SummonCreature(NPC_VOID_SENTINEL, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);
                                                events.ScheduleEvent(EVENT_SUMMON_MINION, 6000);
                                            }
                                            else
                                            {
                                                for (int i = 0; i < 2; ++i)
                                                    me->SummonCreature(NPC_VOID_WURM, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);

                                                events.ScheduleEvent(EVENT_SUMMON_MINION, 12000);
                                            }
                                        }
                                        break;
                                    case 2:
                                        {
                                            if (IsHeroic())
                                            {
                                                for (int i = 0; i < 2; ++i)
                                                    me->SummonCreature(NPC_VOID_WURM, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);

                                                events.ScheduleEvent(EVENT_SUMMON_MINION, 10000);
                                            }
                                            else
                                            {
                                                events.ScheduleEvent(EVENT_SUMMON_MINION, 15000);
                                                me->SummonCreature(NPC_VOID_SEEKER, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);
                                            }
                                        }
                                        break;
                                    case 3:
                                        {
                                            if (IsHeroic())
                                            {
                                                me->SummonCreature(NPC_VOID_SEEKER, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);
                                                events.ScheduleEvent(EVENT_SUMMON_MINION, 15000);
                                            }
                                            else
                                            {
                                                me->SummonCreature(NPC_VOID_SENTINEL, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);
                                                events.ScheduleEvent(EVENT_DEACTIVATED, 3000);
                                            }
                                        }
                                        break;
                                    case 4:
                                        {
                                            if (urand(0, 1))
                                                me->SummonCreature(NPC_VOID_SENTINEL, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);
                                            else
                                                for (int i = 0; i < 2; ++i)
                                                    me->SummonCreature(NPC_VOID_WURM, *me, TEMPSUMMON_CORPSE_DESPAWN, 5000);

                                            --minionId;
                                            events.ScheduleEvent(EVENT_SUMMON_MINION, 15000);
                                        }
                                        break;
                                }
                            }
                            break;
                        case EVENT_DEACTIVATED:
                            {
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                me->RemoveAura(SPELL_NIGHTMARE_PORTAL_VISUAL);
                                summons.DespawnEntry(NPC_ADD_STALKER);
                                stalkerGUID.Clear();
                                minionId = 0;
                                events.Reset();
                            }
                            break;
                    }
                }
            }
        };
};

class spell_setesh_summon_seed_of_chaos : public SpellScriptLoader
{
    public:
        spell_setesh_summon_seed_of_chaos() : SpellScriptLoader("spell_setesh_summon_seed_of_chaos") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                static Position const offset = {0.0f, 0.0f, 15.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_setesh_channel_chaos_portal : public SpellScriptLoader
{
    public:
        spell_setesh_channel_chaos_portal() : SpellScriptLoader("spell_setesh_channel_chaos_portal") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster && caster->IsAIEnabled() && target->IsAIEnabled())
                {
                    caster->GetAI()->DoAction(ACTION_PORTAL_OPENED);
                    target->GetAI()->DoAction(ACTION_PORTAL_OPENED);
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_setesh_reign_of_chaos : public SpellScriptLoader
{
    public:
        spell_setesh_reign_of_chaos() : SpellScriptLoader("spell_setesh_reign_of_chaos") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Trigger(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetCaster(), GetSpellInfo()->Effects[effIndex].TriggerSpell, false);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::Trigger, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_setesh()
{
    new boss_setesh();
    new npc_setesh_reign_of_chaos();
    new npc_setesh_chaos_blast();
    new npc_setesh_seed_of_chaos();
    new npc_setesh_chaos_portal();

    new spell_setesh_channel_chaos_portal();
    new spell_setesh_summon_seed_of_chaos();
    new spell_setesh_reign_of_chaos();
}

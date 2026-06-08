#include "bastion_of_twilight.h"
#include "ScriptPCH.h"

enum Spells
{
    SPELL_BIND_WILL             = 83432,
    SPELL_FRENZIED_ASSAULT      = 83693,
    SPELL_FURIOUS_ROAR          = 83710,
    SPELL_MALEVOLENT_STRIKES    = 39171,
    SPELL_SHADOW_WRAPPED        = 83952,
    SPELL_SHADOW_NOVA           = 83703,
    SPELL_DRAGONS_VENGEANCE     = 87683,
    // Nether Scion
    SPELL_NETHER_BLINDNESS      = 83611,
    // Whelps
    SPELL_ATROPHIC_POISON       = 83609,
    // Slate Dragon
    SPELL_STONE_TOUCH           = 83603,
    SPELL_STONE_GRIP            = 84593,
    SPELL_PARALYSIS             = 84030,
    // Storm Rider
    SPELL_CYCLONE_WINDS         = 84092,
    // Time Warden
    SPELL_TIME_DILATION         = 83601,
    // Proto-Behemoth
    SPELL_FIREBALL              = 61909,
    SPELL_CHAIN                 = 83487,
    SPELL_UNRESPONSIVE          = 86003
};

enum Events
{
    EVENT_FURIOUS_ROAR          = 1,
    EVENT_SHADOW_NOVA,
    EVENT_ENRAGE,
    EVENT_BIND_WHELPS,
};

enum Entities
{
    NPC_TIME_WARDEN             = 44797,
    NPC_NETHER_SCION            = 44645,
    NPC_STORM_RIDER             = 44650,
    NPC_SLATE_DRAGON            = 44652,

    NPC_SWAP_TIME_WARDEN        = 44653,
    NPC_SWAP_NETHER_SCION       = 44828,
    NPC_SWAP_STORM_RIDER        = 44826,
    NPC_SWAP_SLATE_DRAGON       = 44829,

    NPC_SPIKE                   = 44765,
    NPC_PROTO_BEHEMOTH          = 44687,
    NPC_ORPHANED_WHELP          = 44641,
    GO_WHELP_CAGE               = 205087,
};

enum Misc
{
    MAX_DRAKES                  = 5,
    MAX_WHELPS                  = 8,
    MAX_DRAKE_SEQUENCES         = 10,

    FACTION_HOSTILE             = 14,
    ACTION_ENABLE_BLAST         = 1,
    ACTION_ENABLE_BARRAGE       = 2,
    ACTION_ENTER_COMBAT         = 3,
};

enum Text
{
    SAY_AGGRO,
    SAY_SLAY,
    SAY_BIND_WILL,
    SAY_ROAR
};

static const uint32 DRAKE_HELPER[MAX_DRAKES] = {NPC_TIME_WARDEN, NPC_NETHER_SCION, NPC_STORM_RIDER, NPC_SLATE_DRAGON, GO_WHELP_CAGE};
static const uint32 DRAKE_SWAP_HELPER[MAX_DRAKES] = {NPC_SWAP_TIME_WARDEN, NPC_SWAP_NETHER_SCION, NPC_SWAP_STORM_RIDER, NPC_SWAP_SLATE_DRAGON, 0};
static const Position drakePos[MAX_DRAKES] =
{
    {-353.179f, -700.667f, 888.1903f, 5.532694f},
    {-280.118f, -659.385f, 888.1883f, 1.675516f},
    {-318.705f, -722.688f, 888.1913f, 3.193953f},
    {-279.111f, -680.594f, 888.1913f, 3.106686f},
    {-346.672f, -723.26f,  888.106f,  5.532695f}
};

static const Position whelpPos[MAX_WHELPS] =
{
    {-347.578f, -717.302f, 891.7633f, 1.047198f},
    {-350.564f, -721.663f, 891.7633f, 1.012291f},
    {-350.571f, -725.417f, 891.7633f, 1.064651f},
    {-344.839f, -720.163f, 891.7643f, 1.082104f},
    {-346.434f, -724.049f, 891.7643f, 1.099557f},
    {-347.08f,  -728.128f, 891.7643f, 1.117011f},
    {-340.75f,  -722.476f, 891.7643f, 1.169371f},
    {-342.002f, -726.528f, 891.7643f, 1.169371f},
};

static const Position behemothPos = {-265.891f, -740.023f, 907.3633f, 2.338741f};
static const Position whelpMovePos = {-334.232574f, -709.222290f, 888.095886f, 0.0f};

// 10 possible drake sequences, we will use week number to find the one we need
static const uint32 drakeSequences[MAX_DRAKE_SEQUENCES][MAX_DRAKES] =
{
    {2, 3, 4, 0, 1}, // storm rider, slate dragon, go whelp cage
    {1, 3, 4, 0, 2}, // nether scion, slate dragon, go whelp cage
    {1, 2, 4, 0, 3}, // nether scion, storm rider, go whelp cage
    {1, 2, 3, 0, 4}, // nether scion, storm rider, slate dragon
    {0, 3, 4, 1, 2}, // time warden, slate dragon, go whelp cage
    {0, 2, 4, 1, 3}, // time warden, storm rider, go whelp cage
    {0, 2, 3, 1, 4}, // time warden, storm rider, slate dragon
    {0, 1, 4, 2, 3}, // time warden, nether scion, go whelp cage
    {0, 1, 3, 2, 4}, // time warden, nether scion, slate dragon
    {0, 1, 2, 3, 4}  // time warden, nether scion, storm rider
};

class boss_halfus_wyrmbreaker : public CreatureScript
{
    struct boss_halfus_wyrmbreakerAI : public BossAI
    {
        class BindWillEvent : public BasicEvent
        {
            ObjectGuid dragonGUID;
            Creature * _me;

        public:
            BindWillEvent(ObjectGuid dragon, Creature * me) : BasicEvent(), dragonGUID(dragon), _me(me) { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
            {
                _me->AI()->Talk(SAY_BIND_WILL, dragonGUID);
                if (Creature* dragon = _me->GetCreature(*_me, dragonGUID))
                {
                    switch(dragon->GetEntry())
                    {
                    case NPC_SWAP_TIME_WARDEN:
                        dragon->CastSpell(dragon, SPELL_TIME_DILATION, true);
                        break;
                    case NPC_SWAP_NETHER_SCION:
                        dragon->CastSpell(dragon, SPELL_NETHER_BLINDNESS, true);
                        break;
                    case NPC_SWAP_STORM_RIDER:
                        dragon->CastSpell(dragon, SPELL_CYCLONE_WINDS, true);
                        break;
                    case NPC_SWAP_SLATE_DRAGON:
                        dragon->CastSpell(dragon, SPELL_STONE_TOUCH, true);
                        break;
                    }

                    _me->CastSpell(dragon, SPELL_BIND_WILL, true);
                    dragon->SetInCombatWithZone();
                }
                return true;
            }
        };

        class TriggerFlightEvent : public BasicEvent
        {
            Creature* _me;

        public:
            TriggerFlightEvent(Creature* me) : BasicEvent(), _me(me) { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
            {
                _me->SetHover(true);
                _me->SendMovementSetSplineAnim(Movement::FlyToGround);
                _me->SetDisableGravity(true);
                _me->SendSetPlayHoverAnim(true);
                _me->SendMovementSetSplineAnim(Movement::FlyToGround);
                return true;
            }
        };

        boss_halfus_wyrmbreakerAI(Creature* creature) : BossAI(creature, DATA_HALFUS), permSummons(me)
        {
            initTimer = 5000;
            maxActiveDrakes = IsHeroic() ? 5 : 3;
        }

        void Reset()
        {
            roarCnt = 0;
            whelpCnt = 0;
            me->SetHealth(me->GetMaxHealth());
            _Reset();

            if (!initTimer)
            {
                for (int i=0; i<maxActiveDrakes; ++i)
                {
                    switch(drakes[i])
                    {
                    case NPC_NETHER_SCION:
                        DoCast(me, SPELL_FRENZIED_ASSAULT, true);
                        break;
                    case NPC_STORM_RIDER:
                        DoCast(me, SPELL_SHADOW_WRAPPED, true);
                        events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(10000, 15000));
                        break;
                    case NPC_SLATE_DRAGON:
                        DoCast(me, SPELL_MALEVOLENT_STRIKES, true);
                        break;
                        // Affects Proto-Behemoth
                    case GO_WHELP_CAGE:
                        {
                            EntryCheckPredicate pred(NPC_PROTO_BEHEMOTH);
                            permSummons.DoAction(ACTION_ENABLE_BLAST, pred);
                        }
                        break;
                    case NPC_TIME_WARDEN:
                        {
                            EntryCheckPredicate pred(NPC_PROTO_BEHEMOTH);
                            permSummons.DoAction(ACTION_ENABLE_BARRAGE, pred);
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo *spell)
        {
            if (Spell * curSpell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                if(curSpell->GetSpellInfo()->Id == sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_SHADOW_NOVA, me))
                    for (uint8 i = 0; i < 3; ++i)
                        if (spell->Effects[i].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                            me->InterruptSpell(CURRENT_GENERIC_SPELL, false);
        }

        void JustReachedHome()
        {
            for (int i=0; i<MAX_DRAKES; ++i)
            {
                if(drakeGUIDs[i].IsCreature())
                {
                    if(Creature* creature = me->GetCreature(*me, drakeGUIDs[i]))
                    {
                        if(creature->isDead())
                        {
                            creature->Respawn(true);
                        }
                    }
                }
                else
                    if (GameObject * go = me->GetMap()->GetGameObject(drakeGUIDs[i]))
                        if (i < maxActiveDrakes)
                            go->SetGoState(GO_STATE_READY);
            }

            for(int i=0; i<MAX_WHELPS; ++i)
                me->SummonCreature(NPC_ORPHANED_WHELP, whelpPos[i]);
        }

        uint8 GetWeekNumber()
        {
            time_t t1;
            ::time(&t1);
            tm* t = localtime(&t1);
            char timebuf[64];
            if (strftime(timebuf, sizeof(timebuf), "%W", t) != 0)
                return atoi(timebuf);
            return 0;
        }

        void InitDrakes()
        {
            uint8 weekNr = GetWeekNumber()%MAX_DRAKE_SEQUENCES;
            for (int i = 0; i < MAX_DRAKES; ++i)
                drakes[i] = drakeSequences[weekNr][i];

            if (Creature* creature = me->SummonCreature(NPC_PROTO_BEHEMOTH, behemothPos))
            {
                creature->SetCanFly(true);
                creature->SetDisableGravity(true);
                creature->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            }

            for (int i=0; i<MAX_DRAKES; ++i)
            {
                if (DRAKE_HELPER[drakes[i]] == GO_WHELP_CAGE)
                {
                    if (GameObject * go = me->SummonGameObject(DRAKE_HELPER[drakes[i]], drakePos[drakes[i]].GetPositionX(), drakePos[drakes[i]].GetPositionY(), drakePos[drakes[i]].GetPositionZ(), drakePos[drakes[i]].GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 0))
                    {
                        me->RemoveGameObject(go, false);
                        drakeGUIDs.push_back(go->GetGUID());
                        // guid of a hostile creature makes the GO non-interactable
                        if(i < maxActiveDrakes)
                            go->SetUInt64Value(OBJECT_FIELD_CREATED_BY, 0);
                        else
                            go->SetUInt32Value(GAMEOBJECT_FACTION, 14);
                        go->SetUserData(me->GetGUID());
                    }
                }
                else
                {
                    if (Creature* creature = me->SummonCreature(DRAKE_HELPER[drakes[i]], drakePos[drakes[i]]))
                    {
                        drakeGUIDs.push_back(creature->GetGUID());
                        if (i < maxActiveDrakes)
                        {
                            creature->SetEntry(DRAKE_SWAP_HELPER[drakes[i]]);
                            creature->AI()->SetData(0, DRAKE_SWAP_HELPER[drakes[i]]);
                            creature->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                            //creature->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            std::list<Creature*> cList;
                            creature->GetCreatureListWithEntryInGrid(cList, NPC_SPIKE, 15.0f);
                            for (std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                                (*itr)->CastSpell(creature, SPELL_CHAIN, true);
                        }
                        else
                            creature->CastSpell(creature, SPELL_UNRESPONSIVE, true);
                    }
                }
                drakes[i] = DRAKE_HELPER[drakes[i]];
            }

            Reset();

            for(int i=0; i<MAX_WHELPS; ++i)
                me->SummonCreature(NPC_ORPHANED_WHELP, whelpPos[i]);
        }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_ENRAGE, 360000);
            EntryCheckPredicate pred(NPC_PROTO_BEHEMOTH);
            permSummons.DoAction(ACTION_ENTER_COMBAT, pred);
            _EnterCombat();
        }

        void JustSummoned(Creature* summon)
        {
            if(summon->GetEntry() == NPC_ORPHANED_WHELP)
                BossAI::JustSummoned(summon);
            else
                permSummons.Summon(summon);
            summon->SetCorpseDelay(DAY);
        }

        void JustDied(Unit* )
        {
            _JustDied();
            permSummons.DespawnAll();
        }

        void KilledUnit(Unit*)
        {
            Talk(SAY_SLAY);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*who*/)
        {
            switch(summoned->GetEntry())
            {
            case NPC_ORPHANED_WHELP:
                ++whelpCnt;
                if(whelpCnt != MAX_WHELPS)
                    return;
            case NPC_SWAP_NETHER_SCION:
            case NPC_SWAP_STORM_RIDER:
            case NPC_SWAP_SLATE_DRAGON:
            case NPC_SWAP_TIME_WARDEN:
                summoned->CastSpell(summoned, SPELL_DRAGONS_VENGEANCE, true);
                break;
            default:
                break;
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!roarCnt && me->HealthBelowPctDamaged(50, damage))
            {
                ++roarCnt;
                events.DelayEvents(18000);
                events.ScheduleEvent(EVENT_FURIOUS_ROAR, 500);
            }
        }

        void SetGUID(ObjectGuid guid, int32)
        {
            int i=0;
            for (; i<maxActiveDrakes; ++i)
                if (guid == drakeGUIDs[i])
                    break;

            if (i >= maxActiveDrakes)
                return;

            if(!me->IsInCombat())
                me->SetInCombatWithZone();

            if (guid.IsCreature())
            {
                Creature* creature = me->GetCreature(*me, guid);
                if (!creature)
                    return;

                creature->RemoveAurasDueToSpell(SPELL_CHAIN);

                //switch(drakes[i])
                //{
                //case NPC_TIME_WARDEN:
                //    creature->CastSpell(creature, SPELL_TIME_DILATION, true);
                //    break;
                //case NPC_NETHER_SCION:
                //    creature->CastSpell(creature, SPELL_NETHER_BLINDNESS, true);
                //    break;
                //case NPC_STORM_RIDER:
                //    creature->CastSpell(creature, SPELL_CYCLONE_WINDS, true);
                //    break;
                //case NPC_SLATE_DRAGON:
                //    creature->CastSpell(creature, SPELL_STONE_TOUCH, true);
                //    break;
                //}

                creature->SetDisableGravity(true);
                creature->SendSetPlayHoverAnim(true);
                creature->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);

                Movement::MoveSplineInit init(creature);
                init.MoveTo(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ() + creature->GetFloatValue(UNIT_FIELD_HOVERHEIGHT), false, true);
                init.SetAnimation(Movement::FlyToGround);
                //init.SetVelocity(20.0f);
                init.SetSmooth();
                init.SetWalk(true);
                init.SetFly();
                init.Launch();
                creature->AddUnitMovementFlag(MOVEMENTFLAG_HOVER);

                me->m_Events.AddEvent(new BindWillEvent(guid, me), me->m_Events.CalculateTime(5000));
            }else
            {
                if (GameObject * go = me->GetMap()->GetGameObject(guid))
                {
                    std::list<Creature*> cList;
                    go->GetCreatureListWithEntryInGrid(cList, NPC_ORPHANED_WHELP, 20.0f);
                    if (cList.empty())
                        return;
                    for (std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                    {
                        Position pos = whelpMovePos;
                        me->MovePosition(pos, 10.0f * (float)rand_norm(), (float)rand_norm() * static_cast<float>(2 * M_PI));
                        (*itr)->GetMotionMaster()->Clear();
                        (*itr)->GetMotionMaster()->MovePoint(0, pos);
                        events.ScheduleEvent(EVENT_BIND_WHELPS, 5000);
                    }
                }
            }
        }

        bool sOnDummyEffect(Unit* /*caster*/, uint32 spellId, SpellEffIndex /*effIndex*/)
        {
            if (spellId == SPELL_STONE_TOUCH)
                DoCast(me, SPELL_PARALYSIS, true);
            return true;
        }

        void UpdateAI(uint32 diff)
        {
            if (initTimer)
            {
                if (initTimer <= diff)
                {
                    initTimer = 0;
                    InitDrakes();
                }else initTimer -= diff;
            }

            if (!UpdateVictim() || !CheckInRoom())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                case EVENT_SHADOW_NOVA:
                    DoCast(me, SPELL_SHADOW_NOVA);
                    events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(12000, 15000));
                    break;
                case EVENT_ENRAGE:
                    DoCast(me, SPELL_BERSERK);
                    break;
                case EVENT_FURIOUS_ROAR:
                    DoCast(me, SPELL_FURIOUS_ROAR);
                    if (roarCnt < 3)
                    {
                        ++roarCnt;
                        Talk(SAY_ROAR);
                        events.ScheduleEvent(EVENT_FURIOUS_ROAR, 3000);
                    }
                    else
                    {
                        roarCnt = 1;
                        events.ScheduleEvent(EVENT_FURIOUS_ROAR, urand(20000, 22000));
                    }
                    break;
                case EVENT_BIND_WHELPS:
                    {
                        std::list<Creature*> cList;
                        me->GetCreatureListWithEntryInGrid(cList, NPC_ORPHANED_WHELP, 100.0f);
                        if (cList.empty())
                            return;
                        for (std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                        {
                            (*itr)->CastSpell(*itr, SPELL_ATROPHIC_POISON, true);
                            DoCast(*itr, SPELL_BIND_WILL, true);
                            (*itr)->SetInCombatWithZone();
                        }
                    }
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        uint8 maxActiveDrakes;
        uint32 initTimer;
        uint8 whelpCnt;
        uint8 roarCnt;
        GuidVector drakeGUIDs;
        uint32 drakes[MAX_DRAKES];
        SummonList permSummons;
    };

public:
    boss_halfus_wyrmbreaker() : CreatureScript("boss_halfus_wyrmbreaker") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_halfus_wyrmbreakerAI(creature);
    }
};

class npc_proto_behemoth : public CreatureScript
{
    enum
    {
        SPELL_FIREBALL                  = 86058,
        SPELL_FIREBALL_BUFF             = 83862,
        SPELL_FIREBALL_BARRAGE          = 83706,
        SPELL_SCORCHING_BREATH          = 83707,
        SPELL_DANCING_FLAMES            = 84106, // Fireball Barrage buff
        SPELL_SUPERHEATED_BREATH        = 83956, // Scorching Breath buff
        EVENT_FIREBALL_BARRAGE          = 1,
        EVENT_SCORCHING_BREATH,
        EVENT_FIREBALL
    };

    struct npc_proto_behemothAI : public ScriptedAI
    {
        npc_proto_behemothAI(Creature* creature) : ScriptedAI(creature)
        {
            SetCombatMovement(false);
            enableBreath = false;
            enableBarrage = false;
        }

        void Reset()
        {
            me->SetHover(true);
            events.Reset();
            if (enableBreath)
                DoCast(me, SPELL_SUPERHEATED_BREATH, true);
            if (enableBarrage)
                DoCast(me, SPELL_DANCING_FLAMES, true);
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_ENABLE_BLAST)
            {
                enableBreath = true;
                DoCast(me, SPELL_SUPERHEATED_BREATH, true);
            }
            else if (action == ACTION_ENABLE_BARRAGE)
            {
                enableBarrage = true;
                DoCast(me, SPELL_DANCING_FLAMES, true);
            }
            else if (action == ACTION_ENTER_COMBAT)
            {
                me->setActive(true);
                me->SetInCombatWithZone();
            }
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_FIREBALL, urand(5000, 8000));
            if (enableBarrage)
                events.ScheduleEvent(EVENT_FIREBALL_BARRAGE, urand(12000, 15000));
            if (enableBreath)
                events.ScheduleEvent(EVENT_SCORCHING_BREATH, urand(10000, 12000));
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
                switch(eventId)
                {
                case EVENT_FIREBALL:
                    if(Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                    {
                        me->SetTarget(target->GetGUID());
                        DoCast(target, me->HasAura(SPELL_TIME_DILATION) ? SPELL_FIREBALL_BUFF : SPELL_FIREBALL, false);
                    }
                    events.ScheduleEvent(EVENT_FIREBALL, 3000);
                    break;
                case EVENT_FIREBALL_BARRAGE:
                    DoCast(me, SPELL_FIREBALL_BARRAGE);
                    events.ScheduleEvent(EVENT_FIREBALL_BARRAGE, urand(15000, 20000));
                    break;
                case EVENT_SCORCHING_BREATH:
                    me->SetTarget(ObjectGuid::Empty);
                    me->SetOrientation(me->GetHomePosition().GetOrientation());
                    DoCast(me, SPELL_SCORCHING_BREATH, false);
                    events.DelayEvents(3000);
                    events.ScheduleEvent(EVENT_SCORCHING_BREATH, urand(25000, 28000));
                    break;
                }
            }
        }
    private:
        EventMap events;
        bool enableBreath;
        bool enableBarrage;
    };

public:
    npc_proto_behemoth() : CreatureScript("npc_proto_behemoth") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_proto_behemothAI(creature);
    }
};

class spell_halfus_fireball : public SpellScriptLoader
{
    enum
    {
        SPELL_FIREBALL_BARRAGE          = 83720,
        SPELL_FIREBALL_BARRAGE_BUFF     = 83733,
    };

    class spell_halfus_fireball_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_halfus_fireball_SpellScript)

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target)
                return;

            caster->CastSpell(target, caster->HasAura(SPELL_TIME_DILATION) ? SPELL_FIREBALL_BARRAGE_BUFF : SPELL_FIREBALL_BARRAGE, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_halfus_fireball_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
public:
    spell_halfus_fireball() : SpellScriptLoader("spell_halfus_fireball") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_halfus_fireball_SpellScript();
    }
};

class npc_halfus_dragon : public CreatureScript
{
    struct npc_halfus_dragonAI : public ScriptedAI
    {
        npc_halfus_dragonAI(Creature* creature) : ScriptedAI(creature)
        {
            entry = 0;
        }

        void EnterEvadeMode()
        {
            DisableFlight();
            ScriptedAI::EnterEvadeMode();
        }

        void SetData(uint32, uint32 data)
        {
            entry = data;
        }

        void JustReachedHome()
        {
            me->SetEntry(entry);
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            std::list<Creature*> cList;
            me->GetCreatureListWithEntryInGrid(cList, NPC_SPIKE, 15.0f);
            for (std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                (*itr)->CastSpell(me, SPELL_CHAIN, true);
        }

        void DisableFlight()
        {
            me->SetDisableGravity(false);
            me->SendSetPlayHoverAnim(false);
            me->SetHover(false);
            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
        }

        void IsSummonedBy(Unit *)
        {
            pos.Relocate(*me);
        }

        void JustDied(Unit* killer)
        {
            DisableFlight();
            ScriptedAI::JustDied(killer);
        }

        void JustRespawned()
        {
            me->SetHomePosition(pos);
            me->GetMotionMaster()->MoveTargetedHome();
        }
    private:
        uint32 entry;
        Position pos;
    };
public:
    npc_halfus_dragon() : CreatureScript("npc_halfus_dragon") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_halfus_dragonAI(creature);
    }
};

class spell_halfus_free_dragon : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            if (!target)
                return;

            if (TempSummon * temp = target->ToTempSummon())
                if (Unit* owner = temp->GetSummoner())
                    owner->ToCreature()->AI()->SetGUID(target->GetGUID());
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };
public:
    spell_halfus_free_dragon() : SpellScriptLoader("spell_halfus_free_dragon") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class go_halfus_whelp_cage : public GameObjectScript
{
    bool OnGossipHello(Player* /*player*/, GameObject* go)
    {
        if (Creature* summoner = go->GetMap()->GetCreature(go->GetUserData()))
            summoner->AI()->SetGUID(go->GetGUID());

        go->SetGoState(GO_STATE_ACTIVE);
        return true;
    }

public:
    go_halfus_whelp_cage() : GameObjectScript("go_halfus_whelp_cage") { }
};

void AddSC_boss_halfus_wyrmbreaker()
{
    new boss_halfus_wyrmbreaker();
    new npc_proto_behemoth();
    new spell_halfus_fireball();
    new npc_halfus_dragon();
    new go_halfus_whelp_cage();
    new spell_halfus_free_dragon();
}

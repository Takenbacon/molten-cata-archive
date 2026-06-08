#include "ScriptPCH.h"
#include "blackrock_caverns.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"


static const Position razPositions[] =
{
    {227.6f, 949.8f, 192.6f, 0.0f},                 // Jump position after breaking the prison
    {403.945f, 816.761f, 102.408f, 0.0f},           // Karsh gauntlet jump position
    {303.831f, 564.210f, 66.381f, 0.0f},            // Obsidius room Jump position
    {406.270081f, 906.590271f, 163.427017f, 0.0f},  // Corla gauntlet end jump position
    {225.531f, 724.160f, 105.719f, 0.0f},           // Karsh gauntlet end jump position
    {470.9601f, 905.092f, 165.8345f, 0.0f},         // Raz move after leap from bridge
    {308.9653f, 635.8195f, 64.79769f, 0.0f},        // Obsidius teleport
    // 470.9601f, 905.092f, 165.8345f Raz move after bridge jump
    // 308.9653f, 635.8195f, 64.79769f rez obsidian telepor
    // 308.9653f, 635.8195f, 64.79769f obsidius wait
};

typedef std::list<Creature*> CreatureList;

class npc_raz_the_crazed : public CreatureScript
{
    enum
    {
        SPELL_STOP_HEART            = 82393,
        SPELL_SHADOWY_CORRUPTION    = 75054,
        SPELL_AGGRO_NEARBY_TARGETS  = 80189,
        SPELL_SHADOW_PRISON         = 79725,
        SPELL_FURIOUS_SWIPE         = 80206,
        SPELL_FURIOUS_RAGE          = 80218,

        SPELL_LEAP_FROM_CAGE        = 79720,
        SPELL_LEAP_FROM_BRIDGE      = 80273,
        SPELL_LEAP_FROM_LEDGE       = 80300,
        SPELL_LEAP_OVER_KARSH       = 80303,
        SPELL_LEAP_OVER_BORER_PACK  = 80305,
        SPELL_LEAP_AT_OBSIDIUS      = 80320,

        POINT_PRISON_JUMP           = 2000,
        POINT_KARSH_JUMP,
        POINT_OBSIDIUS_JUMP,
        POINT_PRISON_END_JUMP,
        POINT_KARSH_END_JUMP,

        PATH_CORLA_GAUNTLET         = 39670,
        PATH_KARSH_GAUNTLET,

        EVENT_CORLA_GAUNTLET_START  = 1,
        EVENT_KARSH_GAUNTLET_START,
        EVENT_CORLA_GAUNTLET_END,
        EVENT_KARSH_GAUNTLET_END,
        EVENT_CORLA_LOS_MOVE,
        EVENT_KARSH_LOS_MOVE,
        EVENT_OBSIDIUS_LEAP,
        EVENT_OBSIDIUS_DEATH,

        SAY_SMASH                   = 0,
        SAY_DEATH,

        STAGE_CAGED                 = 0,
        STAGE_CORLA_BRIDGE,
        STAGE_KARSH_BRIDGE,
        STAGE_OBSIDIUS_EVENT,

        NPC_FINKLE_EINHORN          = 49476
    };

    struct npc_raz_the_crazedAI : public ScriptedAI
    {
        npc_raz_the_crazedAI(Creature* creature) : ScriptedAI(creature)
        {
            creature->CastSpell(creature, SPELL_SHADOW_PRISON, true);

            stage = STAGE_CAGED;
            aggressive = false;
            wardenCnt = -1;
            events.Reset();
        }

        void Reset()
        {
            swipeTimer = 1000;
        }

        void EnterEvadeMode()
        {
            if (stage != STAGE_OBSIDIUS_EVENT)
                ScriptedAI::EnterEvadeMode();
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetEntry() != NPC_TWILIGHT_ELEMENT_WARDEN || wardenCnt < 0)
                return;

            if (wardenCnt)
                --wardenCnt;

            //TC_LOG_FATAL("misc", "wardens Cnt: %u", wardenCnt);

            if (!wardenCnt)
            {
                wardenCnt = -1;
                if (Creature* finkle = me->FindNearestCreature(NPC_FINKLE_EINHORN, 200.0f, true))
                    finkle->AI()->Talk(0);

                if (Creature* lord = GetClosestCreatureWithEntry(me, BOSS_ASCENDANT_LORD_OBSIDIUS, 100.0f))
                {
                    lord->SetReactState(REACT_PASSIVE);
                    lord->CastSpell(me, SPELL_STOP_HEART, false);
                    DoCast(me, SPELL_SHADOWY_CORRUPTION, true);
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();
                }
                events.ScheduleEvent(EVENT_OBSIDIUS_DEATH, 4000);
            }
        }

        void DoAction(int32 action)
        {
            switch (action)
            {
            case ACTION_BREAK_PRISON:
                me->RemoveAurasDueToSpell(SPELL_SHADOW_PRISON);
                DoCast(me, SPELL_LEAP_FROM_CAGE);
                events.ScheduleEvent(EVENT_CORLA_GAUNTLET_START, me->GetSplineDuration() + 2000);
                stage = STAGE_CORLA_BRIDGE;
                break;
            case AT_KARSH_GAUNTLET:
                if (stage >= STAGE_KARSH_BRIDGE)
                    return;
                stage = STAGE_KARSH_BRIDGE;
                me->GetMotionMaster()->MoveJump(razPositions[1], 30.0f, 10.0f, POINT_KARSH_JUMP);
                events.ScheduleEvent(EVENT_KARSH_GAUNTLET_START, me->GetSplineDuration() + 500);
                break;
            case AT_OBSIDIUS_FAR:
                if (stage >= STAGE_OBSIDIUS_EVENT)
                    return;
                stage = STAGE_OBSIDIUS_EVENT;
                DoCast(me, SPELL_LEAP_AT_OBSIDIUS);
                events.ScheduleEvent(EVENT_OBSIDIUS_LEAP, me->GetSplineDuration() + 500);
                break;
            default:
                TC_LOG_FATAL("misc", "Blackrock Caverns: npc_raz_the_crazedAI - unhandled action %i", action);
                break;
            }
        }

        void PathMovementDone(uint32 path_id)
        {
            aggressive = false;
            if (path_id == PATH_CORLA_GAUNTLET)
                    events.ScheduleEvent(EVENT_CORLA_GAUNTLET_END, 3000);
            else if (path_id == PATH_KARSH_GAUNTLET)
                    events.ScheduleEvent(EVENT_KARSH_GAUNTLET_END, 3000);
        }


        void UpdateAI(uint32 diff)
        {
            if (aggressive)
            {
                if (!me->HasAura(SPELL_AGGRO_NEARBY_TARGETS))
                    DoCast(me, SPELL_AGGRO_NEARBY_TARGETS, true);
            }
            else if (me->HasAura(SPELL_AGGRO_NEARBY_TARGETS))
                me->RemoveAurasDueToSpell(SPELL_AGGRO_NEARBY_TARGETS);

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_CORLA_GAUNTLET_START:
                    aggressive = true;
                    me->SetSpeed(MOVE_WALK, 3.5f);
                    me->SetSpeed(MOVE_RUN, 3.5f);
                    Talk(SAY_SMASH);
                    me->GetMotionMaster()->MovePath(PATH_CORLA_GAUNTLET, false);
                    break;
                case EVENT_KARSH_GAUNTLET_START:
                    aggressive = true;
                    Talk(SAY_SMASH);
                    me->GetMotionMaster()->MovePath(PATH_KARSH_GAUNTLET, false);
                    break;
                case EVENT_CORLA_GAUNTLET_END:
                    if (!me->IsInCombat() && !me->HasUnitState(UNIT_STATE_STUNNED))
                    {
                        DoCast(me, SPELL_LEAP_FROM_BRIDGE, true);
                        events.ScheduleEvent(EVENT_CORLA_LOS_MOVE, me->GetSplineDuration() + 500);
                    }
                    else
                        events.ScheduleEvent(EVENT_CORLA_GAUNTLET_END, 500);
                    break;
                case EVENT_KARSH_GAUNTLET_END:
                    if (!me->IsInCombat() && !me->HasUnitState(UNIT_STATE_STUNNED))
                    {
                        DoCast(me, SPELL_LEAP_OVER_KARSH, true);
                        events.ScheduleEvent(EVENT_KARSH_LOS_MOVE, me->GetSplineDuration() + 500);
                    }
                    else
                        events.ScheduleEvent(EVENT_KARSH_GAUNTLET_END, 500);
                    break;
                case EVENT_CORLA_LOS_MOVE: // move out of LOS
                    me->GetMotionMaster()->MovePoint(POINT_PRISON_END_JUMP, razPositions[5], true);
                    break;
                case EVENT_KARSH_LOS_MOVE:
                    me->NearTeleportTo(razPositions[6].GetPositionX(), razPositions[6].GetPositionY(), razPositions[6].GetPositionZ(), 0.0f);
                    break;
                case EVENT_OBSIDIUS_LEAP:
                    {
                        Talk(SAY_SMASH);
                        me->SetHomePosition(*me);
                        CreatureList lWarden;
                        if (Creature* lord = GetClosestCreatureWithEntry(me, BOSS_ASCENDANT_LORD_OBSIDIUS, 100.0f))
                            lord->GetCreatureListWithEntryInGrid(lWarden, NPC_TWILIGHT_ELEMENT_WARDEN, 40.0f);
                        wardenCnt = lWarden.size();
                        for (CreatureList::const_iterator itr = lWarden.begin(); itr != lWarden.end(); ++itr)
                        {
                            (*itr)->setFaction(2111); // hostile to raz
                            me->AddThreat(*itr, 0.0f);
                            (*itr)->SetInCombatWith(me);
                            me->SetInCombatWith(*itr);

                            (*itr)->Attack(me, true);
                        }
                    }
                    break;
                case EVENT_OBSIDIUS_DEATH:
                    if (Creature* lord = GetClosestCreatureWithEntry(me, BOSS_ASCENDANT_LORD_OBSIDIUS, 100.0f))
                        lord->SetReactState(REACT_AGGRESSIVE);
                    Talk(SAY_DEATH);
                    me->Kill(me);
                    break;
                }
            }

            if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_STUNNED))
                return;

            DoMeleeAttackIfReady();

            if (Unit* victim = me->GetVictim())
            {
                if (me->IsWithinMeleeRange(victim))
                {
                    if (swipeTimer <= diff)
                    {
                        DoCast(victim, SPELL_FURIOUS_SWIPE);
                        DoCast(me, SPELL_FURIOUS_RAGE);
                        swipeTimer = 200;
                    }
                    else
                        swipeTimer -= diff;
                }
            }

        }
        private:
            uint32 swipeTimer;
            EventMap events;
            bool aggressive;
            uint8 stage;
            int8 wardenCnt;
    };

public:
    npc_raz_the_crazed() : CreatureScript("npc_raz_the_crazed") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_raz_the_crazedAI(creature);
    }
};

class at_raz_jump_down : public AreaTriggerScript
{
public:
    at_raz_jump_down() : AreaTriggerScript("at_raz_jump_down") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* areaTrigger)
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (Creature * raz = Creature::GetCreature(*player, instance->GetGuidData(DATA_RAZ_THE_CRAZED)))
            raz->AI()->DoAction(areaTrigger->id);

        return true;
    }
};

class spell_fire_strike_target_check : public SpellScriptLoader
{
public:
    spell_fire_strike_target_check() : SpellScriptLoader("spell_fire_strike_target_check") { }

    class spell_fire_strike_target_check_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_fire_strike_target_check_SpellScript)

        void CheckTarget()
        {
            if (Unit* target = GetHitUnit())
                GetCaster()->CastSpell(target, 76324, true);
        }

        void FilterTargets(WorldObjectList &unitList)
        {
            if (!unitList.empty()) // Select only 1 from list
            {
                WorldObjectList::iterator randitr = unitList.begin();
                std::advance(randitr, urand(0, unitList.size()-1));
                WorldObject * selected = (*randitr);
                unitList.clear();
                unitList.push_back(selected);
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_fire_strike_target_check_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            OnHit += SpellHitFn(spell_fire_strike_target_check_SpellScript::CheckTarget);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_fire_strike_target_check_SpellScript();
    }
};

enum ZealotType
{
    TYPE_MAGE       = 0,
    TYPE_WARLOCK    = 1,
    TYPE_ROGUE      = 2,
    TYPE_WARRIOR    = 3,
};

enum ZealotSpells
{
    SPELL_REND                  = 76594,
    SPELL_MORTAL_STRIKE         = 13737,

    SPELL_ARCANE_BARRAGE        = 76589,
    SPELL_AURA_OF_ARCANE_HASTE  = 76591,

    SPELL_SHADOW_BOLT           = 76584,
    SPELL_SHADOW_NOVA           = 76588,

    SPELL_KICK                  = 76583,
    SPELL_GOUGE                 = 76582,
};

class npc_twilight_zaelot: public CreatureScript
{
public:
    npc_twilight_zaelot() : CreatureScript("npc_twilight_zaelot_trash") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_zaelotAI (creature);
    }

    struct npc_twilight_zaelotAI : public ScriptedAI
    {
        npc_twilight_zaelotAI(Creature* creature) : ScriptedAI(creature)
        {
            type = urand(0, 3);
        }

        uint8 type;

        // Warlock
        uint32 ShadowBoltTimer;
        uint32 ShadowNovaTimer;
        // Mage
        uint32 ArcaneBarrageTimer;
        uint32 ArcaneHasteTimer;
        // Warrior
        uint32 RendTimer;
        uint32 MortalStrikeTimer;
        // Rogue
        uint32 KickTimer;
        uint32 GougeTimer;

        void Reset()
        {
            ShadowBoltTimer = urand(1000, 3000);
            ShadowNovaTimer = urand(5000, 10000);

            ArcaneBarrageTimer = urand(1000, 3000);
            ArcaneHasteTimer = urand(4000, 15000);

            RendTimer = urand(5000, 15000);
            MortalStrikeTimer = urand(6000, 12000);

            KickTimer = urand(3000, 13000);
            GougeTimer = urand(6000, 16000);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (me->IsNonMeleeSpellCasted(false))
                return;

            switch (type)
            {
            case TYPE_MAGE:
                {
                    if (ArcaneBarrageTimer <= diff)
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                            me->CastSpell(target, SPELL_ARCANE_BARRAGE, false);
                        ArcaneBarrageTimer = urand(4000, 60000);
                    }
                    else ArcaneBarrageTimer -= diff;

                    if (ArcaneHasteTimer <= diff)
                    {
                        DoCast(SPELL_AURA_OF_ARCANE_HASTE);
                        ArcaneHasteTimer = urand(13000, 20000);
                    }
                    else ArcaneHasteTimer -= diff;
                }
                break;

            case TYPE_WARLOCK:
                {
                    if (ShadowBoltTimer <= diff)
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                            me->CastSpell(target, SPELL_SHADOW_BOLT, false);
                        ShadowBoltTimer = urand(3000, 6000);
                    }
                    else ShadowBoltTimer -= diff;

                    if (ShadowNovaTimer <= diff)
                    {
                        DoCast(SPELL_SHADOW_NOVA);
                        ShadowNovaTimer = urand(14000, 20000);
                    }
                    else ShadowNovaTimer -= diff;
                }
                break;

            case TYPE_ROGUE:
                {
                    if (KickTimer <= diff)
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                            me->CastSpell(target, SPELL_KICK, true);
                        KickTimer = urand(10000, 20000);
                    }
                    else KickTimer -= diff;

                    if (GougeTimer <= diff)
                    {
                        DoCastVictim(SPELL_GOUGE);
                        GougeTimer = urand(14000, 20000);
                    }
                    else GougeTimer -= diff;
                }
                break;

            case TYPE_WARRIOR:
                {
                    if (RendTimer <= diff)
                    {
                        DoCastVictim(SPELL_REND);
                        RendTimer = urand(10000, 20000);
                    }
                    else RendTimer -= diff;

                    if (MortalStrikeTimer <= diff)
                    {
                        DoCastVictim(SPELL_MORTAL_STRIKE);
                        MortalStrikeTimer = urand(8000, 18000);
                    }
                    else MortalStrikeTimer -= diff;
                }
                break;
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_shadow_of_obsidius_absorb : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &)
        {
            amount = -1;
        }

        void Absorb(AuraEffect *, DamageInfo &dmgInfo, uint32& absorbAmount)
        {
            // Absorb all damage
            absorbAmount = dmgInfo.GetDamage();
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            OnEffectAbsorb += AuraEffectAbsorbFn(script_impl::Absorb, EFFECT_0);
        }
    };

public:
    spell_shadow_of_obsidius_absorb()
        : SpellScriptLoader("shadow_of_obsidius_absorb")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl();
    }
};

class spell_shadow_prison : public SpellScriptLoader
{
    enum
    {
        SPELL_SHADOW_PRISON_DAMAGE  = 76687
    };

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            if (!GetCaster())
                return;

            Unit* target = GetTarget();
            if (!target)
                return;

            if(target->isMoving())
            {
                int32 dmgBase = aurEff->GetAmount();
                target->CastCustomSpell(target, SPELL_SHADOW_PRISON_DAMAGE, &dmgBase, 0, 0, true, NULL, NULL, GetCaster()->GetGUID());
                const_cast<AuraEffect*>(aurEff)->SetAmount(dmgBase + aurEff->GetSpellInfo()->Effects[EFFECT_1].BasePoints);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_shadow_prison()
        : SpellScriptLoader("spell_shadow_prison")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl();
    }
};

static const Position centerPos = {237.294998f, 784.776001f, 95.991997f, 0.0f};

class npc_conflagration_brc : public CreatureScript
{
    enum
    {
        SPELL_HEAT_EXHAUSTION       = 76617,
        SPELL_IMMOLATE              = 76618
    };

    struct npc_conflagrationAI : public ScriptedAI
    {
        npc_conflagrationAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            heatTimer = 6000;
            immolateTimer = 7000;
            StartMovement();
        }

        void JustReachedHome()
        {
            StartMovement();
        }

        void StartMovement()
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MoveOrbit(&centerPos, me->GetExactDist2d(&centerPos), ROTATE_DIRECTION_LEFT, 360, true);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (heatTimer <= diff)
            {
                DoCast(me, SPELL_HEAT_EXHAUSTION, true);
                heatTimer = 6000;
            } else heatTimer -= diff;

            if (immolateTimer <= diff)
            {
                DoCastVictim(SPELL_IMMOLATE, false);
                immolateTimer = urand(7000, 8000);
            } else immolateTimer -= diff;
        }

    private:
        uint32 heatTimer;
        uint32 immolateTimer;
    };

public:
    npc_conflagration_brc() : CreatureScript("npc_conflagration_brc") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_conflagrationAI(creature);
    }
};

class npc_brc_channel_target : public CreatureScript
{
    enum
    {
        SPELL_BORE          = 75199,
        NPC_OBSIDIAN_BORER  = 40019
    };

    struct npc_brc_channel_targetAI : public ScriptedAI
    {
        npc_brc_channel_targetAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->GetMotionMaster()->MoveRandom(2.0f);
            boreCheckTimer = 1000;
        }

        void UpdateAI(uint32 diff)
        {
            if (boreCheckTimer <= diff)
            {
                if (!me->HasAura(SPELL_BORE))
                    if (Creature* borer = me->FindNearestCreature(NPC_OBSIDIAN_BORER, 50.0f))
                        if (!borer->IsInCombat())
                            borer->CastSpell(borer, SPELL_BORE, false);
                boreCheckTimer = 5000;
            }else boreCheckTimer -= diff;
        }
    private:
        uint32 boreCheckTimer;
    };
public:
    npc_brc_channel_target() : CreatureScript("npc_brc_channel_target") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_brc_channel_targetAI(creature);
    }
};

void AddSC_blackrock_caverns()
{
    new spell_fire_strike_target_check();
    new spell_shadow_of_obsidius_absorb();
    new spell_shadow_prison();
    new npc_twilight_zaelot();
    new npc_raz_the_crazed();
    new at_raz_jump_down();
    new npc_conflagration_brc();
    new npc_brc_channel_target();
}
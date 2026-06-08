#include "bastion_of_twilight.h"
#include "ScriptPCH.h"


class npc_twilight_shadow_knight : public CreatureScript
{
    enum
    {
        SPELL_DEVASTATE         = 78660,
        SPELL_SHIELD_MASTERY    = 84827,
        SPELL_DISMANTLE         = 84832
    };

    struct npc_twilight_shadow_knightAI : public ScriptedAI
    {
        npc_twilight_shadow_knightAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            devastateTimer = 2000;
            dismantleTimer = 10000;
            DoCast(me, SPELL_SHIELD_MASTERY, true);
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(devastateTimer <= diff)
            {
                DoCastVictim(SPELL_DEVASTATE);
                devastateTimer = urand(3000, 5000);
            }else devastateTimer -= diff;

            if(dismantleTimer <= diff)
            {
                DoCastVictim(SPELL_DISMANTLE);
                dismantleTimer = urand(25000, 30000);
            }else dismantleTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 devastateTimer;
        uint32 dismantleTimer;
    };
public:
    npc_twilight_shadow_knight() : CreatureScript("npc_twilight_shadow_knight") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_shadow_knightAI(creature);
    }
};

class npc_bot_invisible_stalker : public CreatureScript
{
    enum
    {
        SPELL_PHASED_BURN           = 85799,
        SPELL_TWIST_PHASE_AURA      = 84737,
        SPELL_PHASE_TWIST           = 84568
    };

    struct npc_bot_invisible_stalkerAI : public ScriptedAI
    {
        npc_bot_invisible_stalkerAI(Creature* creature) : ScriptedAI(creature)
        {
            cast = false;
            SetCombatMovement(false);
        }

        void Reset()
        {
            if(cast)
                DoCast(me, SPELL_PHASE_TWIST, true);
            evade = false;
            evadeTimer = 10000;
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo * spell)
        {
            if(spell->Id == SPELL_TWIST_PHASE_AURA)
            {
                DoCast(me, SPELL_PHASE_TWIST, true);
                cast = true;
            }
        }

        void MoveInLineOfSight(Unit* who)
        {
            if(cast && me->IsWithinDist(who, 38.0f, false) && !who->HasAura(SPELL_PHASED_BURN))
            {
                evade = true;
                evadeTimer = 10000;
                DoCast(me, SPELL_PHASED_BURN);
            }
            ScriptedAI::MoveInLineOfSight(who);
        }

        void UpdateAI(uint32 diff)
        {
            if(cast)
            {
                if(cooldown <= diff)
                    cast = false;
                else cooldown -=diff;
            }

            if(evade)
            {
                if(evadeTimer <= diff)
                {
                    evade = false;
                    evadeTimer = 10000;
                    EnterEvadeMode();
                }else evadeTimer -= diff;
            }
        }
    private:
        bool cast;
        bool evade;
        uint32 cooldown;
        uint32 evadeTimer;
    };
public:
    npc_bot_invisible_stalker() : CreatureScript("npc_bot_invisible_stalker") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_bot_invisible_stalkerAI(creature);
    }
};

class npc_twilight_soul_blade : public CreatureScript
{
    enum
    {
        SPELL_BLADE_BARRIER     = 84567,
        SPELL_SOUL_BLADE        = 84849,
        SPELL_DARK_POOL         = 84853
    };

    struct npc_twilight_soul_bladeAI : public ScriptedAI
    {
        npc_twilight_soul_bladeAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            below30 = false;
            darkpoolTimer = urand(8000, 10000);
            DoCast(me, SPELL_SOUL_BLADE, true);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if(!below30 && me->HealthBelowPctDamaged(30, damage))
            {
                DoCast(me, SPELL_BLADE_BARRIER);
                below30 = true;
            }
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(darkpoolTimer <= diff)
            {
                DoCast(me, SPELL_DARK_POOL);
                darkpoolTimer = urand(10000, 12000);
            }else darkpoolTimer -= diff;

            DoMeleeAttackIfReady();
        }
    public:
        bool below30;
        uint32 darkpoolTimer;
    };
public:
    npc_twilight_soul_blade() : CreatureScript("npc_twilight_soul_blade") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_soul_bladeAI(creature);
    }
};

class spell_bot_blade_barrier : public SpellScriptLoader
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
            int32 damage = dmgInfo.GetDamage();
            if(damage > GetSpellInfo()->Effects[EFFECT_0].BasePoints)
                absorbAmount = 0;
            else
                absorbAmount = --damage;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            OnEffectAbsorb += AuraEffectAbsorbFn(script_impl::Absorb, EFFECT_0);
        }
    };

public:
    spell_bot_blade_barrier() : SpellScriptLoader("spell_bot_blade_barrier") { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl();
    }
};

class npc_twilight_phase_twister : public CreatureScript
{
    enum
    {
        SPELL_TWIST_PHASE           = 84737,
        SPELL_TWIST_PHASE_DMG       = 84838
    };

    struct npc_twilight_phase_twisterAI : public ScriptedAI
    {
        npc_twilight_phase_twisterAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            init = false;
            initTimer = 1000;
            phasetwistTimer = urand(1000, 4000);
        }

        void UpdateAI(uint32 diff)
        {
            if(!init)
            {
                if(initTimer <= diff)
                {
                    DoCast(me, SPELL_TWIST_PHASE);
                    init = true;
                }else initTimer -= diff;
            }

            if(!UpdateVictim())
                return;

            if(phasetwistTimer <= diff)
            {
                DoCast(SELECT_TARGET_RANDOM, SPELL_TWIST_PHASE_DMG);
                phasetwistTimer = urand(8000, 12000);
            }else phasetwistTimer -= diff;


            DoMeleeAttackIfReady();
        }
    private:
        bool init;
        uint32 initTimer;
        uint32 phasetwistTimer;
    };
public:
    npc_twilight_phase_twister() : CreatureScript("npc_twilight_phase_twister") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_phase_twisterAI(creature);
    }
};

class npc_crimsonborne_firestarter : public CreatureScript
{
    enum
    {
        SPELL_BURNING_TWILIGHT          = 88219,
        SPELL_CRIMSON_FLAMES            = 88226
    };

    struct npc_crimsonborne_firestarterAI : public ScriptedAI
    {
        npc_crimsonborne_firestarterAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            twilightTimer = urand(5000, 8000);
            crimsonflamesTimer = urand(8000, 10000);
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if(twilightTimer <= diff)
            {
                DoCast(me, SPELL_BURNING_TWILIGHT, false);
                twilightTimer = urand(15000, 18000);
            }else twilightTimer -= diff;

            if(crimsonflamesTimer <= diff)
            {
                DoCast(me, SPELL_CRIMSON_FLAMES, false);
                crimsonflamesTimer = urand(13000, 15000);
            }else crimsonflamesTimer -= diff;

            DoMeleeAttackIfReady();
        }
    public:
        uint32 twilightTimer;
        uint32 crimsonflamesTimer;
    };
public:
    npc_crimsonborne_firestarter() : CreatureScript("npc_crimsonborne_firestarter") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_crimsonborne_firestarterAI(creature);
    }
};

class npc_azureborne_destroyer : public CreatureScript
{
    enum
    {
        SPELL_ARCANE_INFUSED_FISTS      = 88204,
        SPELL_STASIS_STRIKE             = 88178
    };

    struct npc_azureborne_destroyerAI : public ScriptedAI
    {
        npc_azureborne_destroyerAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            infuseTimer = urand(2000, 5000);
            stasisTimer = urand(10000, 12000);
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(infuseTimer <= diff)
            {
                DoCast(me, SPELL_ARCANE_INFUSED_FISTS, false);
                infuseTimer = urand(25000, 30000);
            }else infuseTimer -= diff;

            if(stasisTimer <= diff)
            {
                DoCastVictim(SPELL_STASIS_STRIKE);
                stasisTimer = urand(20000, 25000);
            }else stasisTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 infuseTimer;
        uint32 stasisTimer;
    };
public:
    npc_azureborne_destroyer() : CreatureScript("npc_azureborne_destroyer") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_azureborne_destroyerAI(creature);
    }
};

class npc_evolved_drakonaar : public CreatureScript
{
    enum
    {
        SPELL_CLEAVE                    = 40504,
        SPELL_TWILIGHT_RUPTURE          = 93377,
        SPELL_TWILIGHT_RUPTURE_MISSILE  = 93378,
        SPELL_BLADE_TEMPEST             = 93373,
        EVENT_CLEAVE                    = 1,
        EVENT_TWILIGHT_RUPTURE,
        EVENT_BLADE_TEMPEST
    };

    struct npc_evolved_drakonaarAI : public ScriptedAI
    {
        npc_evolved_drakonaarAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            events.Reset();
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 8000));
            events.ScheduleEvent(EVENT_BLADE_TEMPEST, urand(18000, 20000));
            events.ScheduleEvent(EVENT_TWILIGHT_RUPTURE, urand(10000, 12000));
            ScriptedAI::EnterCombat(who);
        }

        void SpellHitTarget(Unit* victim, const SpellInfo * spell)
        {

            if(spell->Id == SPELL_TWILIGHT_RUPTURE)
            {
                Position pos;
                for(uint32 i=0; i< 20; ++i)
                {
                    victim->GetRandomNearPosition(pos, 20.0f);
                    me->CastSpell(pos, SPELL_TWILIGHT_RUPTURE_MISSILE, true);
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            events.Update(diff);

            if(me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if(uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                case EVENT_CLEAVE:
                    DoCast(me, SPELL_CLEAVE, true);
                    events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 8000));
                    break;
                case EVENT_TWILIGHT_RUPTURE:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_TWILIGHT_RUPTURE, false);
                    events.ScheduleEvent(EVENT_TWILIGHT_RUPTURE, urand(25000, 30000));
                    break;
                case EVENT_BLADE_TEMPEST:
                    DoCastVictim(SPELL_BLADE_TEMPEST);
                    events.ScheduleEvent(EVENT_BLADE_TEMPEST, urand(25000, 30000));
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    private:
        EventMap events;
    };
public:
    npc_evolved_drakonaar() : CreatureScript("npc_evolved_drakonaar") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_evolved_drakonaarAI(creature);
    }
};

class npc_twilight_portal_shaper : public CreatureScript
{
    enum
    {
        SPELL_PORTAL_BEAM       = 85273,
    };

    struct npc_twilight_portal_shaperAI : public ScriptedAI
    {
        npc_twilight_portal_shaperAI(Creature* creature) : ScriptedAI(creature)
        {
            SetCombatMovement(false);
        }

        void Reset()
        {
        }

        void JustSummoned(Creature* summon)
        {
            if(Unit* victim = me->GetVictim())
                summon->AI()->AttackStart(victim);
            summon->SetInCombatWithZone();
        }

        void UpdateAI(uint32 /*diff*/)
        {
            if(!UpdateVictim())
                return;

            if(me->HasUnitState(UNIT_STATE_CASTING))
                return;

            DoCast(me, SPELL_PORTAL_BEAM, true);
            me->SetTarget(ObjectGuid::Empty);

            DoMeleeAttackIfReady();
        }
    };
public:
    npc_twilight_portal_shaper() : CreatureScript("npc_twilight_portal_shaper") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_portal_shaperAI(creature);
    }
};

class npc_faceless_guardian : public CreatureScript
{
    enum
    {
        SPELL_POOLED_BLOOD          = 85412,
        SPELL_CAST_VISUAL           = 85469,
        SPELL_SHADOW_VOLLEY         = 85482,
        SPELL_GROW_VISUAL           = 85413,
        NPC_POOLED_BLOOD            = 45721,
        SPELL_POOL_PERIODIC         = 85470,
        SPELL_POOL_VISUAL           = 85290,
        SPELL_TRANSFORM             = 85430
    };

    struct npc_faceless_guardianAI : public ScriptedAI
    {
        npc_faceless_guardianAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            volleyTimer = 5000;
            pooledBloodTimer = urand(15000, 20000);
            summonTimer = 3000;
            summoned = false;
            summonGUID.Clear();
        }

        void JustSummoned(Creature* summon)
        {
            if(summon->GetEntry() == NPC_POOLED_BLOOD)
            {
                summoned = true;
                summonGUID = summon->GetGUID();
            }
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(volleyTimer <= diff)
            {
                if(me->HasAura(SPELL_TRANSFORM))
                    me->RemoveAurasDueToSpell(SPELL_TRANSFORM);
                DoCast(me, SPELL_SHADOW_VOLLEY, true);
                volleyTimer = urand(8000, 10000);
            }else volleyTimer -= diff;

            if(pooledBloodTimer <= diff)
            {
                DoCast(me, SPELL_CAST_VISUAL, true);
                DoCast(me, SPELL_POOLED_BLOOD, true);
                pooledBloodTimer = urand(45000, 60000);
                volleyTimer = 15500;
            }else pooledBloodTimer -= diff;

            if(summoned)
            {
                if(summonTimer <= diff)
                {
                    summoned = false;
                    summonTimer = 3000;
                    if(Creature* summon = me->GetCreature(*me, summonGUID))
                    {
                        summon->CastSpell(summon, SPELL_POOL_PERIODIC, true);
                        summon->CastSpell(summon, SPELL_POOL_VISUAL, true);
                    }
                    summonGUID.Clear();
                }else summonTimer -= diff;
            }

            DoMeleeAttackIfReady();
        }
    private:
        bool summoned;
        uint32 volleyTimer;
        uint32 pooledBloodTimer;
        uint32 summonTimer;
        ObjectGuid summonGUID;
    };
public:
    npc_faceless_guardian() : CreatureScript("npc_faceless_guardian") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_faceless_guardianAI(creature);
    }
};

class npc_twilight_shadow_mender : public CreatureScript
{
    enum
    {
        SPELL_MIND_SEAR         = 85643,
        SPELL_UMBRAL_FLAMES     = 85664
    };

    struct npc_twilight_shadow_menderAI : public ScriptedAI
    {
        npc_twilight_shadow_menderAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            mindSearTimer = urand(3000, 6000);
            umbralFlamesTimer = urand(7000, 9000);
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if(mindSearTimer <= diff)
            {
                DoCast(SELECT_TARGET_RANDOM, SPELL_MIND_SEAR);
                mindSearTimer = urand(10000, 12000);
            }else mindSearTimer -= diff;

            if(umbralFlamesTimer <= diff)
            {
                DoCast(me, SPELL_UMBRAL_FLAMES, false);
                umbralFlamesTimer = urand(12000, 15000);
            }else umbralFlamesTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 mindSearTimer;
        uint32 umbralFlamesTimer;
    };
public:
    npc_twilight_shadow_mender() : CreatureScript("npc_twilight_shadow_mender") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_shadow_menderAI(creature);
    }
};

void AddSC_bastion_of_twilight()
{
    new npc_twilight_shadow_knight();
    new npc_bot_invisible_stalker();
    new npc_twilight_soul_blade();
    new spell_bot_blade_barrier();
    new npc_twilight_phase_twister();
    new npc_crimsonborne_firestarter();
    new npc_azureborne_destroyer();
    new npc_evolved_drakonaar();
    new npc_twilight_portal_shaper();
    new npc_faceless_guardian();
    new npc_twilight_shadow_mender();
}

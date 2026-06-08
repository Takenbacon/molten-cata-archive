/* ScriptData
SDName: Boss Erunak Stonespeaker & Mindbender Ghur'sha
SD%Complete: 100%
SDComment:
SDCategory: Throne of the Tides
EndScriptData */

#include "ScriptPCH.h"
#include "throne_of_the_tides.h"
#include "Vehicle.h"
#include "Util.h"
#include "CreatureTextMgr.h"

enum
{
    // Erunak Stonespeaker
    SPELL_EARTH_SHARDS           = 84931, // VISUAL - missle?
    SPELL_EARTH_SHARD_AURA       = 84935,
    SPELL_EARTH_SHARD_SUMMON     = 84934,
    SPELL_EMBERSTRIKE            = 76165,
    SPELL_LAVA_BOLT              = 76171,
    SPELL_LAVA_BOLT_H            = 91412,
    SPELL_MAGMA_SPLASH           = 76170,
    // Mindbender Ghur'sha
    SPELL_ENSLAVE                = 76207,
    SPELL_ENSLAVE_H              = 91413,
    SPELL_ENSLAVE_BUFF           = 76213, // Should be in SPELL_LINKED_SPELL with SPELL_ENSLAVE
    SPELL_ENSLAVE_VEHICLE        = 76206,
    SPELL_ABSORB_MAGIC           = 76307,
    SPELL_ABSORB_MAGIC_H         = 76307,
    SPELL_MIND_FOG_SUMMON        = 76234,
    SPELL_MIND_FOG_AURA          = 76230, // Done in ct_addon aura
    SPELL_MIND_FOG_VISUAL        = 76231, // Done in ct_addon aura
    SPELL_UNRELENTING_AGONY      = 76339,

    ACTION_VICTORY               = 1,
    ACTION_WIPE
};

enum eEncounterYells
{
    SAY_ERUNAK_PHASE_2,
    SAY_ERUNAK_DEATH,
    SAY_PHASE_2       = 0,
    SAY_MC,
    SAY_SLAY,
    SAY_FOG,
    SAY_DEATH,

    //SAY_PHASE_1_END_MINDBENDER  = -1760080,
    //SAY_PHASE_1_END_ERUNAK      = -1760081,
    //SAY_MIND_CONTROL_1          = -1760082,
    //SAY_MIND_CONTROL_2          = -1760083,
    //SAY_MIND_CONTROL_3          = -1760084,
    //SAY_MIND_FOG                = -1760085,
    //SAY_DEATH_MINDBENDER        = -1760086,
    //SAY_DEATH_ERUNAK            = -1760087,
    //SAY_KILL_PLAYER_1           = -1760088,
    //SAY_KILL_PLAYER_2           = -1760089,
};

// predicate function to select not charmed target
struct NotCharmedTargetSelector : public std::unary_function<Unit const *, bool>
{
    bool operator()(Unit const* target) const
    {
        return !target->IsCharmed();
    }
};

class boss_erunak_stonespeaker : public CreatureScript
{
    enum
    {
        EVENT_NONE,
        EVENT_EARTH_SHARDS,
        EVENT_EMBER_STRIKE,
        EVENT_LAVA_BOLT,
        EVENT_MAGMA_SPLASH
    };

    class RespawnEvent : public BasicEvent
    {
    public:
        RespawnEvent(Creature* creature) : me(creature) { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            me->SetVisible(true);
            me->ClearUnitState(UNIT_STATE_EVADE);
            me->LoadCreaturesAddon();
            me->AI()->JustReachedHome();
            return true;
        }

    private:
        Creature* me;
    };

    struct boss_erunak_stonespeakerAI : public BossAI
    {
        boss_erunak_stonespeakerAI(Creature* creature) : BossAI(creature, DATA_ERUNAK_STONESPEAKER_EVENT) { }

        void Reset()
        {
            me->SetStandState(UNIT_STAND_STATE_STAND);
            _enslaved = true;
            _Reset();
        }

        void JustReachedHome()
        {
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            Spell * curSpell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
            if (curSpell && spell->HasEffect(SPELL_EFFECT_INTERRUPT_CAST))
                if (const SpellInfo * spell = curSpell->GetSpellInfo())
                    if (spell->Id == SPELL_LAVA_BOLT_H || spell->Id == SPELL_LAVA_BOLT)
                        me->InterruptSpell(CURRENT_GENERIC_SPELL, true);
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_EARTH_SHARDS, 20000);
            events.ScheduleEvent(EVENT_EMBER_STRIKE, urand(12000,20000));
            events.ScheduleEvent(EVENT_LAVA_BOLT, 10000);
            events.ScheduleEvent(EVENT_MAGMA_SPLASH, 15000);
            _EnterCombat();
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_VICTORY)
            {
                Talk(SAY_ERUNAK_DEATH);
                instance->SetBossState(DATA_ERUNAK_STONESPEAKER_EVENT, DONE);
                me->DespawnOrUnsummon(60000);
            }
        }

        void EnterEvadeMode()
        {
            if (!_EnterEvadeMode())
                return;

            //TC_LOG_DEBUG("entities.unit", "Boss %u enters evade mode.", me->GetEntry());

            if (!me->GetVehicle()) // otherwise me will be in evade mode forever
            {
                me->AddUnitState(UNIT_STATE_EVADE);
                me->StopMoving();
                me->InterruptNonMeleeSpells(true);
                me->SetVisible(false);
                float x, y, z, o;
                me->GetHomePosition(x, y, z, o);
                me->NearTeleportTo(x, y, z, o);
                me->m_Events.AddEvent(new RespawnEvent(me), me->m_Events.CalculateTime(5000));
            }

            Reset();

            if (me->IsVehicle()) // use the same sequence of addtoworld, aireset may remove all summons!
                me->GetVehicleKit()->Reset(true);

            me->GetVehicleKit()->InstallAllAccessories(false);

            me->SetLastHitLocation(me->GetHomePosition());
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!_enslaved)
            {
                damage = 0;
                return;
            }

            if (me->HealthBelowPctDamaged(50, damage))
            {
                _enslaved = true;

                if (Unit* mindbender = me->GetVehicleKit()->GetPassenger(0))
                {
                    mindbender->ExitVehicle();
                    mindbender->setFaction(14);
                }

                me->CombatStop(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->setFaction(35);
                Talk(SAY_ERUNAK_PHASE_2);
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
            }
        }

        void KilledUnit(Unit* /*victim*/)
        {
            if (Unit* mindbender = me->GetVehicleKit()->GetPassenger(0))
                sCreatureTextMgr->SendChat(mindbender->ToCreature(), SAY_SLAY);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (!_enslaved)
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_EARTH_SHARDS:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_EARTH_SHARDS, false);
                        events.ScheduleEvent(EVENT_EARTH_SHARDS, 20000);
                        break;
                    case EVENT_EMBER_STRIKE:
                        DoCastVictim(SPELL_EMBERSTRIKE);
                        events.ScheduleEvent(EVENT_EMBER_STRIKE, 10000);
                        break;
                    case EVENT_LAVA_BOLT:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_LAVA_BOLT, false);
                        events.ScheduleEvent(EVENT_LAVA_BOLT, 10000);
                        break;
                    case EVENT_MAGMA_SPLASH:
                        DoCastVictim(SPELL_MAGMA_SPLASH);
                        events.ScheduleEvent(EVENT_MAGMA_SPLASH, 10000);
                        break;
                    default:
                        break;
                }
            }
            DoMeleeAttackIfReady();
        }

    private:
        bool _enslaved;
    };

    public:
        boss_erunak_stonespeaker() : CreatureScript("boss_erunak_stonespeaker") { }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new boss_erunak_stonespeakerAI(creature);
        }
};

class boss_mindbender_ghursha : public CreatureScript
{
public:
    boss_mindbender_ghursha() : CreatureScript("boss_mindbender_ghursha") { }

    struct boss_mindbender_ghurshaAI : public ScriptedAI
    {
        boss_mindbender_ghurshaAI(Creature* pCreature) : ScriptedAI(pCreature)
        {
            pInstance = pCreature->GetInstanceScript();
        }

        GuidList SummonList;

        InstanceScript *pInstance;

        uint32 EnslaveTimer;
        uint32 AbsorbMagicTimer;
        uint32 MindFogTimer;
        uint32 UnrelentingAgonyTimer;
        uint32 CastTimer;
        ObjectGuid EnslaveTargetGUID;

        void Reset()
        {
            RemoveSummons();
            EnslaveTargetGUID.Clear();
        }

        void KilledUnit(Unit* /*victim*/)
        {
            Talk(SAY_SLAY);
        }

        void SetSpellTimers()
        {
            AbsorbMagicTimer = 20000;
            MindFogTimer = urand(6000,12000);
            UnrelentingAgonyTimer = 10000;
        }

        void HandleEnslave(Unit* target, bool apply)
        {
            EnslaveTargetGUID = (apply ? target->GetGUID() : ObjectGuid::Empty);
            if (apply)
            {
                target->CastSpell(target, SPELL_ENSLAVE_BUFF, true);
                //me->EnterVehicle(target);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
            else
            {
                me->ExitVehicle();
                target->RemoveAurasDueToSpell(SPELL_ENSLAVE_BUFF);
                target->RemoveAurasDueToSpell(SPELL_ENSLAVE_VEHICLE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
        }

        void EnterEvadeMode()
        {
            if(pInstance)
            {
                if (Creature * pErunak = pInstance->instance->GetCreature(pInstance->GetGuidData(DATA_ERUNAK_STONESPEAKER)))
                {
                    me->ForcedDespawn(100);
                    pErunak->AI()->EnterEvadeMode();
                    pErunak->SetReactState(REACT_AGGRESSIVE);
                    pErunak->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    pErunak->setFaction(16);
                    pErunak->Respawn(true);
                }

                //pInstance->HandleGameObject(pInstance->GetGuidData(GO_ERUNAK_STONESPEAKER_DOOR), true);
                //pInstance->SetData(DATA_ERUNAK_STONESPEAKER_EVENT, NOT_STARTED);
            }
        }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(SAY_PHASE_2);
            EnslaveTimer = 5000;

            const Map::PlayerList &playerList = me->GetMap()->GetPlayers();
            for (Map::PlayerList::const_iterator itr = playerList.begin(); itr != playerList.end(); ++itr)
            {
                Player * player = itr->GetSource();
                player->SetPvP(true);
            }
            SetSpellTimers();
        }

        void RemoveSummons()
        {
            if (SummonList.empty())
                return;

            for (GuidList::const_iterator itr = SummonList.begin(); itr != SummonList.end(); ++itr)
            {
                if (Creature* pTemp = Unit::GetCreature(*me, *itr))
                    if (pTemp)
                        pTemp->DisappearAndDie();
            }
            SummonList.clear();
        }

        void JustSummoned(Creature* pSummon)
        {
            SummonList.push_back(pSummon->GetGUID());
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (!EnslaveTargetGUID)
            {
                if (EnslaveTimer <= diff)
                {
                    if(Unit* EnslaveTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                    {
                        DoZoneInCombat();
                        EnslaveTarget->CastSpell(EnslaveTarget, SPELL_ENSLAVE_VEHICLE, true);
                        DoCast(EnslaveTarget, SPELL_ENSLAVE);
                        Talk(SAY_MC);
                        EnslaveTimer = 60000;
                        SetSpellTimers();
                        CastTimer = 2000;
                    }
                } else EnslaveTimer -= diff;
            }

            if (Unit* EnslaveTarget = Unit::GetUnit(*me, EnslaveTargetGUID))
                if (EnslaveTarget->HealthBelowPct(50))
                    EnslaveTarget->RemoveAurasDueToSpell(IsHeroic() ? SPELL_ENSLAVE_H : SPELL_ENSLAVE);

            if (CastTimer <= diff && EnslaveTargetGUID)
            {
                if (Unit* EnslaveTarget = Unit::GetUnit(*me, EnslaveTargetGUID))
                if (Unit *pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, NotCharmedTargetSelector()))
                {
                    switch(EnslaveTarget->getClass())
                    {
                        case CLASS_DRUID:
                            if (urand(0,1))
                                EnslaveTarget->CastSpell(pTarget, 8921, false);
                            else
                                EnslaveTarget->CastSpell(me, 774, false);
                            break;
                        case CLASS_HUNTER:
                            EnslaveTarget->CastSpell(pTarget, RAND(2643, 1978), false);
                            break;
                        case CLASS_MAGE:
                            EnslaveTarget->CastSpell(pTarget, RAND(44614, 30455), false);
                            break;
                        case CLASS_WARLOCK:
                            EnslaveTarget->CastSpell(pTarget, RAND(980, 686), true);
                            break;
                        case CLASS_WARRIOR:
                            EnslaveTarget->CastSpell(pTarget, RAND(46924, 845), false);
                            break;
                        case CLASS_PALADIN:
                            if (urand(0,1))
                                EnslaveTarget->CastSpell(pTarget, 853, false);
                            else
                                EnslaveTarget->CastSpell(me, 20473, false);
                            break;
                        case CLASS_PRIEST:
                            if (urand(0,1))
                                EnslaveTarget->CastSpell(pTarget, 34914, false);
                            else
                                EnslaveTarget->CastSpell(me, 139, false);
                            break;
                        case CLASS_SHAMAN:
                            if (urand(0,1))
                                EnslaveTarget->CastSpell(pTarget, 421, false);
                            else
                                EnslaveTarget->CastSpell(me, 61295, false);
                            break;
                        case CLASS_ROGUE:
                            EnslaveTarget->CastSpell(pTarget, RAND(16511, 1329), false);
                            break;
                        case CLASS_DEATH_KNIGHT:
                            if (urand(0,1))
                                EnslaveTarget->CastSpell(pTarget, 45462, true);
                            else
                                EnslaveTarget->CastSpell(pTarget, 49184, true);
                            break;
                    }
                }
                CastTimer = 3000;
            } else CastTimer -= diff;

            if (EnslaveTargetGUID)
                return;

            if (AbsorbMagicTimer <= diff)
            {
                DoCast(me, SPELL_ABSORB_MAGIC);
                AbsorbMagicTimer = urand(15000,20000);
            } else AbsorbMagicTimer -= diff;

            if (MindFogTimer <= diff)
            {
                DoCast(me, SPELL_MIND_FOG_SUMMON);
                Talk(SAY_FOG);
                MindFogTimer = 18000;
            } else MindFogTimer -= diff;

            if (UnrelentingAgonyTimer <= diff)
            {
                DoCastAOE(SPELL_UNRELENTING_AGONY);
                UnrelentingAgonyTimer = 20000;
            } else UnrelentingAgonyTimer -= diff;

            DoMeleeAttackIfReady();
        }

        void JustDied(Unit* /*pKiller*/)
        {
            Talk(SAY_DEATH);
            if (pInstance)
            {
                //pInstance->HandleGameObject(pInstance->GetGuidData(GO_ERUNAK_STONESPEAKER_DOOR), true);
                //pInstance->SetData(DATA_ERUNAK_STONESPEAKER_EVENT, DONE);
                if (Creature * erunak = pInstance->instance->GetCreature(pInstance->GetGuidData(DATA_ERUNAK_STONESPEAKER)))
                    erunak->AI()->DoAction(ACTION_VICTORY);
            }
            RemoveSummons();
        }
    };

    CreatureAI* GetAI(Creature *pCreature) const
    {
        return new boss_mindbender_ghurshaAI (pCreature);
    }
};

#define mindbenderAI boss_mindbender_ghursha::boss_mindbender_ghurshaAI

class spell_mindbender_enslave : public SpellScriptLoader
{
    public:
        spell_mindbender_enslave() : SpellScriptLoader("spell_mindbender_enslave") { }

        class spell_mindbender_enslave_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mindbender_enslave_AuraScript)

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();
                if(!caster || !target || caster->GetTypeId() != TYPEID_UNIT)
                    return;

                if (mindbenderAI * pAI = CAST_AI(mindbenderAI, caster->ToCreature()->AI()))
                    pAI->HandleEnslave(target, true);
            }

            void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();
                if(!caster || !target || caster->GetTypeId() != TYPEID_UNIT)
                    return;

                if (mindbenderAI * pAI = CAST_AI(mindbenderAI, caster->ToCreature()->AI()))
                {
                    pAI->HandleEnslave(target, false);
                    // Kill target in heroic mode if aura expired
                    if(GetId() == 91413 && GetDuration() == 0)
                        caster->Kill(target, true);
                }
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(spell_mindbender_enslave_AuraScript::HandleEffectApply, EFFECT_1, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(spell_mindbender_enslave_AuraScript::HandleEffectRemove, EFFECT_1, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_mindbender_enslave_AuraScript();
        }
};

void AddSC_boss_erunak_stonespeaker()
{
    new boss_erunak_stonespeaker();
    new boss_mindbender_ghursha();
    new spell_mindbender_enslave();
}

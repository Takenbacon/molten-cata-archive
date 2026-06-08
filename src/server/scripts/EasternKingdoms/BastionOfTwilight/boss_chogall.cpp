//#include "ScriptPCH.h"
#include "Unit.h"
#include "SpellAuraEffects.h"
#include "bastion_of_twilight.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellScript.h"

enum Spells
{
    SPELL_CORRUPTED_BLOOD_BAR_TRIGGER   = 93104,
    SPELL_CORRUPTED_BLOOD_BAR           = 93103,
    SPELL_CORRUPTED_BLOOD_EFF           = 81701,
    SPELL_FLAME_ORDERS_SUMMON           = 81186, // Summons elemental - 43671 - enter vehicle after 1 second - cast 5 secs after portal spawn
    SPELL_SHADOW_ORDERS_SUMMON          = 81558,
    SPELL_FLAME_ORDERS_SUMMON_PORTAL    = 81171,
    SPELL_SHADOW_ORDERS_SUMMON_PORTAL   = 81556,
    SPELL_CONVERSION                    = 91303, // maxtargets, should stack from diff casters
    SPELL_FURY_OF_CHOGALL               = 82524,
    SPELL_SUMMON_ADHERENT_DUMMY         = 81628,
    SPELL_SUMMON_ADHERENT_MISSILE_1     = 81611,
    SPELL_SUMMON_ADHERENT_MISSILE_2     = 81618,
    SPELL_FESTER_BLOOD                  = 82299,
    SPELL_DARKENED_CREATIONS            = 82414, // maxtargets
    SPELL_DEBILITATING_BEAM             = 82411,
    SPELL_SPILLED_BLOOD_VISUAL          = 81771,
    SPELL_CORRUPTION_OF_THE_OLD_GOD     = 82361,
    SPELL_WORSHIPPING                   = 91317,
    SPELL_WORSHIPPING_LINKED            = 92314,
    SPELL_SWAGGER_WALK                  = 93338, // #swag
    SPELL_SUMMON_SPIKED_TENTACLE        = 93315,
    // Corruption
    SPELL_ACCELERATION                  = 81836,
    SPELL_SICKNESS                      = 81829,
    SPELL_MALFORMATION                  = 82125,
    SPELL_ABSOLUTE_1                    = 82170,
    SPELL_ABSOLUTE_2                    = 82193,
    SPELL_ABSORB_FIRE_REVERSE           = 81233,
    SPELL_ABSORB_SHADOW_REVERSE         = 81565,
    SPELL_ENTER_VEHICLE                 = 43671
};

enum Events
{
    EVENT_FLAME_ORDERS                  = 1,
    EVENT_SHADOW_ORDERS,
    EVENT_CONVERSION,
    EVENT_FURY_OF_CHOGALL,
    EVENT_SUMMON_ADHERENT,
    EVENT_FESTER_BLOOD,
    EVENT_DARKENED_CREATIONS,
    EVENT_SPIKED_TENTACLE,
    EVENT_HEROIC_DEATH,
    EVENT_SHATTER_DOOR,
    EVENT_TELEPORT_DIE
};

enum Entities
{
    NPC_SHADOW_PORTAL               = 43603,
    NPC_FIRE_PORTAL                 = 43393,
    NPC_FIRE_ELEMENTAL              = 43406,
    NPC_SHADOW_LORD                 = 43592,
    NPC_CORRUPTING_ADHERENT         = 43622,
    NPC_CORRUPTION                  = 43999,
    NPC_MALFORMATION                = 43888
};

enum Texts
{
    SAY_AGGRO,
    SAY_CONVERSION,
    SAY_CORRUPTING_ADHERENT,
    SAY_CORRUPTION,
    SAY_DARKENED_CREATIONS,
    SAY_SLAY,
    SAY_EVADE,
    SAY_DEATH,
    SAY_DEATH_HEROIC
};

const Position deathPos = {-1161.89f, -798.441f, 835.8751f, 0.0f};
const Position deathTelePos = {-1130.75f, -817.314f, 467.747f, 1.995812f};

class boss_chogall : public CreatureScript
{
    struct boss_chogallAI : public BossAI
    {
        boss_chogallAI(Creature* creature) : BossAI(creature, DATA_CHOGALL) { }

        void Reset()
        {
            phase2 = false;
            _Reset();
            heroicOutro = false;
            fury = false;
            RemoveDebuffs();
        }

        void RemoveDebuffs()
        {
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ACCELERATION);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SICKNESS);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_MALFORMATION);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ABSOLUTE_1);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ABSOLUTE_2);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CORRUPTED_BLOOD_BAR);
            if(Creature* corruption = me->FindNearestCreature(NPC_CORRUPTION, 200.0f))
                corruption->RemoveAllAuras();
        }

        void EnterEvadeMode()
        {
            Talk(SAY_EVADE);
            BossAI::EnterEvadeMode();
        }

        void JustDied(Unit* /*killer*/)
        {
            if (!IsHeroic())
                Talk(SAY_DEATH);
            RemoveDebuffs();
            _JustDied();
        }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(SAY_AGGRO);
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            events.ScheduleEvent(EVENT_FLAME_ORDERS, 5000);
            events.ScheduleEvent(EVENT_CONVERSION, 11000);
            events.ScheduleEvent(EVENT_SUMMON_ADHERENT, 65000);
            DoCast(me, SPELL_CORRUPTED_BLOOD_BAR_TRIGGER, true);
            _EnterCombat();
        }

        void KilledUnit(Unit* victim)
        {
            if(victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool /*apply*/)
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_SUMMON_ADHERENT_DUMMY)
            {
                if (GetDifficulty() == RAID_DIFFICULTY_25MAN_HEROIC)
                {
                    DoCast(me, SPELL_SUMMON_ADHERENT_MISSILE_1, true);
                    DoCast(me, SPELL_SUMMON_ADHERENT_MISSILE_2, true);
                }
                else
                    DoCast(me, urand(0,1) ? SPELL_SUMMON_ADHERENT_MISSILE_1 : SPELL_SUMMON_ADHERENT_MISSILE_2, true);
            }
            else if ( caster != me && (spell->Id == SPELL_ABSORB_FIRE_REVERSE || spell->Id == SPELL_ABSORB_SHADOW_REVERSE))
            {
                DoCast(me, spell->Effects[EFFECT_0].BasePoints, false);
                caster->CastSpell(me, SPELL_ENTER_VEHICLE, true);
                caster->RemoveAurasByType(SPELL_AURA_MOD_SCALE);
            }
        }

        void SpellHitTarget(Unit* victim, const SpellInfo * spell)
        {
            if (spell->Id == RAID_MODE<uint32>(SPELL_CONVERSION, 93203, 93204, 93205))
                victim->CastSpell(me, SPELL_WORSHIPPING, false);
        }

        void JustSummoned(Creature* summon)
        {
            if(summon->GetEntry() == NPC_CORRUPTING_ADHERENT)
            {
                if(Unit* victim = me->GetVictim())
                    summon->AI()->AttackStart(victim);
                DoZoneInCombat();
            }
            else
                summon->SetDisableGravity(true);

            summons.Summon(summon);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!fury && me->HealthBelowPctDamaged(86, damage))
            {
                fury = true;
                events.ScheduleEvent(EVENT_FURY_OF_CHOGALL, 0);
                events.RescheduleEvent(EVENT_CONVERSION, 10000);
            }

            if(!phase2 && me->HealthBelowPctDamaged(25, damage))
            {
                Talk(SAY_CORRUPTION);
                summons.DespawnEntry(NPC_CORRUPTING_ADHERENT);
                phase2 = true;
                events.Reset();
                events.ScheduleEvent(EVENT_FURY_OF_CHOGALL, urand(40000, 45000));
                events.ScheduleEvent(EVENT_DARKENED_CREATIONS, 5000);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_SPIKED_TENTACLE, 25000);
                DoCast(me, SPELL_CORRUPTION_OF_THE_OLD_GOD, true);
            }
            else if (phase2 && IsHeroic())
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;
                    if (!heroicOutro)
                    {
                        heroicOutro = true;
                        Talk(SAY_DEATH_HEROIC);
                        DoCast(me, SPELL_SWAGGER_WALK, true);
                        me->SetReactState(REACT_PASSIVE);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        summons.DespawnAll();
                        me->SetWalk(true);
                        me->SetSpeed(MOVE_WALK, 1.0f, true);
                        me->GetMotionMaster()->MovePoint(0, deathPos);
                        events.Reset();
                        RemoveDebuffs();
                        events.ScheduleEvent(EVENT_HEROIC_DEATH, std::max(10000, me->GetSplineDuration()));
                    }
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim() || !CheckInRoom())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_FLAME_ORDERS:
                    DoCast(me, SPELL_FLAME_ORDERS_SUMMON_PORTAL, true);
                    events.ScheduleEvent(EVENT_SHADOW_ORDERS, 15000);
                    break;
                case EVENT_SHADOW_ORDERS:
                    DoCast(me, SPELL_SHADOW_ORDERS_SUMMON_PORTAL, true);
                    events.ScheduleEvent(EVENT_FLAME_ORDERS, 15000);
                    break;
                case EVENT_CONVERSION:
                    Talk(SAY_CONVERSION);
                    DoCast(me, SPELL_CONVERSION, true);
                    events.ScheduleEvent(EVENT_CONVERSION, fury ? 36000 : 23000);
                    break;
                case EVENT_FURY_OF_CHOGALL:
                    DoCastVictim(SPELL_FURY_OF_CHOGALL);
                    events.ScheduleEvent(EVENT_FURY_OF_CHOGALL, urand(47000, 49000));
                    break;
                case EVENT_SUMMON_ADHERENT:
                    Talk(SAY_CORRUPTING_ADHERENT);
                    DoCast(me, SPELL_SUMMON_ADHERENT_DUMMY);
                    events.ScheduleEvent(EVENT_FESTER_BLOOD, 40000);
                    events.ScheduleEvent(EVENT_SUMMON_ADHERENT, urand(90000, 93000));
                    break;
                case EVENT_FESTER_BLOOD:
                    DoCast(me, SPELL_FESTER_BLOOD);
                    break;
                case EVENT_DARKENED_CREATIONS:
                    Talk(SAY_DARKENED_CREATIONS);
                    DoCast(me, SPELL_DARKENED_CREATIONS, true);
                    events.ScheduleEvent(EVENT_DARKENED_CREATIONS, urand(20000, 25000));
                    break;
                case EVENT_SPIKED_TENTACLE:
                    DoCast(me, SPELL_SUMMON_SPIKED_TENTACLE, true);
                    events.ScheduleEvent(EVENT_SPIKED_TENTACLE, urand(25000, 26000));
                    break;
                case EVENT_HEROIC_DEATH:
                    //me->Kill(me);
                    me->CastSpell(me, 88435, true);
                    events.ScheduleEvent(EVENT_SHATTER_DOOR, 1000);
                    break;
                case EVENT_SHATTER_DOOR:
                   if (GameObject *go = me->FindNearestGameObject(GO_CHOGALL_TRAPDOOR, 200.0f))
                   {
                       go->UseDoorOrButton();
                       go->EnableCollision(false);
                   }
                   me->GetMotionMaster()->MoveFall();
                   events.ScheduleEvent(EVENT_TELEPORT_DIE, 3000);
                    break;
                case EVENT_TELEPORT_DIE:
                    me->NearTeleportTo(-1130.75f, -817.314f, 467.747f, 1.995812f);
                    me->Kill(me);
                    break;
                default:
                    break;
                }
            }

            if (!heroicOutro)
                DoMeleeAttackIfReady();
        }
    private:
        bool phase2;
        bool heroicOutro;
        bool fury;
    };

public:
    boss_chogall() : CreatureScript("boss_chogall") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_chogallAI(creature);
    }
};

class npc_chogall_portal : public CreatureScript
{
    enum
    {
        SPELL_FIRE_PORTAL_SUMMON        = 81186,
        SPELL_SHADOW_PORTAL_SUMMON      = 81558
    };

    struct npc_chogall_portalAI : public ScriptedAI
    {
        npc_chogall_portalAI(Creature* creature) : ScriptedAI(creature)
        {
            summonerGUID.Clear();
        }

        void Reset()
        {
            summonTimer = 6000;
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
        }

        void JustSummoned(Creature* summon)
        {
            if(Creature* summoner = me->GetCreature(*me, summonerGUID))
                summoner->AI()->JustSummoned(summon);
        }

        void UpdateAI(uint32 diff)
        {
            if(summonTimer <= diff)
            {
                DoCast(me, me->GetEntry() == NPC_SHADOW_PORTAL ? SPELL_SHADOW_PORTAL_SUMMON : SPELL_FIRE_PORTAL_SUMMON, true);
                me->DespawnOrUnsummon();
            }else summonTimer -= diff;
        }
private:
    uint32 summonTimer;
    ObjectGuid summonerGUID;
    };
public:
    npc_chogall_portal() : CreatureScript("npc_chogall_portal") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_chogall_portalAI(creature);
    }
};

class npc_chogall_elemental : public CreatureScript
{
    enum
    {
        SPELL_ABSORB_FIRE           = 81196,
        SPELL_ABSORB_SHADOW         = 81566,
        SPELL_RIDE_VEHICLE          = 43671,
        SPELL_FLAMING_DESTRUCTION   = 81194,
        SPELL_EMPOWERED_SHADOWS     = 81572,
        SPELL_ELEMENTAL_GROW        = 81215,
        SPELL_FIRE_SHELL            = 93276,
        SPELL_SHADOW_SHELL          = 93311,
        SPELL_SHADOW_POWER          = 93301,
        SPELL_FIRE_POWER            = 93245
    };

    struct npc_chogall_elementalAI : public ScriptedAI
    {
        npc_chogall_elementalAI(Creature* creature) : ScriptedAI(creature)
        {
            type = me->GetEntry() == NPC_SHADOW_LORD;
        }

        void Reset()
        {
            castTimer = IsHeroic() ? 10000 : 2000;
            me->SetReactState(REACT_PASSIVE);
            if(!IsHeroic())
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                DoCast(me, type ? SPELL_SHADOW_SHELL : SPELL_FIRE_SHELL, true);
            }
            else
            {
                uint32 auraId = type ? SPELL_SHADOW_POWER : SPELL_FIRE_POWER;
                DoCast(me, auraId, true);
                if (Aura * aur = me->GetAura(auraId))
                    aur->SetStackAmount(10);
            }
        }

        bool sOnDummyEffect(Unit* /*caster*/, uint32 spellId, SpellEffIndex /*effIndex*/)
        {
            if (spellId == type ? SPELL_SHADOW_POWER : SPELL_FIRE_POWER)
            {
                Aura * aur = me->GetAura(spellId);
                uint8 hp = me->GetHealthPct() / 10;
                uint8 stacks = aur->GetStackAmount() / 10;

                if (hp != stacks)
                    aur->SetStackAmount(hp);

                return true;
            }
            return  false;
        }

        void MoveInLineOfSight(Unit* /*who*/) { }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPctDamaged(2, damage))
            {
                damage = 0;
                me->SetHealth(1);
                if (!me->HasAura(type ? SPELL_SHADOW_SHELL : SPELL_FIRE_SHELL))
                    DoCast(me, type ? SPELL_SHADOW_SHELL : SPELL_FIRE_SHELL, true);
            }
        }

        void OnControlVehicle(Unit* base, int8 /*seatId*/, bool apply)
        {
            if (apply)
            {
                base->setAttackTimer(BASE_ATTACK, 4000);
                instakillTimer = 5000;
                me->RemoveAurasDueToSpell(SPELL_ELEMENTAL_GROW);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (castTimer)
            {
                if(castTimer <= diff)
                {
                    DoCast(me, type ? SPELL_ABSORB_SHADOW_REVERSE : SPELL_ABSORB_FIRE_REVERSE, true);
                    DoCast(me, type ? SPELL_SHADOW_SHELL : SPELL_FIRE_SHELL, true);
                    castTimer = 0;
                }else castTimer -= diff;
            }

            if (instakillTimer)
            {
                if (instakillTimer <= diff)
                {
                    me->DisappearAndDie();
                    instakillTimer = 0;
                }else instakillTimer -= diff;
            }
        }
    private:
        uint32 castTimer;
        uint32 instakillTimer;
        uint8 type;
    };
public:
    npc_chogall_elemental() : CreatureScript("npc_chogall_elemental") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_chogall_elementalAI(creature);
    };
};

class npc_corrupting_adherent : public CreatureScript
{
    enum
    {
        SPELL_SPILLED_BLOOD                 = 81757,
        SPELL_FESTER_BLOOD_SCRIPT           = 82337,
        SPELL_FESTERED_BLOOD_SUMMON         = 82333,
        SPELL_CORRUPTING_CRASH              = 81685,
        SPELL_DEPRAVITY                     = 81713,

        NPC_BLOOD                           = 43707,

        EVENT_DEPRAVITY                     = 1,
        EVENT_CORRUPTING_CRASH,
        EVENT_SPAWN_UNROOT
    };

    struct npc_corrupting_adherentAI : public ScriptedAI
    {
        npc_corrupting_adherentAI(Creature* creature) : ScriptedAI(creature)
        {
            died = false;
            summonerGUID.Clear();
            poolTimer = 0;
            SetCombatMovement(false);
        }

        void Reset()
        {
            events.Reset();
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if(spell->Id == sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_FESTER_BLOOD_SCRIPT, caster) && died)
            {
                for(uint8 i=0; i<4; ++i)
                    DoCast(me, SPELL_FESTERED_BLOOD_SUMMON);
            }

            if (Spell * curSpell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                if(curSpell->GetSpellInfo()->Id == sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_DEPRAVITY, me))
                    for (uint8 i = 0; i < 3; ++i)
                        if (spell->Effects[i].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                            me->InterruptSpell(CURRENT_GENERIC_SPELL, false);
        }

        void JustSummoned(Creature* summon)
        {
            if (summon->GetEntry() != NPC_BLOOD)
                return;

            if(Creature* summoner = me->GetCreature(*me, summonerGUID))
                summoner->AI()->JustSummoned(summon);
        }

        void EnterCombat(Unit* /*victim*/)
        {
            events.ScheduleEvent(EVENT_DEPRAVITY, urand(6000, 7000));
            events.ScheduleEvent(EVENT_CORRUPTING_CRASH, 11000);
            events.ScheduleEvent(EVENT_SPAWN_UNROOT, 1000);
            DoZoneInCombat();
        }

        void AttackStart(Unit* victim)
        {
            if(died)
                return;
            ScriptedAI::AttackStart(victim);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if(died)
            {
                damage = 0;
                return;
            }

            if(damage > me->GetHealth())
            {
                died = true;
                damage = 0;
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->RemoveAllAuras();
                me->SetHealth(0);
                AttackStop();
                poolTimer = 3000;
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (died)
            {
                if (poolTimer)
                {
                    if (poolTimer <= diff)
                    {
                        DoCast(me, SPELL_SPILLED_BLOOD_VISUAL, true);
                        DoCast(me, SPELL_SPILLED_BLOOD, true);
                        poolTimer = 0;
                    }else poolTimer -= diff;
                }
                return;
            }

            if(!UpdateVictim())
                return;

            events.Update(diff);

            if(me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if(uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                case EVENT_SPAWN_UNROOT:
                    SetCombatMovement(true);
                    DoStartMovement(me->GetVictim());
                    break;
                case EVENT_DEPRAVITY:
                    DoCast(me, SPELL_DEPRAVITY, false);
                    events.ScheduleEvent(EVENT_DEPRAVITY, urand(10000, 12000));
                    break;
                case EVENT_CORRUPTING_CRASH:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_CORRUPTING_CRASH, false);
                    events.ScheduleEvent(EVENT_CORRUPTING_CRASH, urand(5000, 7000));
                    break;
                }
            }
            DoMeleeAttackIfReady();
        }
    private:
        bool died;
        ObjectGuid summonerGUID;
        uint32 poolTimer;
        EventMap events;
    };
public:
    npc_corrupting_adherent() : CreatureScript("npc_corrupting_adherent") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_corrupting_adherentAI(creature);
    }
};

class npc_blood_of_the_old_god : public CreatureScript
{
    struct npc_blood_of_the_old_godAI : public ScriptedAI
    {
        npc_blood_of_the_old_godAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
        }

        void IsSummonedBy(Unit* )
        {
            me->SetReactState(REACT_PASSIVE);
            DoZoneInCombat(me, 200.0f);

            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 300.0f, true))
            {
                me->Attack(target, true);
                me->GetMotionMaster()->MoveChase(target);
            }
        }
    };
public:
    npc_blood_of_the_old_god() : CreatureScript("npc_blood_of_the_old_god") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_blood_of_the_old_godAI(creature);
    }
};

class npc_darkened_creation : public CreatureScript
{
    enum
    {
        SPELL_DEBILITATING_BEAM = 82411,
        SPELL_SUMMON_VISUAL     = 82452,
        SPELL_VOID_ZONE_VISUAL  = 82397,
        SPELL_TRANSFORM         = 82451
    };

    struct npc_darkened_creationAI : public ScriptedAI
    {
        npc_darkened_creationAI(Creature* creature) : ScriptedAI(creature)
        {
            SetCombatMovement(false);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            spawnTimer = 3000;
        }

        void Reset()
        {
            castTimer = 2000;
            me->SetCorpseDelay(0);
            DoCast(me, SPELL_SUMMON_VISUAL, true);
        }

        void UpdateAI(uint32 diff)
        {
            if (spawnTimer)
            {
                if (spawnTimer <= diff)
                {
                    DoCast(me, SPELL_VOID_ZONE_VISUAL, true);
                    DoCast(me, SPELL_TRANSFORM, true);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    DoZoneInCombat();
                    spawnTimer = 0;
                }else spawnTimer -= diff;

                return;
            }

            if(!UpdateVictim())
                return;

            if(me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if(castTimer <= diff)
            {
                DoCast(SELECT_TARGET_NEAREST, SPELL_DEBILITATING_BEAM, false, 0, 0.0f, true, -int32(sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_DEBILITATING_BEAM, me)));
                castTimer = 500;
            }else castTimer -= diff;
        }
    private:
        uint32 castTimer;
        uint32 spawnTimer;
    };

public:
    npc_darkened_creation() : CreatureScript("npc_darkened_creation") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_darkened_creationAI(creature);
    }
};

class npc_malformation : public CreatureScript
{
    enum
    {
        SPELL_SHADOW_BOLT           = 82151
    };

    struct npc_malformationAI : public ScriptedAI
    {
        npc_malformationAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            actionTimer = 1000;
            done = false;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            if(InstanceScript * instance = me->GetInstanceScript())
                if(Creature * chogall = me->GetCreature(*me, instance->GetGuidData(DATA_CHOGALL)))
                    chogall->AI()->JustSummoned(me);
        }

        void UpdateAI(uint32 diff)
        {
            if(!done)
            {
                if(actionTimer <= diff)
                {
                    done = true;
                    if(TempSummon * temp = me->ToTempSummon())
                        if(Unit* summoner = temp->GetSummoner())
                            if(summoner->IsAlive() && summoner->GetVehicleKit())
                            {
                                me->EnterVehicle(summoner);
                                me->AddThreat(summoner, 100000.0f);
                            }
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                    actionTimer = 2000;
                }else actionTimer -= diff;
            }
            else
            {
                if(!UpdateVictim())
                    return;

                if(actionTimer > diff)
                {
                    actionTimer -= diff;
                    return;
                }

                if(me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                DoCast(SELECT_TARGET_RANDOM, SPELL_SHADOW_BOLT, false, 1);
                actionTimer = 2500;
            }
        }
    private:
        bool done;
        uint32 actionTimer;
    };
public:
    npc_malformation() : CreatureScript("npc_malformation") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_malformationAI(creature);
    }
};

class spell_fester_blood : public SpellScriptLoader
{
    class spell_fester_blood_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_fester_blood_SpellScript)

        void FilterTargets1(WorldObjectList &unitList)
        {
            for(WorldObjectList::iterator itr = unitList.begin(); itr != unitList.end();)
            {
                Unit* unit = (*itr)->ToUnit();
                if(!unit->HasAura(SPELL_SPILLED_BLOOD_VISUAL))
                    itr = unitList.erase(itr);
                else
                    ++itr;
            }
        }

        void FilterTargets2(WorldObjectList &unitList)
        {
            for(WorldObjectList::iterator itr = unitList.begin(); itr != unitList.end();)
            {
                Unit* unit = (*itr)->ToUnit();
                if(unit->HasAura(SPELL_SPILLED_BLOOD_VISUAL))
                    itr = unitList.erase(itr);
                else
                    ++itr;
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_fester_blood_SpellScript::FilterTargets1, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_fester_blood_SpellScript::FilterTargets2, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

public:
    spell_fester_blood() : SpellScriptLoader("spell_fester_blood") { }

    SpellScript * GetSpellScript() const
    {
        return new spell_fester_blood_SpellScript();
    }
};

class spell_chogall_corrupted_blood : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void FilterTargets(WorldObjectList &unitList)
        {
            for(WorldObjectList::iterator itr = unitList.begin(); itr != unitList.end();)
            {
                Unit* unit = (*itr)->ToUnit();
                if(unit->HasAura(GetSpellInfo()->Id))
                    itr = unitList.erase(itr);
                else
                {
                    unit->SetPower(POWER_ALTERNATE_POWER, 0);
                    unit->RemoveAurasDueToSpell(SPELL_CORRUPTED_BLOOD_EFF);
                    ++itr;
                }
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };
public:
    spell_chogall_corrupted_blood() : SpellScriptLoader("spell_chogall_corrupted_blood") { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl();
    }
};

class spell_chogall_corrupted_blood_eff : public SpellScriptLoader
{
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl)

        void HandleEffectCalcSpellMod(AuraEffect const* aurEff, SpellModifier* & /*spellMod*/)
        {
            this->GetUnitOwner()->SetPower(POWER_ALTERNATE_POWER, aurEff->GetBase()->GetStackAmount());
        }

        void Register()
        {
            DoEffectCalcSpellMod += AuraEffectCalcSpellModFn(aura_script_impl::HandleEffectCalcSpellMod, EFFECT_0, SPELL_AURA_MOD_MECHANIC_DAMAGE_TAKEN_PERCENT);
        }
    };

public:
    spell_chogall_corrupted_blood_eff() : SpellScriptLoader("spell_chogall_corrupted_blood_eff") { }

    AuraScript * GetAuraScript() const
    {
        return new aura_script_impl;
    }
};

class spell_chogall_corruption : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void AddCorruption()
        {
            Unit* target = GetHitUnit();
            if(!target)
                return;
            uint32 stackAmount = 0;
            Aura * aur = target->GetAura(SPELL_CORRUPTED_BLOOD_EFF);

            if(aur)
                stackAmount = aur->GetStackAmount();

            uint32 corruption = 0;
            switch(GetSpellInfo()->SpellDifficultyId)
            {
            case 3306: // Spilled Blood of the Old God
            case 3288: // Sprayed Corruption
            case 3315: // Corrupted Sickness
            case 3318: // Corrupted Bite
                corruption = 5;
                break;
            case 3307: // Depravity
            case 3310: // Corrupted Crash
                corruption = 10;
                break;
            case 3305: // Corrupted Blood of the Old God
                corruption = 1;
                break;
            case 3314: // Corruption: Accelerated
                corruption = 2;
                break;
            }

            // TODO: Rewrite this part when support for player vehicle_accessories is added
            if(stackAmount)
            {
                const uint32 stages[4] = {25, 50, 75, 100};
                for(uint32 i=0; i<4; ++i)
                {
                    if(stackAmount < stages[i] && stackAmount + corruption >= stages[i])
                    {
                        switch(i)
                        {
                        case 0:
                            target->CastSpell(target, SPELL_ACCELERATION, true);
                            break;
                        case 1:
                            target->CastSpell(target, SPELL_SICKNESS, true);
                            break;
                        case 2:
                            target->CastSpell(target, SPELL_MALFORMATION, true);
                            target->SummonCreature(NPC_MALFORMATION, 0.0f, 0.0f, 0.0f, 0.0f, TEMPSUMMON_DEAD_DESPAWN);
                            break;
                        case 3:
                            target->CastSpell(target, SPELL_ABSOLUTE_1, true);
                            target->CastSpell(target, SPELL_ABSOLUTE_2, true);
                            break;
                        }
                        break;
                    }
                }
            }

            if(!aur)
                aur = target->AddAura(SPELL_CORRUPTED_BLOOD_EFF, target);

            aur->ModStackAmount(corruption);
        }

        void Register()
        {
            OnHit += SpellHitFn(script_impl::AddCorruption);
        }
    };

public:
    spell_chogall_corruption() : SpellScriptLoader("spell_chogall_corruption") { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl();
    }
};

class spell_chogall_elemental_aura : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void HandlePeriodic(AuraEffect const * /*aurEff*/)
        {
            Unit* target = GetTarget();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            uint32 spellId = GetSpellInfo()->Effects[EFFECT_0].TriggerSpell;
            spellId = sSpellMgr->GetSpellIdForDifficulty(spellId, GetCaster());
            int32 pct = target->GetHealthPct() / 10;

            if (pct)
            {
                if (!sSpellMgr->GetSpellInfo(spellId))
                    return;

                if (Aura * aur = caster->AddAura(spellId, caster))
                    aur->SetStackAmount(pct);
            }
            else
                caster->CastSpell(caster, spellId, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_chogall_elemental_aura() : SpellScriptLoader("spell_chogall_elemental_aura") { }

    AuraScript * GetAuraScript() const
    {
        return new aura_impl();
    }
};

class spell_worshipping : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Player * owner = GetUnitOwner()->ToPlayer();
            if (owner)
            {
                owner->SetClientControl(owner, false);
                owner->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_STUNNED);
            }
        }

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Player * owner = GetUnitOwner()->ToPlayer();
            if (owner)
            {
                owner->SetClientControl(owner, true);
                owner->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_STUNNED);
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(aura_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_worshipping() : SpellScriptLoader("spell_worshipping") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class npc_spiked_tentacle : public CreatureScript
{
    struct npc_spiked_tentacleAI : public ScriptedAI
    {
        npc_spiked_tentacleAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetDisableGravity(true);
            SetCombatMovement(false);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetFloatValue(UNIT_FIELD_COMBATREACH, 12.0f);
        }

        void IsSummonedBy(Unit* summoner)
        {
            if (Unit* owner = summoner->ToTempSummon()->GetSummoner())
                owner->ToCreature()->AI()->JustSummoned(me);
        }
    };

public:
    npc_spiked_tentacle() : CreatureScript("npc_spiked_tentacle") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_spiked_tentacleAI(creature);
    }
};

class spell_corruption_sickness : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            if (Unit* caster = GetCaster())
                targets.remove(caster);
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ALLY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_1, TARGET_UNIT_CONE_ALLY);
        }
    };

public:
    spell_corruption_sickness() : SpellScriptLoader("spell_corruption_sickness") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_chogall_buff : public SpellScriptLoader
{
    enum
    {
        SPELL_EMPOWERED_SHADOWS         = 3320,
        SPELL_UNLEASHED_SHADOWS         = 3321,
        SPELL_FLAMING_DESTRUCTION       = 3329,
        SPELL_FLAMING_DESTRUCTION_DMG   = 3322
    };

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target)
                return;

            if (!target->GetMap()->IsHeroic())
                return;

            uint32 diffId = 0;

            if (GetSpellInfo()->SpellDifficultyId == SPELL_UNLEASHED_SHADOWS)
                diffId = SPELL_EMPOWERED_SHADOWS;
            else
                diffId = SPELL_FLAMING_DESTRUCTION;

            const SpellDifficultyEntry * spell = sSpellDifficultyStore.LookupEntry(diffId);

            if (int32 auraCnt = caster->GetAuraCount(spell->SpellID[caster->GetMap()->GetDifficulty()]))
            {
                if (auraCnt == 1)
                    return;

                float dmg = (float)GetHitDamage();
                dmg *= 1.0f + 0.1 * auraCnt;
                SetHitDamage(int32(dmg));
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };
public:
    spell_chogall_buff() : SpellScriptLoader("spell_chogall_buff") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

void AddSC_boss_chogall()
{
    new boss_chogall();
    new npc_chogall_portal();
    new npc_chogall_elemental();
    new npc_corrupting_adherent();
    new npc_darkened_creation();
    new npc_malformation();
    new spell_fester_blood();
    new spell_chogall_corrupted_blood();
    new spell_chogall_corrupted_blood_eff();
    new spell_chogall_corruption();
    new spell_chogall_elemental_aura();
    new spell_worshipping();
    new npc_spiked_tentacle();
    new npc_blood_of_the_old_god();
    new spell_corruption_sickness();
    new spell_chogall_buff();
}

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

enum
{
    SPELL_MIRROR_IMAGE_E            = 74262,
    SPELL_MIRROR_IMAGE_N            = 74263,
    SPELL_MIRROR_IMAGE_W            = 74261,
    SPELL_MIRROR_IMAGE_SKY_E        = 69939,
    SPELL_MIRROR_IMAGE_SKY_N        = 69936,
    SPELL_MIRROR_IMAGE_SKY_W        = 69940,
    SPELL_ASTRAL_RAIN_PHASE_1       = 74134,
    SPELL_ASTRAL_RAIN_PHASE_2       = 74365,
    SPELL_ASTRAL_RAIN_PHASE_3       = 74371,
    SPELL_CELESTIAL_CALL_PHASE_1    = 74362,
    SPELL_CELESTIAL_CALL_PHASE_2    = 74355,
    SPELL_CELESTIAL_CALL_PHASE_3    = 74364,
    SPELL_VEIL_OF_SKY_PHASE_1       = 74133,
    SPELL_VEIL_OF_SKY_PHASE_2       = 74372,
    SPELL_VEIL_OF_SKY_PHASE_3       = 74373,
    SPELL_ASTRAL_RAIN_CONTROLLER    = 74381,
    SPELL_ARCANE_BARRAGE            = 74374,

    NORMAL_SUBPHASE_1               = 0,
    NORMAL_SUBPHASE_2               = 1,
    NORMAL_SUBPHASE_3               = 2,
    SUBPHASE_COUNT                  = 3,

    DATA_ASTRAL_RAIN_IMAGE          = 0,
    DATA_CELESTIAL_CALL_IMAGE       = 1,
    DATA_VEIL_OF_SKY_IMAGE          = 2,
    IMAGES_COUNT                    = 3,
    DATA_CURRENT_PHASE              = 4,

    ACTION_SHIELD_REMOVED           = 1,
};

const uint32 SummonImageSpell[IMAGES_COUNT]=
{
    SPELL_MIRROR_IMAGE_E,
    SPELL_MIRROR_IMAGE_N,
    SPELL_MIRROR_IMAGE_W,
};

const uint32 SummonStarrySkySpell[IMAGES_COUNT]=
{
    SPELL_MIRROR_IMAGE_SKY_E,
    SPELL_MIRROR_IMAGE_SKY_N,
    SPELL_MIRROR_IMAGE_SKY_W,
};

const uint32 AstralRainSpell[SUBPHASE_COUNT]=
{
    SPELL_ASTRAL_RAIN_PHASE_1,
    SPELL_ASTRAL_RAIN_PHASE_2,
    SPELL_ASTRAL_RAIN_PHASE_3,
};

const uint32 CelestialCallSpell[SUBPHASE_COUNT]=
{
    SPELL_CELESTIAL_CALL_PHASE_1,
    SPELL_CELESTIAL_CALL_PHASE_2,
    SPELL_CELESTIAL_CALL_PHASE_3,
};

const uint32 VeilOfSkySpell[SUBPHASE_COUNT]=
{
    SPELL_VEIL_OF_SKY_PHASE_1,
    SPELL_VEIL_OF_SKY_PHASE_2,
    SPELL_VEIL_OF_SKY_PHASE_3,
};

class boss_isiset : public CreatureScript
{
    public:
        boss_isiset() : CreatureScript("boss_isiset") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_ISISET) { }

            enum
            {
                EVENT_SUMMON_MIRROR_IMAGES              = 1,
                EVENT_ACTIVATE_MIRROR_IMAGES            = 2,
                EVENT_DESPAWN_MIRROR_IMAGES             = 3,
                EVENT_ASTRAL_RAIN                       = 4,
                EVENT_MANA_SHIELD                       = 5,
                EVENT_ASTRAL_FAMILIAR                   = 6,
                EVENT_SUPERNOVA                         = 7,

                SPELL_ASTRAL_SHIFT_EXPLOSION_SUMMON     = 74333,
                SPELL_ASTRAL_SHIFT_EXPLOSION_VISUAL     = 74331,
                SPELL_SUMMON_STARRY_SKY                 = 69941,
                SPELL_MIRROR_IMAGE_SUMMON_IMAGES        = 74264,
                SPELL_MANA_SHIELD_CONTROLLER_SPELL      = 74382,
                SPELL_ASTRAL_FAMILIAR_CONTROLLER_SPELL  = 74383,
                SPELL_SUPERNOVA                         = 74136,
                SPELL_ASTRAL_SHIFT_INVIS                = 74312,

                NPC_ASTRAL_RAIN                         = 39720,
                NPC_CELESTIAL_CALL                      = 39721,
                NPC_VEIL_OF_SKY                         = 39722,
                NPC_ASTRAL_SHIFT_EXPLOSION_VISUAL       = 39787,
                NPC_SPATIAL_FLUX                        = 39612,

                ISISET_EMOTE_START_SUPERNOVA            = 0,
                ISISET_YELL_SUPERNOVA                   = 1,
                ISISET_YELL_ENTER_COMBAT                = 2,
                ISISET_YELL_KILL_PLAYER                 = 3,
                ISISET_YELL_SUMMON_IMAGES               = 4,
                ISISET_YELL_DIED                        = 5,
            };

            ObjectGuid imagesGUID[IMAGES_COUNT];
            uint8 imagesDATA[IMAGES_COUNT];
            uint8 normalSubPhase;
            uint8 healthPctToNexPhase;
            bool canSetImageData;

            void Reset()
            {
                _Reset();
                canSetImageData = false;
                memset(&imagesDATA, IN_PROGRESS, sizeof(imagesDATA));
                normalSubPhase = NORMAL_SUBPHASE_1;
                healthPctToNexPhase = 66;
                DespawnImages();
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void DespawnImages()
            {
                for (int id = DATA_ASTRAL_RAIN_IMAGE; id < IMAGES_COUNT; ++id)
                    if (Creature* image = Unit::GetCreature(*me, imagesGUID[id]))
                        image->DespawnOrUnsummon();

                memset(&imagesGUID, 0, sizeof(imagesGUID));
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case DATA_ASTRAL_RAIN_IMAGE:
                    case DATA_CELESTIAL_CALL_IMAGE:
                    case DATA_VEIL_OF_SKY_IMAGE:
                        return imagesDATA[type];
                    case DATA_CURRENT_PHASE: return normalSubPhase;
                }

                return 0;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type < IMAGES_COUNT && canSetImageData)
                {
                    if (data == DONE)
                    {
                        for (int id = DATA_ASTRAL_RAIN_IMAGE; id < IMAGES_COUNT; ++id)
                            if (Creature* image = Unit::GetCreature(*me, imagesGUID[id]))
                                image->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                        canSetImageData = false;
                        imagesDATA[type] = data;
                        events.ScheduleEvent(EVENT_DESPAWN_MIRROR_IMAGES, 2000);
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (IsHeroic())
                    me->SummonCreature(NPC_SPATIAL_FLUX, -482.35f, 414.21f, 343.94f, 4.27f);

                _EnterCombat();
                Talk(ISISET_YELL_ENTER_COMBAT);
                events.ScheduleEvent(EVENT_ASTRAL_RAIN, urand(2000, 10000));
                events.ScheduleEvent(EVENT_MANA_SHIELD, urand(2000, 10000));
                events.ScheduleEvent(EVENT_ASTRAL_FAMILIAR, urand(2000, 10000));
                events.ScheduleEvent(EVENT_SUPERNOVA, urand(5000, 25000));
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_ASTRAL_RAIN:
                        imagesGUID[DATA_ASTRAL_RAIN_IMAGE] = summoned->GetGUID();
                        return;
                    case NPC_CELESTIAL_CALL:
                        imagesGUID[DATA_CELESTIAL_CALL_IMAGE] = summoned->GetGUID();
                        return;
                    case NPC_VEIL_OF_SKY:
                        imagesGUID[DATA_VEIL_OF_SKY_IMAGE] = summoned->GetGUID();
                        return;
                    case NPC_ASTRAL_SHIFT_EXPLOSION_VISUAL:
                        summoned->CastSpell(summoned, SPELL_ASTRAL_SHIFT_EXPLOSION_VISUAL, false);
                        return;
                }

                summons.Summon(summoned);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(ISISET_YELL_DIED);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SHIELD_REMOVED)
                    events.ScheduleEvent(EVENT_MANA_SHIELD, urand(5000, 15000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(ISISET_YELL_KILL_PLAYER);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= healthPctToNexPhase && !me->IsInEvadeMode())
                {
                    if (normalSubPhase == NORMAL_SUBPHASE_1)
                    {
                        normalSubPhase = NORMAL_SUBPHASE_2;
                        healthPctToNexPhase = 33;
                    }
                    else
                    {
                        normalSubPhase = NORMAL_SUBPHASE_3;
                        healthPctToNexPhase = 0;
                    }

                    canSetImageData = true;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    AttackStop();
                    me->RemoveAllAuras();
                    me->CastStop();
                    Talk(ISISET_YELL_SUMMON_IMAGES);
                    me->CastSpell(me, SPELL_SUMMON_STARRY_SKY, false);
                    events.Reset();
                    events.ScheduleEvent(EVENT_SUMMON_MIRROR_IMAGES, 1000);
                }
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
                        case EVENT_ASTRAL_RAIN:
                            me->CastSpell(me, SPELL_ASTRAL_RAIN_CONTROLLER, false);
                            events.ScheduleEvent(EVENT_ASTRAL_RAIN, urand(10000, 35000));
                            break;
                        case EVENT_MANA_SHIELD:
                            me->CastSpell(me, SPELL_MANA_SHIELD_CONTROLLER_SPELL, false);
                            break;
                        case EVENT_ASTRAL_FAMILIAR:
                            me->CastSpell(me, SPELL_ASTRAL_FAMILIAR_CONTROLLER_SPELL, false);
                            events.ScheduleEvent(EVENT_ASTRAL_FAMILIAR, urand(10000, 35000));
                            break;
                        case EVENT_SUPERNOVA:
                            Talk(ISISET_YELL_SUPERNOVA);
                            Talk(ISISET_EMOTE_START_SUPERNOVA);
                            me->CastSpell(me, SPELL_SUPERNOVA, false);
                            events.ScheduleEvent(EVENT_SUPERNOVA, urand(10000, 35000));
                            break;
                        case EVENT_SUMMON_MIRROR_IMAGES:
                            DespawnImages();
                            me->CastSpell(me, SPELL_ASTRAL_SHIFT_INVIS, false);
                            me->CastSpell(me, SPELL_ASTRAL_SHIFT_EXPLOSION_SUMMON, false);
                            me->CastSpell(me, SPELL_MIRROR_IMAGE_SUMMON_IMAGES, false);
                            events.ScheduleEvent(EVENT_ACTIVATE_MIRROR_IMAGES, 1000);
                            break;
                        case EVENT_ACTIVATE_MIRROR_IMAGES:
                            {
                                for (int id = DATA_ASTRAL_RAIN_IMAGE; id < IMAGES_COUNT; ++id)
                                {
                                    if (Creature* image = Unit::GetCreature(*me, imagesGUID[id]))
                                    {
                                        image->SetReactState(REACT_AGGRESSIVE);
                                        image->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                        image->SetInCombatWithZone();
                                    }
                                }
                            }
                            break;
                        case EVENT_DESPAWN_MIRROR_IMAGES:
                            {
                                DespawnImages();
                                me->RemoveAura(SPELL_ASTRAL_SHIFT_INVIS);
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                events.Reset();
                                events.ScheduleEvent(EVENT_SUPERNOVA, urand(5000, 25000));

                                if (imagesDATA[DATA_ASTRAL_RAIN_IMAGE] == IN_PROGRESS)
                                    events.ScheduleEvent(EVENT_ASTRAL_RAIN, urand(2000, 10000));

                                if (imagesDATA[DATA_VEIL_OF_SKY_IMAGE] == IN_PROGRESS)
                                    events.ScheduleEvent(EVENT_MANA_SHIELD, urand(2000, 10000));

                                if (imagesDATA[DATA_CELESTIAL_CALL_IMAGE] == IN_PROGRESS)
                                    events.ScheduleEvent(EVENT_ASTRAL_FAMILIAR, urand(2000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct isitet_image_ai : public ScriptedAI
{
    isitet_image_ai(Creature* creature)
        : ScriptedAI(creature)
        , instance(creature->GetInstanceScript())
    { }

    enum
    {
        SPELL_IMAGE_EXPLOSION = 74301,
    };

    InstanceScript* instance;
    EventMap events;

    void InitializeAI()
    {
        ASSERT(instance);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        Reset();
    }

    void Reset()
    {
        events.Reset();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (damage >= me->GetHealth())
        {
            damage = 0;
            events.Reset();
            me->CastStop();
            me->RemoveAllAuras();
            me->CastSpell(me, SPELL_IMAGE_EXPLOSION, true);

            if (Creature* isiset = Unit::GetCreature(*me, instance->GetGuidData(DATA_ISISET)))
                if (isiset->IsAIEnabled())
                    isiset->AI()->SetData(DATA_ASTRAL_RAIN_IMAGE, DONE);
        }
    }
};

class npc_isiset_astral_rain : public CreatureScript
{
    public:
        npc_isiset_astral_rain() : CreatureScript("npc_isiset_astral_rain") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public isitet_image_ai
        {
            creature_script_impl(Creature* creature) : isitet_image_ai(creature) { }

            enum
            {
                EVENT_ASTRAL_RAIN   = 1,
            };

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_ASTRAL_RAIN, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ASTRAL_RAIN)
                {
                    me->CastSpell(me, SPELL_ASTRAL_RAIN_CONTROLLER, false);
                    events.ScheduleEvent(EVENT_ASTRAL_RAIN, urand(8000, 16000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_isiset_celestial_call : public CreatureScript
{
    public:
        npc_isiset_celestial_call() : CreatureScript("npc_isiset_celestial_call") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public isitet_image_ai
        {
            creature_script_impl(Creature* creature) : isitet_image_ai(creature) { }

            enum
            {
                EVENT_ARCANE_BARRAGE    = 1,
            };

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_BARRAGE)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                        me->CastSpell(target, SPELL_ARCANE_BARRAGE, false);

                    events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 2500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_isiset_veil_of_sky : public CreatureScript
{
    public:
        npc_isiset_veil_of_sky() : CreatureScript("npc_isiset_veil_of_sky") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public isitet_image_ai
        {
            creature_script_impl(Creature* creature) : isitet_image_ai(creature) { }

            enum
            {
                EVENT_VEIL_OF_SKY   = 1,
            };

            void DoAction(int32 action)
            {
                if (action == ACTION_SHIELD_REMOVED)
                    events.ScheduleEvent(EVENT_VEIL_OF_SKY, urand(5000, 10000));
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_VEIL_OF_SKY, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_VEIL_OF_SKY)
                    me->CastSpell(me, 74133, false);

                DoMeleeAttackIfReady();
            }
        };
};

class npc_isiset_celestial_familiar : public CreatureScript
{
    public:
        npc_isiset_celestial_familiar() : CreatureScript("npc_isiset_celestial_familiar") { }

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
                EVENT_ACTIVATE          = 1,
                EVENT_ARCANE_BARRAGE    = 2,

                SPELL_ADDS_STATE_VISUAL = 74356,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetInCombatWithZone();
                events.ScheduleEvent(EVENT_ACTIVATE, 1000);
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
                        case EVENT_ACTIVATE:
                            me->CastSpell(me, SPELL_ADDS_STATE_VISUAL, false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 1000);
                            break;
                        case EVENT_ARCANE_BARRAGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_ARCANE_BARRAGE, false);

                                events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 2500);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_isiset_spatial_flux : public CreatureScript
{
    public:
        npc_isiset_spatial_flux() : CreatureScript("npc_isiset_spatial_flux") { }

    private:
        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SUMMON                = 1,

                SPELL_ENERGY_FLUX_BEAM      = 74043,
                SPELL_ENERGY_FLUX_SUMMON    = 74041,
            };

            EventMap events;

            void Reset()
            {
                me->SetReactState(REACT_AGGRESSIVE);
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                events.ScheduleEvent(EVENT_SUMMON, 1000);
            }

            void JustSummoned(Creature* summoned)
            {
                summoned->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.0f);
                summoned->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.0f);
                summoned->SetReactState(REACT_PASSIVE);
                summoned->SetInCombatWithZone();
                me->CastSpell(summoned, SPELL_ENERGY_FLUX_BEAM, false);

                if (Unit* target = summoned->SelectNearestPlayer(30.0f))
                    summoned->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SUMMON)
                {
                    me->CastSpell((Unit*)NULL, SPELL_ENERGY_FLUX_SUMMON, false);
                    events.ScheduleEvent(EVENT_SUMMON, 10000);
                }
            }
        };
};

class spell_isiset_summon_controller : public SpellScriptLoader
{
    public:
        spell_isiset_summon_controller(const char* scriptName, uint32 const * summonSpellArray)
            : SpellScriptLoader(scriptName)
            , m_summonSpellArray(summonSpellArray)
        { }

        uint32 const * m_summonSpellArray;

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 const * summonSpellArray)
                : m_summonSpellArray(summonSpellArray)
            { }

        private:
            uint32 const * m_summonSpellArray;

            void Function(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target && caster->IsAIEnabled())
                    for (uint32 type = DATA_ASTRAL_RAIN_IMAGE; type < IMAGES_COUNT; ++type)
                        if (caster->GetAI()->GetData(type) != DONE)
                            caster->CastSpell(target, m_summonSpellArray[type], true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Function, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl(m_summonSpellArray);
        }
};

class spell_isiset_image_controller : public SpellScriptLoader
{
    public:
        spell_isiset_image_controller(const char* scriptName, uint32 const * imageSpellArray, uint32 const imageType)
            : SpellScriptLoader(scriptName)
            , m_imageSpellArray(imageSpellArray)
            , m_imageType(imageType)
        { }

        uint32 const * m_imageSpellArray;
        uint32 const m_imageType;

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 const * imageSpellArray, uint32 const imageType)
                : m_imageSpellArray(imageSpellArray)
                , m_imageType(imageType)
            { }

        private:
            uint32 const * m_imageSpellArray;
            uint32 const m_imageType;

            void Function(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target && caster->IsAIEnabled())
                    if (caster->GetAI()->GetData(m_imageType) != DONE)
                        caster->CastSpell(target, m_imageSpellArray[caster->GetAI()->GetData(DATA_CURRENT_PHASE)], true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Function, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl(m_imageSpellArray, m_imageType);
        }
};

class spell_isiset_image_explosion : public SpellScriptLoader
{
    public:
        spell_isiset_image_explosion() : SpellScriptLoader("spell_isiset_image_explosion") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void EffectDeath(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Creature* image = target ? target->ToCreature() : NULL;

                if (image)
                {
                    image->SetReactState(REACT_PASSIVE);
                    image->AttackStop();
                    image->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                    image->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                }
            }

            void EffectRevive(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Creature* image = target ? target->ToCreature() : NULL;

                if (image)
                {
                    image->SetReactState(REACT_AGGRESSIVE);
                    image->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                    image->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::EffectDeath, EFFECT_2, SPELL_AURA_FEIGN_DEATH, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::EffectRevive, EFFECT_2, SPELL_AURA_FEIGN_DEATH, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_isiset_veil_of_sky : public SpellScriptLoader
{
    public:
        spell_isiset_veil_of_sky() : SpellScriptLoader("spell_isiset_veil_of_sky") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_SHIELD_REMOVED);
            }

            void ReturnDmgPct(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& /*absorbAmount*/)
            {
                enum
                {
                    SPELL_VEIL_OF_SKY_DAMAGE = 79370,
                };

                if (dmgInfo.GetDamageType() == DIRECT_DAMAGE)
                    return;

                Unit* target = GetTarget();
                Unit* attacker = dmgInfo.GetAttacker();

                if (!(target && attacker))
                    return;

                int damage = int32(CalculatePct(dmgInfo.GetAbsorb(), GetSpellInfo()->Effects[EFFECT_1].BasePoints));
                target->CastCustomSpell(attacker, SPELL_VEIL_OF_SKY_DAMAGE, &damage, NULL, NULL, true);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_MANA_SHIELD, AURA_EFFECT_HANDLE_REAL);
                AfterEffectManaShield += AuraEffectManaShieldFn(aura_script_impl::ReturnDmgPct, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_isiset_supernova_selector : public SpellScriptLoader
{
    struct OrientationCheck : public std::unary_function<WorldObject const *, bool>
    {
        explicit OrientationCheck(WorldObject const *caster)
            : m_caster(caster)
        { }

        bool operator()(WorldObject const *target) const
        {
            return !target->isInFront(m_caster, 2.5f);
        }

        private:
            WorldObject const * m_caster;
    };

    public:
        spell_isiset_supernova_selector(const char* scriptName, SpellEffIndex effectId)
            : SpellScriptLoader(scriptName)
            , m_effectId(effectId)
        { }

        SpellEffIndex m_effectId;

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(SpellEffIndex effectId)
                : m_effectId(effectId)
            { }

        private:
            const SpellEffIndex m_effectId;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(OrientationCheck(caster));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, m_effectId, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl(m_effectId);
        }
};

void AddSC_boss_isiset()
{
    new boss_isiset();
    new npc_isiset_astral_rain();
    new npc_isiset_celestial_call();
    new npc_isiset_veil_of_sky();
    new npc_isiset_celestial_familiar();
    new npc_isiset_spatial_flux();

    new spell_isiset_summon_controller("spell_isiset_summon_starry_sky", SummonStarrySkySpell);
    new spell_isiset_summon_controller("spell_isiset_summon_mirror_images", SummonImageSpell);
    new spell_isiset_image_controller("spell_isiset_astral_rain_controller_spell", AstralRainSpell, DATA_ASTRAL_RAIN_IMAGE);
    new spell_isiset_image_controller("spell_isiset_mana_shield_controller_spell", VeilOfSkySpell, DATA_VEIL_OF_SKY_IMAGE);
    new spell_isiset_image_controller("spell_isiset_astral_familiar_controller_spell", CelestialCallSpell, DATA_CELESTIAL_CALL_IMAGE);
    new spell_isiset_image_explosion();
    new spell_isiset_veil_of_sky();
    new spell_isiset_supernova_selector("spell_isiset_supernova_stun", EFFECT_1);
    new spell_isiset_supernova_selector("spell_isiset_supernova_damage", EFFECT_0);
}

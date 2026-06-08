#include "firelands.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum eEvents
{
    // Baleroc
    EVENT_BALEROC_SHARDS_OF_TORMENT             = 1,
    EVENT_BALEROC_BLAZE_OF_GLORY                = 2,
    EVENT_BALEROC_BLADES_OF_BALOROC             = 3,
    EVENT_BALEROC_BERSERK                       = 4,
    EVENT_BALEROC_INFERNO_BLADE_WEAPON          = 5,
    EVENT_BALEROC_DECIMATION_BLADE_WEAPON       = 6,
    EVENT_BALEROC_DEFAULT_BLADE_WEAPON          = 7,
    EVENT_BALEROC_CHECK_PLAYERS_AREA            = 8,
    EVENT_BALEROC_COUNTDOWN                     = 9,
    // Shard of Torment
    EVENT_SHARD_WAVE_OF_TORMENT                 = 1,
    EVENT_SHARD_TORMENT                         = 2,
};

enum eSpells
{
    // Baleroc
    SPELL_BALEROC_INFERNO_BLADE                 = 99350,
    SPELL_BALEROC_DECIMATION_BLADE              = 99352,
    SPELL_BALEROC_SHARDS_OF_TORMENT             = 99259,
    SPELL_BALEROC_SHARDS_OF_TORMENT_SUMMON      = 99260,
    SPELL_BALEROC_BLADES_OF_BALOROC             = 99342,
    SPELL_BALEROC_INCENDIARY_SOUL               = 99369,
    SPELL_BALEROC_BLAZE_OF_GLORY                = 99252,
    SPELL_BALEROC_BERSERK                       = 64238,
    SPELL_BALEROC_TORMENTED                     = 99257,
    SPELL_BALEROC_CHEATER_BURNING               = 98950,
    SPELL_BALEROC_COUNTDOWN_INITIAL_SELECTOR    = 99515,
    SPELL_BALEROC_TORMENTED_10_H                = 99403,
    SPELL_BALEROC_TORMENTED_25_H                = 99404,
    SPELL_BALEROC_COUNTDOWN_VISUAL              = 99519,
    SPELL_BALEROC_COUNTDOWN_PERIODIC            = 99516,
    SPELL_BALEROC_COUNTDOWN_DAMAGE              = 99518,
    // Shard of Torment
    SPELL_SHARD_TORMENT_VISUAL                  = 99258,
    SPELL_SHARD_TORMENT_MAIN_AURA               = 99254,
    SPELL_SHARD_WAVE_OF_TORMENT                 = 99261,
    SPELL_SHARD_VITAL_SPARK                     = 99262,
    SPELL_SHARD_VITAL_FLAME                     = 99263,
    SPELL_SHARD_TORMENT_CHANNEL                 = 99255,
};

enum eTexts
{
    BALEROC_YELL_AGGRO                          = 1,
    BALEROC_YELL_SHARDS                         = 2,
    BALEROC_YELL_INFERNO                        = 3,
    BALEROC_EMOTE_INFERNO                       = 4,
    BALEROC_YELL_DECIMATION                     = 5,
    BALEROC_EMOTE_DECIMATION                    = 6,
    BALEROC_YELL_KILL_PLAYER                    = 7,
    BALEROC_YELL_DIED                           = 8,
    BALEROC_YELL_BERSERK                        = 9,
    BALEROC_EMOTE_KILL_CHEATER                  = 10,
};

enum eMisc
{
    ACTION_BALEROC_INFERNO_BLADE                = 1,
    ACTION_BALEROC_DECIMATION_BLADE             = 2,

    ACTION_SHARD_TORMENT_CHANNEL_APPLY          = 3,
    ACTION_SHARD_TORMENT_CHANNEL_FADE           = 4,

    TYPE_TORMENTED_PLAYER_GUID                  = 1,
    TYPE_SHARE_THE_PAIN                         = 2,
};

#define GROUND_Z    70.f

class boss_baleroc : public CreatureScript
{
    public:
        boss_baleroc() : CreatureScript("boss_baleroc") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_balerocAI (creature);
        }

        struct boss_balerocAI : public BossAI
        {
            boss_balerocAI(Creature* creature) : BossAI(creature, DATA_BALEROC) { }

            std::map<ObjectGuid, uint8> exploiters;
            std::map<ObjectGuid, uint8> tormentedPlayers;
            bool shareThePain;

            void Reset()
            {
                _Reset();
                exploiters.clear();
                tormentedPlayers.clear();
                shareThePain = true;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BALEROC_BLAZE_OF_GLORY);
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 71055);
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 71055);
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (shareThePain && type == TYPE_TORMENTED_PLAYER_GUID)
                {
                    typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                    ExploitersContainer::iterator itr = tormentedPlayers.find(guid);

                    if (itr == tormentedPlayers.end())
                        tormentedPlayers.insert(std::make_pair(guid, 1));
                    else
                    {
                        ++itr->second;

                        if (itr->second > 3)
                        {
                            shareThePain = false;
                            tormentedPlayers.clear();
                        }
                    }
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_SHARE_THE_PAIN)
                    return uint8(shareThePain);

                return 0;
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_BALEROC_INFERNO_BLADE:
                        Talk(BALEROC_YELL_INFERNO);
                        Talk(BALEROC_EMOTE_INFERNO);
                        me->CastSpell(me, SPELL_BALEROC_INFERNO_BLADE, false);
                        events.ScheduleEvent(EVENT_BALEROC_INFERNO_BLADE_WEAPON, 1500);
                        break;
                    case ACTION_BALEROC_DECIMATION_BLADE:
                        Talk(BALEROC_YELL_DECIMATION);
                        Talk(BALEROC_EMOTE_DECIMATION);
                        me->CastSpell(me, SPELL_BALEROC_DECIMATION_BLADE, false);
                        events.ScheduleEvent(EVENT_BALEROC_DECIMATION_BLADE_WEAPON, 1500);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(BALEROC_YELL_AGGRO);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_BALEROC_CHECK_PLAYERS_AREA, 1000);
                events.ScheduleEvent(EVENT_BALEROC_SHARDS_OF_TORMENT, urand(3000, 7000));
                events.ScheduleEvent(EVENT_BALEROC_BLAZE_OF_GLORY, urand(7000, 14000));
                events.ScheduleEvent(EVENT_BALEROC_BLADES_OF_BALOROC, urand(20000, 40000));
                events.ScheduleEvent(EVENT_BALEROC_BERSERK, 360000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_BALEROC_COUNTDOWN, urand(7000, 14000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(BALEROC_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                exploiters.clear();
                tormentedPlayers.clear();
                Talk(BALEROC_YELL_DIED);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BALEROC_BLAZE_OF_GLORY);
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
                        case EVENT_BALEROC_SHARDS_OF_TORMENT:
                            Talk(BALEROC_YELL_SHARDS);
                            me->CastSpell((Unit*)NULL, SPELL_BALEROC_SHARDS_OF_TORMENT, false);
                            events.ScheduleEvent(EVENT_BALEROC_SHARDS_OF_TORMENT, 34000);
                            break;
                        case EVENT_BALEROC_BLADES_OF_BALOROC:
                            me->CastSpell(me, SPELL_BALEROC_BLADES_OF_BALOROC, false);
                            events.ScheduleEvent(EVENT_BALEROC_BLADES_OF_BALOROC, urand(30000, 60000));
                            break;
                        case EVENT_BALEROC_BLAZE_OF_GLORY:
                            me->CastSpell(me, SPELL_BALEROC_INCENDIARY_SOUL, false);
                            me->CastSpell(me->GetVictim(), SPELL_BALEROC_BLAZE_OF_GLORY, false);
                            events.ScheduleEvent(EVENT_BALEROC_BLAZE_OF_GLORY, urand(7500, 15000));
                            break;
                        case EVENT_BALEROC_BERSERK:
                            Talk(BALEROC_YELL_BERSERK);
                            me->CastSpell(me, SPELL_BALEROC_BERSERK, false);
                            break;
                        case EVENT_BALEROC_INFERNO_BLADE_WEAPON:
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 71138);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
                            events.ScheduleEvent(EVENT_BALEROC_DEFAULT_BLADE_WEAPON, 15000);
                            break;
                        case EVENT_BALEROC_DECIMATION_BLADE_WEAPON:
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 71139);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
                            events.ScheduleEvent(EVENT_BALEROC_DEFAULT_BLADE_WEAPON, 15000);
                            break;
                        case EVENT_BALEROC_DEFAULT_BLADE_WEAPON:
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 71055);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 71055);
                            break;
                        case EVENT_BALEROC_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer(*me, itr->first))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), GROUND_Z);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || target->GetAreaId() != 5767) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(BALEROC_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_BALEROC_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_BALEROC_CHEATER_BURNING))
                                                aura->SetDuration(5000);
                                        }
                                    }

                                    itr = exploiters.erase(itr);
                                }

                                ThreatContainer::StorageType const & threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), GROUND_Z);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || target->GetAreaId() != 5767) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                exploiters.insert(std::make_pair(target->GetGUID(), 1));
                                    }
                                }

                                events.ScheduleEvent(EVENT_BALEROC_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                        case EVENT_BALEROC_COUNTDOWN:
                            me->CastSpell((Unit*)NULL, SPELL_BALEROC_COUNTDOWN_INITIAL_SELECTOR, false);
                            events.ScheduleEvent(EVENT_BALEROC_COUNTDOWN, urand(8500, 17000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_baleroc_shard_of_torment : public CreatureScript
{
    public:
        npc_baleroc_shard_of_torment() : CreatureScript("npc_baleroc_shard_of_torment") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_baleroc_shard_of_tormentAI (creature);
        }

        struct npc_baleroc_shard_of_tormentAI : public ScriptedAI
        {
            npc_baleroc_shard_of_tormentAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SHARD_TORMENT_CHANNEL_APPLY:
                        events.CancelEvent(EVENT_SHARD_WAVE_OF_TORMENT);
                        break;
                    case ACTION_SHARD_TORMENT_CHANNEL_FADE:
                        events.ScheduleEvent(EVENT_SHARD_WAVE_OF_TORMENT, 1000);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_SHARD_TORMENT_VISUAL, false);
                events.ScheduleEvent(EVENT_SHARD_TORMENT, 4000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->GetUInt32Value(UNIT_CHANNEL_SPELL) == SPELL_SHARD_TORMENT_CHANNEL)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHARD_TORMENT:
                            events.ScheduleEvent(EVENT_SHARD_WAVE_OF_TORMENT, 1000);
                            me->CastSpell(me, SPELL_SHARD_TORMENT_MAIN_AURA, false);
                            me->RemoveAura(SPELL_SHARD_TORMENT_VISUAL);
                            break;
                        case EVENT_SHARD_WAVE_OF_TORMENT:
                            me->CastSpell((Unit*)NULL, SPELL_SHARD_WAVE_OF_TORMENT, false);
                            events.ScheduleEvent(EVENT_SHARD_WAVE_OF_TORMENT, 1000);
                            break;
                    }
                }
            }
        };
};

class spell_baleroc_torment_proc : public SpellScriptLoader
{
    public:
        spell_baleroc_torment_proc() : SpellScriptLoader("spell_baleroc_torment_proc") { }

    private:
        class spell_baleroc_torment_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_baleroc_torment_proc_AuraScript);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                Unit* target = eventInfo.GetActionTarget();
                return target && target->GetHealth() != target->GetMaxHealth();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                if (Unit* caster = eventInfo.GetActor())
                {
                    if (Aura* aura = aurEff->GetBase())
                    {
                        int32 diff = 3;

                        if (caster->GetMap()->Is25ManRaid())
                            diff = 5;

                        int32 sparkCount = aura->GetStackAmount() / diff;

                        if (sparkCount)
                            caster->CastCustomSpell(SPELL_SHARD_VITAL_SPARK, SPELLVALUE_AURA_STACK, sparkCount);
                    }
                }
            }

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, SPELL_BALEROC_TORMENTED, true);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_baleroc_torment_proc_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_baleroc_torment_proc_AuraScript::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
                OnEffectRemove += AuraEffectRemoveFn(spell_baleroc_torment_proc_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_baleroc_torment_proc_AuraScript();
        }

        class spell_baleroc_torment_proc_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_baleroc_torment_proc_SpellScript)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    if (Aura* aura = target->GetAura(GetSpellInfo()->Id))
                        SetHitDamage(aura->GetStackAmount() * GetHitDamage());
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_torment_proc_SpellScript::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_baleroc_torment_proc_SpellScript();
        }
};

class spell_baleroc_vital_spark_proc : public SpellScriptLoader
{
    public:
        spell_baleroc_vital_spark_proc() : SpellScriptLoader("spell_baleroc_vital_spark_proc") { }

    private:
        class spell_baleroc_vital_spark_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_baleroc_vital_spark_proc_AuraScript);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                return true;
                Unit* target = eventInfo.GetActionTarget();
                return target && target->HasAura(SPELL_BALEROC_BLAZE_OF_GLORY);
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                if (Unit* caster = eventInfo.GetActor())
                {
                    int32 amount = aurEff->GetAmount();
                    caster->CastCustomSpell(caster, SPELL_SHARD_VITAL_FLAME, &amount, NULL, NULL, true);
                }
            }

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* target = GetTarget())
                    if (AuraEffect* effect = target->GetAuraEffect(SPELL_SHARD_VITAL_FLAME, EFFECT_0))
                        if (effect->GetAmount() != aurEff->GetAmount())
                            effect->ChangeAmount(aurEff->GetAmount());
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_baleroc_vital_spark_proc_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_baleroc_vital_spark_proc_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_baleroc_vital_spark_proc_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_baleroc_vital_spark_proc_AuraScript();
        }
};

class spell_baleroc_torment_selector : public SpellScriptLoader
{
    public:
        spell_baleroc_torment_selector() : SpellScriptLoader("spell_baleroc_torment_selector") { }

    private:
        class spell_baleroc_torment_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_baleroc_torment_selector_SpellScript)

            void FilterTargets(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    unitList.sort(Trinity::ObjectDistanceOrderPred(caster));
                    unitList.resize(1);
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (caster->GetUInt32Value(UNIT_CHANNEL_SPELL) == SPELL_SHARD_TORMENT_CHANNEL &&
                    caster->GetChannelObjectGuid() == target->GetGUID())
                    return;

                caster->CastSpell(target, SPELL_SHARD_TORMENT_CHANNEL, TRIGGERED_IGNORE_SET_FACING);

                if (InstanceScript* instance = caster->GetInstanceScript())
                    if (Creature* baleroc = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(DATA_BALEROC)))
                        if (baleroc->IsAIEnabled())
                            baleroc->GetAI()->SetGUID(target->GetGUID(), TYPE_TORMENTED_PLAYER_GUID);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_torment_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_torment_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_baleroc_torment_selector_SpellScript();
        }
};

class spell_baleroc_shards_of_torment_selector : public SpellScriptLoader
{
    struct ShardsOfTormentCheck
    {
        explicit ShardsOfTormentCheck(Unit const *caster)
            : caster_(caster)
        { }

        bool operator()(WorldObject const *object) const
        {
            return caster_->GetVictim() == object;
        }

    private:
        Unit const *caster_;
    };

    public:
        spell_baleroc_shards_of_torment_selector() : SpellScriptLoader("spell_baleroc_shards_of_torment_selector") { }

    private:
        class spell_baleroc_shards_of_torment_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_baleroc_shards_of_torment_selector_SpellScript)

            void FilterTargets(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    bool is25Man = false;
                    uint8 minTargetsCount = 1;

                    if (caster->GetMap()->Is25ManRaid())
                    {
                        is25Man = true;
                        minTargetsCount = 2;
                    }

                    if (unitList.size() > minTargetsCount)
                        unitList.remove_if(ShardsOfTormentCheck(caster));

                    WorldObjectList unitInRange;
                    WorldObjectList tempList;

                    for (WorldObjectList::iterator itr = unitList.begin(); itr != unitList.end(); )
                    {
                        if (caster->GetExactDist2dSq(*itr) > 500)
                        {
                            unitInRange.push_back(*itr);
                            itr = unitList.erase(itr);
                        }
                        else
                            ++itr;
                    }

                    if (!unitInRange.empty() && !unitList.empty())
                    {
                        tempList.push_back(unitList.front());

                        if (is25Man)
                            tempList.push_back(unitInRange.front());

                        unitList.swap(tempList);
                    }
                    else if (!unitList.empty())
                        Trinity::Containers::RandomResizeList(unitList, minTargetsCount);
                    else if (!unitInRange.empty())
                    {
                        Trinity::Containers::RandomResizeList(unitInRange, minTargetsCount);
                        unitList.swap(unitInRange);
                    }
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, SPELL_BALEROC_SHARDS_OF_TORMENT_SUMMON, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_shards_of_torment_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_shards_of_torment_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_baleroc_shards_of_torment_selector_SpellScript();
        }
};

class spell_baleroc_blades_of_baloroc : public SpellScriptLoader
{
    public:
        spell_baleroc_blades_of_baloroc() : SpellScriptLoader("spell_baleroc_blades_of_baloroc") { }

    private:
        class spell_baleroc_blades_of_baloroc_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_baleroc_blades_of_baloroc_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(urand(ACTION_BALEROC_INFERNO_BLADE, ACTION_BALEROC_DECIMATION_BLADE));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_blades_of_baloroc_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_baleroc_blades_of_baloroc_SpellScript();
        }
};

class spell_baleroc_decimating_strike_damage : public SpellScriptLoader
{
    public:
        spell_baleroc_decimating_strike_damage() : SpellScriptLoader("spell_baleroc_decimating_strike_damage") { }

    private:
        class spell_baleroc_decimating_strike_damage_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_baleroc_decimating_strike_damage_SpellScript)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                int32 damage = 0;

                if (Unit* target = GetHitUnit())
                    damage = target->GetMaxHealth() * 0.9;

                if (damage < GetSpellInfo()->Effects[EFFECT_2].BasePoints)
                    damage = GetSpellInfo()->Effects[EFFECT_2].BasePoints;

                SetHitDamage(damage);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_decimating_strike_damage_SpellScript::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_baleroc_decimating_strike_damage_SpellScript();
        }
};

class spell_baleroc_shard_torment_channel : public SpellScriptLoader
{
    public:
        spell_baleroc_shard_torment_channel() : SpellScriptLoader("spell_baleroc_shard_torment_channel") { }

    private:
        class spell_baleroc_shard_torment_channel_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_baleroc_shard_torment_channel_AuraScript)

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_SHARD_TORMENT_CHANNEL_APPLY);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_SHARD_TORMENT_CHANNEL_FADE);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_baleroc_shard_torment_channel_AuraScript::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(spell_baleroc_shard_torment_channel_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_baleroc_shard_torment_channel_AuraScript();
        }
};

class spell_baleroc_tormented_selector : public SpellScriptLoader
{
    class TormentedFilter
    {
        public:
            TormentedFilter() { }

            bool operator()(WorldObject* target)
            {
                if (Unit* unit = target->ToUnit())
                    return unit->HasAura(SPELL_BALEROC_TORMENTED_10_H) || unit->HasAura(SPELL_BALEROC_TORMENTED_25_H);

                return true;
            }
    };

    public:
        spell_baleroc_tormented_selector() : SpellScriptLoader("spell_baleroc_tormented_selector") { }

    private:
        class spell_baleroc_tormented_selector_SpellScript: public SpellScript
        {
            PrepareSpellScript(spell_baleroc_tormented_selector_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(TormentedFilter());
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->AddAura(SPELL_BALEROC_TORMENTED, target);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_tormented_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_tormented_selector_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_baleroc_tormented_selector_SpellScript();
        }
};

class spell_baleroc_countdown_initial_selector : public SpellScriptLoader
{
    struct TargetCheck
    {
        explicit TargetCheck(Unit const *caster)
            : caster_(caster)
        { }

        bool operator()(WorldObject const *object) const
        {
            return caster_->GetVictim() == object;
        }

    private:
        Unit const *caster_;
    };

    public:
        spell_baleroc_countdown_initial_selector() : SpellScriptLoader("spell_baleroc_countdown_initial_selector") { }

    private:
        class spell_baleroc_countdown_initial_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_baleroc_countdown_initial_selector_SpellScript)

            void FilterTargets(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    if (unitList.size() > 2)
                        unitList.remove_if(TargetCheck(caster));

                    unitList.sort(Trinity::ObjectDistanceOrderPred(caster, false));

                    if (unitList.size() > 2)
                    {
                        WorldObjectList tempList;
                        tempList.push_back(unitList.front());
                        tempList.push_back(unitList.back());
                        unitList = tempList;
                    }

                    Unit* caster_ = unitList.front()->ToUnit();
                    Unit* target_ = unitList.back()->ToUnit();

                    if (!(caster_ && target_))
                        return;

                    caster_->CastSpell(target_, SPELL_BALEROC_COUNTDOWN_VISUAL, true);
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, SPELL_BALEROC_COUNTDOWN_PERIODIC, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_countdown_initial_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_countdown_initial_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_baleroc_countdown_initial_selector_SpellScript();
        }
};

class spell_baleroc_countdown_selector : public SpellScriptLoader
{
    public:
        spell_baleroc_countdown_selector() : SpellScriptLoader("spell_baleroc_countdown_selector") { }

    private:
        class spell_baleroc_countdown_selector_SpellScript: public SpellScript
        {
            PrepareSpellScript(spell_baleroc_countdown_selector_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                if (unitList.size() < 2)
                    unitList.clear();
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAura(SPELL_BALEROC_COUNTDOWN_VISUAL);
                    target->RemoveAura(SPELL_BALEROC_COUNTDOWN_PERIODIC);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_countdown_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnEffectHitTarget += SpellEffectFn(spell_baleroc_countdown_selector_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_baleroc_countdown_selector_SpellScript();
        }
};

class spell_baleroc_countdown_periodic : public SpellScriptLoader
{
    public:
        spell_baleroc_countdown_periodic() : SpellScriptLoader("spell_baleroc_countdown_periodic") { }

    private:
        class spell_baleroc_countdown_periodic_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_baleroc_countdown_periodic_AuraScript)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
                    return;

                if (Unit* caster = GetTarget())
                    caster->CastSpell((Unit*)NULL, SPELL_BALEROC_COUNTDOWN_DAMAGE, true);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_baleroc_countdown_periodic_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_baleroc_countdown_periodic_AuraScript();
        }
};

class achievement_baleroc_share_the_pain : public AchievementCriteriaScript
{
    public:
        achievement_baleroc_share_the_pain() : AchievementCriteriaScript("achievement_baleroc_share_the_pain") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_SHARE_THE_PAIN));

            return false;
        }
};

void AddSC_boss_baleroc()
{
    new boss_baleroc();
    new npc_baleroc_shard_of_torment();

    new spell_baleroc_torment_proc();
    new spell_baleroc_vital_spark_proc();
    new spell_baleroc_torment_selector();
    new spell_baleroc_shards_of_torment_selector();
    new spell_baleroc_blades_of_baloroc();
    new spell_baleroc_decimating_strike_damage();
    new spell_baleroc_shard_torment_channel();
    new spell_baleroc_tormented_selector();
    new spell_baleroc_countdown_initial_selector();
    new spell_baleroc_countdown_selector();
    new spell_baleroc_countdown_periodic();

    new achievement_baleroc_share_the_pain();
}

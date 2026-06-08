#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CreatureTextMgr.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "SpellScript.h"
#include "Util.h"
#include "end_time.h"

enum
{
    ACTION_MINION_DIED  = -1,
};

const Position MoonlightSP[5]=
{
    {2903.26f, 63.1788f, 3.2449f, 0.0f},
    {2862.83f, 131.462f, 3.1843f, 0.0f},
    {2756.57f, 129.971f, 5.5821f, 0.0f},
    {2695.44f, 28.7969f, 1.2324f, 0.0f},
    {2792.82f, 1.93924f, 2.4632f, 0.0f},
};

const Position BunnySP = {2829.17f, 53.0764f, 1.42111f, 0.0f};

class boss_echo_of_tyrande : public CreatureScript
{
    public:
        boss_echo_of_tyrande() : CreatureScript("boss_echo_of_tyrande") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_ECHO_OF_TYRANDE)
                , currentMoonlightId(0)
                , isMoonlight(false)
                , achievement(true)
            { }

            enum
            {
                // Intro event
                EVENT_SPAWN_MOONLIGHT           = 1,
                EVENT_DISABLE_MOONLIGHT         = 2,
                EVENT_FINISH_INTRO              = 3,
                // Fight
                EVENT_MOONBOLT                  = 4,
                EVENT_MOONLANCE                 = 5,
                EVENT_EYES_OF_THE_GODDESS       = 6,
                EVENT_STARDUST                  = 7,
                EVENT_LUNAR_GUIDANCE_1          = 8,
                EVENT_LUNAR_GUIDANCE_2          = 9,
                EVENT_EMOTE_LUNAR_GUIDANCE      = 10,
                EVENT_TEARS_OF_ELUNE            = 11,
                EVENT_EMOTE_TEARS_OF_ELUNE      = 12,

                SAY_MOONLIGHT_0                 = 0,
                SAY_MOONLIGHT_1                 = 1,
                SAY_MOONLIGHT_2                 = 2,
                SAY_MOONLIGHT_3                 = 3,
                SAY_MOONLIGHT_4                 = 4,
                EMOTE_MOONLIGHT_FADES           = 5,
                EMOTE_MOONLIGHT_APPEARS_0       = 6,
                EMOTE_MOONLIGHT_APPEARS_1       = 7,
                EMOTE_MOONLIGHT_APPEARS_2       = 8,
                EMOTE_MOONLIGHT_APPEARS_3       = 9,
                EMOTE_MOONLIGHT_APPEARS_4       = 10,
                EMOTE_DARK_MOONLIGHT_APPEARS    = 11,
                TYRANDE_SAY_MOONLANCE           = 12,
                TYRANDE_SAY_EYES_OF_THE_GODDESS = 13,
                TYRANDE_SAY_LUNAR_GUIDANCE_1    = 14,
                TYRANDE_SAY_LUNAR_GUIDANCE_2    = 15,
                TYRANDE_SAY_TEARS_OF_ELUNE      = 16,
                TYRANDE_SAY_AGGRO               = 17,
                TYRANDE_SAY_DIED                = 18,
                TYRANDE_SAY_KILL_PLAYER         = 19,
                EMOTE_LUNAR_GUIDANCE            = 20,
                EMOTE_TEARS_OF_ELUNE            = 21,
            };

            ObjectGuid bunnyGUID;
            ObjectGuid moonlightGUID[5];
            uint8 currentMoonlightId;
            uint8 moonlightShrink;
            uint8 eventHpPct;
            bool isMoonlight;
            bool achievement;

            void InitializeAI()
            {
                if (Creature* bunny = me->SummonCreature(45979, BunnySP))
                    bunnyGUID = bunny->GetGUID();

                for (int i = 0; i < 5; ++i)
                    if (Creature* moonlight = me->SummonCreature(54508, MoonlightSP[i]))
                        moonlightGUID[i] = moonlight->GetGUID();

                if (instance->GetData(TYPE_ECHO_OF_TYRANDE_INTRO) == DONE)
                {
                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                        bunny->CastSpell(bunny, 102414, false);

                    if (Creature* moonlight = ObjectAccessor::GetCreature(*me, moonlightGUID[0]))
                        moonlight->CastSpell(moonlight, 101946, false);

                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                }
                else
                {
                    me->CastSpell(me, 101841, false);
                    me->SetStandState(UNIT_STAND_STATE_KNEEL);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                }

                currentMoonlightId = instance->GetData(TYPE_ECHO_OF_TYRANDE_INTRO_PROGRESS);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                eventHpPct = 80;
                moonlightShrink = 0;
                instance->DoRemoveAurasDueToSpellOnPlayers(102491);
            }

            void EnterEvadeMode()
            {
                if (instance->GetData(TYPE_ECHO_OF_TYRANDE_INTRO) == IN_PROGRESS)
                {
                    instance->SetData(TYPE_ECHO_OF_TYRANDE_INTRO, NOT_STARTED);

                    if (Creature* moonlight = ObjectAccessor::GetCreature(*me, moonlightGUID[currentMoonlightId]))
                        moonlight->RemoveAllAuras();
                }

                BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TYRANDE_START_INTRO_EVENT:
                        {
                            if (!me->IsInEvadeMode())
                            {
                                me->SetInCombatWithZone();
                                events.ScheduleEvent(EVENT_SPAWN_MOONLIGHT, 5000);

                                switch (currentMoonlightId)
                                {
                                    case 0:
                                        sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_0, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                        break;
                                    case 1:
                                        sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                        break;
                                    case 2:
                                        sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                        break;
                                    case 3:
                                        sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                        break;
                                    case 4:
                                        sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_4, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                        break;
                                }

                                if (achievement)
                                    me->CastSpell((Unit*)NULL, 102491, false);
                            }
                        }
                        break;
                    case ACTION_MINION_DIED:
                        {
                            if (isMoonlight)
                            {
                                ++moonlightShrink;

                                if (moonlightShrink == 10)
                                {
                                    isMoonlight = false;

                                    switch (currentMoonlightId)
                                    {
                                        case 0:
                                            sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                            break;
                                        case 1:
                                            sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                            break;
                                        case 2:
                                            sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                            break;
                                        case 3:
                                            sCreatureTextMgr->SendChat(me, SAY_MOONLIGHT_4, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                            break;
                                        case 4:
                                            {
                                                if (achievement)
                                                    me->CastSpell((Unit*)NULL, 102542, false);

                                                instance->SetData(TYPE_ECHO_OF_TYRANDE_INTRO, DONE);
                                                events.ScheduleEvent(EVENT_DISABLE_MOONLIGHT, 2000);
                                                events.ScheduleEvent(EVENT_FINISH_INTRO, 7000);
                                            }
                                            return;
                                    }

                                    events.ScheduleEvent(EVENT_DISABLE_MOONLIGHT, 2000);
                                    events.ScheduleEvent(EVENT_SPAWN_MOONLIGHT, 7000);
                                }
                            }
                        }
                        break;
                    case ACTION_TYRANDE_ACHIEVEMENT_FAIL:
                        achievement = false;
                        break;
                }
            }

            void DisableCurrentMoonlight()
            {
                if (Creature* moonlight = ObjectAccessor::GetCreature(*me, moonlightGUID[currentMoonlightId]))
                {
                    moonlight->RemoveAllAuras();
                    sCreatureTextMgr->SendChat(moonlight, EMOTE_MOONLIGHT_FADES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                }
            }

            void SpawnMoonlight()
            {
                isMoonlight = true;
                moonlightShrink = 0;

                static const uint8 emoteId[5]=
                {
                    EMOTE_MOONLIGHT_APPEARS_0,
                    EMOTE_MOONLIGHT_APPEARS_1,
                    EMOTE_MOONLIGHT_APPEARS_2,
                    EMOTE_MOONLIGHT_APPEARS_3,
                    EMOTE_MOONLIGHT_APPEARS_4,
                };

                if (Creature* moonlight = ObjectAccessor::GetCreature(*me, moonlightGUID[currentMoonlightId]))
                {
                    moonlight->CastSpell(moonlight, 101946, false);
                    sCreatureTextMgr->SendChat(moonlight, emoteId[currentMoonlightId], ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54508:
                    case 45979:
                        return;
                    case 54594:
                    case 54597:
                        summoned->CastSpell(summoned, 102182, false);
                        summoned->GetMotionMaster()->MoveSplinePath(1, false, false, 5.f, true, true, true, true);
                        break;
                    case 54939:
                    case 54940:
                        summoned->CastSpell(summoned, 102182, false);
                        summoned->GetMotionMaster()->MoveSplinePath(1, false, false, 10.f, true, true, true, true);
                        break;
                    case 54941:
                    case 54942:
                        summoned->CastSpell(summoned, 102182, false);
                        summoned->GetMotionMaster()->MoveSplinePath(1, false, false, 15.f, true, true, true, true);
                        break;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54508:
                    case 45979:
                        return;
                }

                summons.Despawn(summoned);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= eventHpPct && !me->IsInEvadeMode())
                {
                    switch (eventHpPct)
                    {
                        case 80:
                            eventHpPct = 55;
                            events.ScheduleEvent(EVENT_LUNAR_GUIDANCE_1, 250);
                            break;
                        case 55:
                            eventHpPct = 30;
                            events.ScheduleEvent(EVENT_LUNAR_GUIDANCE_2, 250);
                            break;
                        case 30:
                            eventHpPct = 0;
                            events.ScheduleEvent(EVENT_TEARS_OF_ELUNE, 250);
                            break;
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (instance->GetData(TYPE_ECHO_OF_TYRANDE_INTRO) == DONE)
                {
                    _EnterCombat();
                    Talk(TYRANDE_SAY_AGGRO);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                    events.ScheduleEvent(EVENT_MOONBOLT, 500);
                    events.ScheduleEvent(EVENT_STARDUST, urand(7500, 15000));
                    events.ScheduleEvent(EVENT_MOONLANCE, urand(10000, 20000));
                    events.ScheduleEvent(EVENT_EYES_OF_THE_GODDESS, urand(20000, 30000));
                }
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(TYRANDE_SAY_KILL_PLAYER);
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_ARCHIVAL_PURPOSES) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109291, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(TYRANDE_SAY_DIED);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                {
                    bunny->RemoveAura(108642);
                    bunny->CastSpell(bunny, 102479, false);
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
                        case EVENT_SPAWN_MOONLIGHT:
                            SpawnMoonlight();
                            break;
                        case EVENT_DISABLE_MOONLIGHT:
                            DisableCurrentMoonlight();
                            ++currentMoonlightId;
                            instance->SetData(TYPE_ECHO_OF_TYRANDE_INTRO_PROGRESS, currentMoonlightId + 1);
                            break;
                        case EVENT_FINISH_INTRO:
                            {
                                me->DeleteThreatList();
                                me->CombatStop();
                                me->RemoveAura(101841);
                                me->SetStandState(UNIT_STAND_STATE_STAND);
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                sCreatureTextMgr->SendChat(me, EMOTE_DARK_MOONLIGHT_APPEARS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                                    bunny->CastSpell(bunny, 102414, false);

                                if (Creature* moonlight = ObjectAccessor::GetCreature(*me, moonlightGUID[0]))
                                    moonlight->CastSpell(moonlight, 101946, false);
                            }
                            break;
                        case EVENT_MOONBOLT:
                            {
                                me->CastSpell(me->GetVictim(), 102193, false);
                                events.ScheduleEvent(EVENT_MOONBOLT, 2000);
                            }
                            break;
                        case EVENT_STARDUST:
                            me->CastSpell((Unit*)NULL, 102173, false);
                            events.ScheduleEvent(EVENT_STARDUST, urand(7500, 15000));
                            break;
                        case EVENT_MOONLANCE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                    me->CastSpell(target, 102151, false);

                                Talk(TYRANDE_SAY_MOONLANCE);
                                events.ScheduleEvent(EVENT_MOONLANCE, urand(10000, 20000));
                            }
                            break;
                        case EVENT_EYES_OF_THE_GODDESS:
                            Talk(TYRANDE_SAY_EYES_OF_THE_GODDESS);
                            me->CastSpell(me, 102608, false);
                            events.ScheduleEvent(EVENT_EYES_OF_THE_GODDESS, 20000);
                            break;
                        case EVENT_LUNAR_GUIDANCE_1:
                            Talk(TYRANDE_SAY_LUNAR_GUIDANCE_1);
                            me->CastSpell(me, 102472, false);
                            events.ScheduleEvent(EVENT_EMOTE_LUNAR_GUIDANCE, 5000);
                            break;
                        case EVENT_LUNAR_GUIDANCE_2:
                            Talk(TYRANDE_SAY_LUNAR_GUIDANCE_2);
                            me->CastSpell(me, 102472, false);
                            events.ScheduleEvent(EVENT_EMOTE_LUNAR_GUIDANCE, 5000);
                            break;
                        case EVENT_EMOTE_LUNAR_GUIDANCE:
                            sCreatureTextMgr->SendChat(me, EMOTE_LUNAR_GUIDANCE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_TEARS_OF_ELUNE:
                            Talk(TYRANDE_SAY_TEARS_OF_ELUNE);
                            me->CastSpell(me, 102241, false);
                            events.ScheduleEvent(EVENT_EMOTE_TEARS_OF_ELUNE, 6000);
                            break;
                        case EVENT_EMOTE_TEARS_OF_ELUNE:
                            sCreatureTextMgr->SendChat(me, EMOTE_TEARS_OF_ELUNE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                    }
                }
            }
        };
};

class npc_tyrande_moonlance : public CreatureScript
{
    public:
        npc_tyrande_moonlance() : CreatureScript("npc_tyrande_moonlance") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_SPAWN_MOONLANCE_LIMB = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                float x, y, z;
                me->GetNearPoint(me, x, y, z, 0.f, 20.0f, me->GetOrientation());
                me->GetMotionMaster()->MovePointSmooth(x, y, z);
                me->CastSpell(me, 102150, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPAWN_MOONLANCE_LIMB), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SPAWN_MOONLANCE_LIMB)
                {
                    me->RemoveAllAuras();
                    me->CastSpell((Unit*)NULL, 102152, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                }
            }
        };
};

class npc_tyrande_moonlance_limb : public CreatureScript
{
    public:
        npc_tyrande_moonlance_limb(const char* scriptName, uint8 limbId)
            : CreatureScript(scriptName)
            , m_limbId(limbId)
        { }

    private:
        uint8 m_limbId;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature, m_limbId);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint8 limbId)
                : ScriptedAI(creature)
                , m_limbId(limbId)
            { }

            enum
            {
                ACTION_REMOVE_AURAS = 1,
            };

            uint8 m_limbId;

            void IsSummonedBy(Unit* summoner)
            {
                static const float angleId[3]=
                {
                    M_PI / 4,
                    0.f,
                    -M_PI / 4,
                };

                float x, y, z;
                me->GetNearPoint(me, x, y, z, 0.f, 20.0f, me->GetOrientation() + angleId[m_limbId]);
                me->GetMotionMaster()->MovePointSmooth(x, y, z);
                me->CastSpell(me, 102150, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_AURAS), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_REMOVE_AURAS)
                    me->RemoveAllAuras();
            }
        };
};

class npc_tyrande_time_twisted_minion : public CreatureScript
{
    public:
        npc_tyrande_time_twisted_minion() : CreatureScript("npc_tyrande_time_twisted_minion") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 101841, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (instance->GetData(TYPE_ECHO_OF_TYRANDE_LOCK) == DATA_UNLOCKED && instance->GetData(TYPE_ECHO_OF_TYRANDE_INTRO) == NOT_STARTED)
                    instance->SetData(TYPE_ECHO_OF_TYRANDE_INTRO, IN_PROGRESS);
            }

            void BeforeDied(Unit* /*killer*/)
            {
                if (instance->GetData(TYPE_ECHO_OF_TYRANDE_INTRO) == IN_PROGRESS)
                    me->CastSpell((Unit*)NULL, 102002, true);
            }

            void UpdateAI(uint32 /*diff*/)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class spell_tyrande_tears_of_elune : public SpellScriptLoader
{
    public:
        spell_tyrande_tears_of_elune() : SpellScriptLoader("spell_tyrande_tears_of_elune") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(GetHitUnit(), GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_tyrande_eyes_of_the_goddess : public SpellScriptLoader
{
    public:
        spell_tyrande_eyes_of_the_goddess() : SpellScriptLoader("spell_tyrande_eyes_of_the_goddess") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(GetCaster(), RAND(102181, 102606, 102605), false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_tyrande_achievement_tracker : public SpellScriptLoader
{
    public:
        spell_tyrande_achievement_tracker() : SpellScriptLoader("spell_tyrande_achievement_tracker") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class HealersFilter
            {
                public:
                    HealersFilter() { }

                    bool operator()(WorldObject* target)
                    {
                        if (Player* player = target->ToPlayer())
                            return !player->IsHealSpec();

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(HealersFilter());

                if (targets.empty())
                {
                    if (Unit* caster = GetCaster())
                        if (caster->IsAIEnabled())
                            caster->GetAI()->DoAction(ACTION_TYRANDE_ACHIEVEMENT_FAIL);

                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_tyrande_shrink : public SpellScriptLoader
{
    public:
        spell_tyrande_shrink() : SpellScriptLoader("spell_tyrande_shrink") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObject* mainTarget;

            void CheckTarget(WorldObject*& target)
            {
                if (Unit* unit = target->ToUnit())
                    if (unit->HasAura(101946))
                        return;

                FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void HandleAfterHit()
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (Creature* tyrande = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(TYPE_ECHO_OF_TYRANDE)))
                            if (tyrande->IsAIEnabled())
                                tyrande->GetAI()->DoAction(ACTION_MINION_DIED);
            }

            void Register()
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::CheckTarget, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
                AfterHit += SpellHitFn(spell_script_impl::HandleAfterHit);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_tyrande_moonlit_dummy : public SpellScriptLoader
{
    public:
        spell_tyrande_moonlit_dummy() : SpellScriptLoader("spell_tyrande_moonlit_dummy") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
            {
                isPeriodic = true;
                amplitude = 1000;
            }

            void HandleTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    float dist = 100.f;
                    dist *= caster->GetObjectScale();

                    if (target->GetExactDist2dSq(caster) > dist)
                    {
                        target->CastSpell(target, 101841, false);
                        Remove(AURA_REMOVE_BY_DEFAULT);
                    }
                }
            }

            void Register() override
            {
                DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_script_impl::CalcPeriodic, EFFECT_1, SPELL_AURA_DUMMY);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_echo_of_tyrande()
{
    new boss_echo_of_tyrande();
    new npc_tyrande_moonlance();
    new npc_tyrande_moonlance_limb("npc_tyrande_moonlance_limb_left", 0);
    new npc_tyrande_moonlance_limb("npc_tyrande_moonlance_limb_center", 1);
    new npc_tyrande_moonlance_limb("npc_tyrande_moonlance_limb_right", 2);
    new npc_tyrande_time_twisted_minion();

    new spell_tyrande_tears_of_elune();
    new spell_tyrande_eyes_of_the_goddess();
    new spell_tyrande_shrink();
    new spell_tyrande_moonlit_dummy();
}

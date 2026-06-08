#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CreatureTextMgr.h"
#include "ScriptedSmoothEscortAI.h"
#include "Pet.h"
#include "well_of_eternity.h"

enum
{
    TYPE_HUNTED_TARGET_GUID                 = 101,
    TYPE_ACHIEVEMENT_DATA                   = 102,

    ACTION_ENGAGE_ILLIDAN                   = -1,
    ACTION_DRAIN_ESSENCE                    = -2,
    ACTION_PEROTHARN_CAMUFLAGE              = -3,
    ACTION_ILLIDAN_RECOVERED                = -4,
};

const GOPosition TempleFireWallSP[3] =
{
    { 3389.360f, -4943.436f, 182.7184f, 5.515242f, 0.f, 0.f, -0.3746061f, 0.9271840f },
    { 3360.329f, -4961.382f, 182.7370f, 5.061456f, 0.f, 0.f, -0.5735760f, 0.8191524f },
    { 3375.396f, -4954.125f, 182.6176f, 5.305802f, 0.f, 0.f, -0.4694710f, 0.8829479f },
};

const GOPosition FightFireWallSP[13] =
{
    { 3322.313f, -4818.837f, 180.7425f, 1.151916f, 0.f, 0.f, 0.54463860f, 0.8386708f },
    { 3263.269f, -4883.813f, 180.3438f, 2.530723f, 0.f, 0.f, 0.95371630f, 0.3007079f },
    { 3411.050f, -4888.630f, 180.2856f, 5.846854f, 0.f, 0.f, -0.2164392f, 0.9762961f },
    { 3273.615f, -4854.177f, 180.7622f, 2.164206f, 0.f, 0.f, 0.88294700f, 0.4694727f },
    { 3379.935f, -4832.356f, 181.0727f, 0.436331f, 0.f, 0.f, 0.21643920f, 0.9762961f },
    { 3266.532f, -4917.332f, 179.4692f, 2.827430f, 0.f, 0.f, 0.98768810f, 0.1564362f },
    { 3352.314f, -4820.179f, 180.4626f, 0.715584f, 0.f, 0.f, 0.35020730f, 0.9366722f },
    { 3298.977f, -4957.694f, 178.9014f, 3.961899f, 0.f, 0.f, -0.9170599f, 0.3987495f },
    { 3407.760f, -4920.389f, 180.4311f, 5.201083f, 0.f, 0.f, -0.5150375f, 0.8571676f },
    { 3294.898f, -4831.965f, 180.5054f, 1.710422f, 0.f, 0.f, 0.75470920f, 0.6560594f },
    { 3399.487f, -4852.884f, 180.6198f, 0.017452f, 0.f, 0.f, 0.00872612f, 0.9999619f },
    { 3336.952f, -4967.175f, 179.4767f, 4.188792f, 0.f, 0.f, -0.8660250f, 0.5000008f },
    { 3279.636f, -4938.483f, 181.2796f, 3.926996f, 0.f, 0.f, -0.9238787f, 0.3826855f },
};

const Position HuntingSummonStalkerSP = { 3335.072f, -4891.540f, 181.160f, 5.288f };

const Position HuntingSummonCircleSP[8]=
{
    { 3338.792f, -4898.623f, 181.2851f, 0.f },
    { 3332.695f, -4899.179f, 181.2851f, 0.f },
    { 3327.990f, -4895.260f, 181.2851f, 0.f },
    { 3327.433f, -4889.163f, 181.2851f, 0.f },
    { 3331.352f, -4884.458f, 181.2851f, 0.f },
    { 3337.449f, -4883.901f, 181.2851f, 0.f },
    { 3342.154f, -4887.820f, 181.2851f, 0.f },
    { 3342.711f, -4893.917f, 181.2851f, 0.f },
};

class boss_perotharn : public CreatureScript
{
    public:
        boss_perotharn() : CreatureScript("boss_perotharn") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        class HuntingGateEvent : public BasicEvent
        {
            public:
                HuntingGateEvent(Creature* creature)
                    : me(creature)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    if (InstanceScript* instance = me->GetInstanceScript())
                        if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ILLIDAN_HUNTING)))
                            if (illidan->IsAIEnabled())
                                illidan->AI()->DoAction(ACTION_ILLIDAN_RECOVERED);

                    me->CastSpell((Unit*)NULL, 105548, false);
                    me->DespawnOrUnsummon();
                    return true;
                }

            private:
                Creature* me;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_PEROTHARN) { }

            enum
            {
                ACTION_SAY_LOOKOUT              = 1,
                ACTION_SAY_FELGUARD             = 2,
                ACTION_SAY_SECURE               = 3,
                ACTION_HIDE                     = 4,
                ACTION_GUARDS_GO                = 5,
                ACTION_SAY_WORMS                = 6,
                ACTION_SUMMON_FIRE_WALL         = 7,
                ACTION_HIDE_BEFORE_BATTLE       = 8,
                ACTION_SUMMON_HUNTING_PORTAL    = 9,
                ACTION_ENFEEBLED                = 10,

                EVENT_FEL_FLAMES                = 11,
                EVENT_FEL_DECAY                 = 12,

                SAY_HE_IS_NEAR                  = 1,
                SAY_BE_ON_A_LOOKOUT             = 2,
                SAY_FELGUARD                    = 3,
                SAY_SECURE                      = 4,
                SAY_WORMS                       = 5,
                SAY_PALACE                      = 6,
                SAY_ENTER_COMBAT                = 7,
                SAY_ESSENCE                     = 8,
                SAY_SHADOWS_1                   = 9,
                SAY_SHADOWS_2                   = 10,
                SAY_YOU_CANT_HIDE               = 11,
                SAY_FOUND_PLAYER_1              = 12,
                SAY_FOUND_PLAYER_2              = 13,
                SAY_HIDE_WELL                   = 14,
                SAY_FRENZY                      = 15,
                SAY_DIED                        = 16,
                SAY_KILL_PLAYER                 = 17,

                SOUND_KILL_PLAYER               = 26129,

                STALKER_SAY_HUNTING             = 1,

                PEROTHARN_DEFAULT_EVENT_ID      = 1000000,
                PEROTHARN_ENFEEBLED_EVENT_ID    = 1000001
            };

            GuidList templeFireWall;
            GuidList fightFireWall;
            ObjectGuid huntingSummonStalkerGUID;
            bool drainEssence;
            bool frenzy;
            bool achievement;

            void InitializeAI()
            {
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                achievement = false;
                drainEssence = false;
                frenzy = false;
                me->SetReactState(REACT_DEFENSIVE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->m_Events.DeleteEventId(PEROTHARN_DEFAULT_EVENT_ID);

                if (Creature* stalker = ObjectAccessor::GetCreature(*me, huntingSummonStalkerGUID))
                    stalker->DespawnOrUnsummon();

                huntingSummonStalkerGUID.Clear();

                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) != ILLIDAN_HUNTING_DONE)
                {
                    me->CastSpell(me, 105014, false);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
                else
                {
                    DespawnFireWall(fightFireWall);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void DespawnFireWall(GuidList & fireWall)
            {
                for (auto itr = fireWall.begin(); itr != fireWall.end(); ++itr)
                    if (GameObject* go = ObjectAccessor::GetGameObject(*me, *itr))
                        go->Delete();

                fireWall.clear();
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_ILLIDAN_HUNTING_EVENT)
                {
                    switch (data)
                    {
                        case ILLIDAN_HUNTING_INIT_PEROTHARN:
                            sCreatureTextMgr->SendChat(me, SAY_HE_IS_NEAR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LOOKOUT), me->m_Events.CalculateTime(5000), true, PEROTHARN_DEFAULT_EVENT_ID);
                            break;
                        case ILLIDAN_HUNTING_DONE:
                            me->NearTeleportTo(3337.496f, -4894.032f, 181.078f, 2.163f);
                            me->SetHomePosition(3337.496f, -4894.032f, 181.078f, 2.163f);
                            me->RemoveAura(105014);
                            me->CastSpell(me, 105541, false);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                            sCreatureTextMgr->SendChat(me, SAY_PALACE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                    }
                }
            }

            void EndHunting()
            {
                instance->DoRemoveAurasDueToSpellOnPlayers(102994);
                me->CastSpell(me, 104939, false);
                me->CastSpell(me, 105541, false);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                events.ScheduleEvent(EVENT_FEL_FLAMES, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FEL_DECAY, urand(7000, 14000));

                if (Creature* stalker = ObjectAccessor::GetCreature(*me, huntingSummonStalkerGUID))
                    stalker->m_Events.AddEvent(new HuntingGateEvent(stalker), stalker->m_Events.CalculateTime(3000));

                summons.SetDespawnLock(true);

                for (SummonList::iterator itr = summons.begin(); itr != summons.end(); )
                {
                    if (Creature* summoned = sObjectAccessor->GetCreature(*me, *itr))
                    {
                        switch (summoned->GetEntry())
                        {
                            case 55879:
                            case 55868:
                                itr = summons.erase(itr);
                                summoned->Kill(summoned);
                                summoned->DespawnOrUnsummon(3000);
                                break;
                            default:
                                itr = summons.erase(itr);
                                summoned->DespawnOrUnsummon();
                                break;
                        }
                    }
                }

                summons.SetDespawnLock(false);
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_HUNTED_TARGET_GUID)
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        EndHunting();
                        me->m_Events.DeleteEventId(PEROTHARN_ENFEEBLED_EVENT_ID);
                        me->CastSpell(me, 105526, false);
                        me->CastSpell(target, 105496, false);
                        sCreatureTextMgr->SendChat(me, SAY_FOUND_PLAYER_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        sCreatureTextMgr->SendChat(me, SAY_FOUND_PLAYER_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ALL_PORTALS_CLOSED:
                        me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_WORMS), me->m_Events.CalculateTime(me->GetSplineDuration()), true, PEROTHARN_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_INIT_PRE_FIGHT:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_FIRE_WALL), me->m_Events.CalculateTime(0), true, PEROTHARN_DEFAULT_EVENT_ID);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_PEROTHARN_CAMUFLAGE:
                        sCreatureTextMgr->SendChat(me, SAY_SHADOWS_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        sCreatureTextMgr->SendChat(me, SAY_SHADOWS_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->RemoveAura(104939);
                        me->CastSpell(me, 105341, false);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_HUNTING_PORTAL), me->m_Events.CalculateTime(6000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_SAY_LOOKOUT:
                        sCreatureTextMgr->SendChat(me, SAY_BE_ON_A_LOOKOUT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_FELGUARD), me->m_Events.CalculateTime(4000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_SAY_FELGUARD:
                        instance->SetData(TYPE_PEROTHARN_ENTRANCE_INTRO, SPECIAL);
                        sCreatureTextMgr->SendChat(me, SAY_FELGUARD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_SECURE), me->m_Events.CalculateTime(4000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_SAY_SECURE:
                        sCreatureTextMgr->SendChat(me, SAY_SECURE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GUARDS_GO), me->m_Events.CalculateTime(3000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HIDE), me->m_Events.CalculateTime(5000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_GUARDS_GO:
                        instance->SetData(TYPE_PEROTHARN_ENTRANCE_INTRO, TO_BE_DECIDED);
                        break;
                    case ACTION_HIDE:
                        me->CastSpell(me, 105341, false);
                        me->DespawnOrUnsummon(1000);
                        break;
                    case ACTION_SAY_WORMS:
                        sCreatureTextMgr->SendChat(me, SAY_WORMS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_FIRE_WALL), me->m_Events.CalculateTime(5000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HIDE_BEFORE_BATTLE), me->m_Events.CalculateTime(8000), true, PEROTHARN_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_SUMMON_FIRE_WALL:
                        {
                            for (uint8 i = 0; i < 3; ++i)
                            {
                                if (GameObject* go = me->SummonGameObject(210130, TempleFireWallSP[i]))
                                {
                                    go->setActive(true);
                                    templeFireWall.push_back(go->GetGUID());
                                }
                            }
                        }
                        break;
                    case ACTION_HIDE_BEFORE_BATTLE:
                        me->CastSpell(me, 105341, false);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        break;
                    case ACTION_SUMMON_HUNTING_PORTAL:
                        {
                            for (uint8 i = 0; i < 8; ++i)
                                me->SummonCreature(56182, HuntingSummonCircleSP[i]);

                            me->SummonCreature(56248, HuntingSummonStalkerSP);
                            sCreatureTextMgr->SendChat(me, SAY_YOU_CANT_HIDE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENFEEBLED), me->m_Events.CalculateTime(40000), true, PEROTHARN_ENFEEBLED_EVENT_ID);
                        }
                        break;
                    case ACTION_ENFEEBLED:
                        EndHunting();
                        achievement = true;
                        me->CastSpell(me, 105442, false);
                        instance->DoRemoveAurasDueToSpellOnPlayers(105492);
                        sCreatureTextMgr->SendChat(me, SAY_HIDE_WELL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 56248:
                        sCreatureTextMgr->SendChat(summoned, STALKER_SAY_HUNTING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        summoned->SetReactState(REACT_PASSIVE);
                        huntingSummonStalkerGUID = summoned->GetGUID();
                        summoned->CastSpell((Unit*)NULL, 105491, false);
                        summoned->CastSpell(summoned, 107532, false, NULL, NULL, me->GetGUID());
                        summoned->CastSpell(summoned, 105353, false, NULL, NULL, me->GetGUID());
                        return;
                    case 56182:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell(summoned, 105462, false);
                        break;
                    case 56308:
                        summoned->CastSpell(summoned, 105760, false);
                        break;
                    case 57329:
                        summoned->CastSpell(summoned, 108214, false);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!drainEssence)
                {
                    if (me->HealthBelowPctDamaged(60, damage) && !me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ILLIDAN_HUNTING)))
                        {
                            if (illidan->IsAIEnabled())
                                illidan->AI()->DoAction(ACTION_DRAIN_ESSENCE);

                            me->SetFacingTo(me->GetAngle(illidan));
                        }

                        drainEssence = true;
                        events.Reset();
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->CastSpell((Unit*)NULL, 104905, false);
                        sCreatureTextMgr->SendChat(me, SAY_ESSENCE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                    }
                }
                else if (!frenzy && me->HealthBelowPctDamaged(20, damage))
                {
                    frenzy = true;
                    me->CastSpell(me, 105521, true);
                    sCreatureTextMgr->SendChat(me, SAY_FRENZY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                me->CastSpell(me, 104939, false);
                events.ScheduleEvent(EVENT_FEL_FLAMES, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FEL_DECAY, urand(7000, 14000));
                sCreatureTextMgr->SendChat(me, SAY_ENTER_COMBAT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ILLIDAN_HUNTING)))
                    if (illidan->IsAIEnabled())
                        illidan->AI()->DoAction(ACTION_ENGAGE_ILLIDAN);

                for (uint8 i = 0; i < 12; ++i)
                {
                    if (GameObject* go = me->SummonGameObject(210234, FightFireWallSP[i]))
                    {
                        go->setActive(true);
                        fightFireWall.push_back(go->GetGUID());
                    }
                }

                if (GameObject* go = me->SummonGameObject(210130, FightFireWallSP[12]))
                {
                    go->setActive(true);
                    fightFireWall.push_back(go->GetGUID());
                }

                for (uint8 i = 0; i < 47; ++i)
                {
                    if (Creature* stalker = me->SummonCreature(56189, *me))
                    {
                        stalker->SetReactState(REACT_PASSIVE);
                        stalker->GetMotionMaster()->MoveSplinePath(i, false, false, 14.f, true, true, true, true);
                    }
                }
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                {
                    if (urand(0, 1))
                        sCreatureTextMgr->SendChat(me, SAY_KILL_PLAYER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                    else
                        me->PlayDirectSound(SOUND_KILL_PLAYER);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                DespawnFireWall(fightFireWall);
                DespawnFireWall(templeFireWall);
                me->m_Events.DeleteEventId(PEROTHARN_DEFAULT_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                sCreatureTextMgr->SendChat(me, SAY_DIED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FEL_FLAMES:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 50.0f, true))
                                    me->CastSpell(target, 108141, false);

                                events.ScheduleEvent(EVENT_FEL_FLAMES, urand(12000, 24000));
                            }
                            break;
                        case EVENT_FEL_DECAY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 50.0f, true))
                                    me->CastSpell(target, 105544, false);

                                events.ScheduleEvent(EVENT_FEL_DECAY, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_perotharn_eye : public CreatureScript
{
    public:
        npc_perotharn_eye(const char* scriptName, uint32 lockSpellId)
            : CreatureScript(scriptName)
            , m_lockSpellId(lockSpellId)
        { }

    private:
        uint32 m_lockSpellId;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature, m_lockSpellId);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 lockSpellId)
                : ScriptedAI(creature)
                , m_lockSpellId(lockSpellId)
            { }

            enum
            {
                EVENT_CHASE_VICTIM  = 1,
                EVENT_LOCK_VICTIM   = 2,
            };

            EventMap events;
            uint32 m_lockSpellId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->CastSpell(me, 93105, false);

                float dist = std::numeric_limits<float>::max();
                Player* player = NULL;

                Map::PlayerList const & players = me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* m_player = itr->GetSource())
                    {
                        float m_dist = me->GetExactDist2dSq(m_player);

                        if (dist > m_dist)
                        {
                            dist = m_dist;
                            player = m_player;
                        }
                    }
                }

                if (player)
                    AttackStart(player);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
                events.ScheduleEvent(EVENT_LOCK_VICTIM, 2000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    float x, y, z;
                                    target->GetPosition(x, y, z);

                                    Movement::MoveSplineInit init(me);
                                    init.MoveTo(x, y, z, false);
                                    init.SetFacing(target);
                                    init.SetWalk(false);
                                    init.Launch();
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 500);
                            }
                            break;
                        case EVENT_LOCK_VICTIM:
                            me->CastSpell((Unit*)NULL, m_lockSpellId, false);
                            break;
                    }
                }
            }
        };
};

class spell_perotharn_drain_essence_damage : public SpellScriptLoader
{
    public:
        spell_perotharn_drain_essence_damage() : SpellScriptLoader("spell_perotharn_drain_essence_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void AdditionalEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    SetHitDamage(int32(target->GetMaxHealth() / 6));
                    target->CastSpell(target, 93422, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::AdditionalEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_hunting_channel : public SpellScriptLoader
{
    public:
        spell_perotharn_hunting_channel() : SpellScriptLoader("spell_perotharn_hunting_channel") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* target = GetCaster())
                {
                    int32 eyeId = aurEff->GetTickNumber() % 2 ? 55879 : 55868;

                    for (uint8 i = 0; i < 2; ++i)
                        target->CastCustomSpell(105463, SPELLVALUE_BASE_POINT0, eyeId, (Unit*)NULL, true);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_perotharn_hunting_summon_circle_trigger : public SpellScriptLoader
{
    public:
        spell_perotharn_hunting_summon_circle_trigger() : SpellScriptLoader("spell_perotharn_hunting_summon_circle_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetOriginalCaster();

                if (!(target && caster))
                    return;

                target->PlayOneShotAnimKit(1688);
                caster->SummonCreature(GetEffectValue(), *target);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_hunting_lock_on_stalker : public SpellScriptLoader
{
    public:
        spell_perotharn_hunting_lock_on_stalker() : SpellScriptLoader("spell_perotharn_hunting_lock_on_stalker") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                {
                    if (Unit* caster = GetCaster())
                        if (Unit* target = caster->GetVictim())
                            targets.sort(Trinity::ObjectDistanceOrderPred(target));

                    targets.resize(1);
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_hunting_lock_on_player : public SpellScriptLoader
{
    public:
        spell_perotharn_hunting_lock_on_player() : SpellScriptLoader("spell_perotharn_hunting_lock_on_player") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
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

class spell_perotharn_fel_fireball_aggro : public SpellScriptLoader
{
    public:
        spell_perotharn_fel_fireball_aggro() : SpellScriptLoader("spell_perotharn_fel_fireball_aggro") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (InstanceScript* instance = caster->GetInstanceScript())
                {
                    if (Creature* perotharn = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(TYPE_PEROTHARN)))
                    {
                        caster->CastSpell(caster, 105493, false);
                        target->CastSpell(target, 105538, false);
                        caster->CastSpell(perotharn, 105509, false);
                        caster->CastSpell((Unit*)NULL, 105492, false);
                        caster->CastSpell((Unit*)NULL, 105761, false, NULL, NULL, perotharn->GetGUID());

                        if (perotharn->IsAIEnabled())
                            perotharn->AI()->SetGUID(caster->GetGUID(), TYPE_HUNTED_TARGET_GUID);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_fel_decay_heal_aura : public SpellScriptLoader
{
    public:
        spell_perotharn_fel_decay_heal_aura() : SpellScriptLoader("spell_perotharn_fel_decay_heal_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* healer = eventInfo.GetActor();
                HealInfo* healInfo = eventInfo.GetHealInfo();

                if (caster && healer && healInfo)
                {
                    int32 amount = healInfo->GetHeal();
                    caster->CastCustomSpell(healer, 108128, &amount, NULL, NULL, true);
                }
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class achievement_perotharn_lazy_eye : public AchievementCriteriaScript
{
    public:
        achievement_perotharn_lazy_eye() : AchievementCriteriaScript("achievement_perotharn_lazy_eye") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

const float LegionDemonPathMain_L[8][3] =
{
    { 3452.774902f, -5079.942871f, 213.596954f },
    { 3444.124512f, -5066.482422f, 213.596939f },
    { 3443.043213f, -5064.800293f, 213.450027f },
    { 3425.742432f, -5037.880371f, 196.859833f },
    { 3387.897461f, -4978.992676f, 196.782440f },
    { 3374.921875f, -4958.802734f, 181.801743f },
    { 3334.914307f, -4896.549805f, 181.074188f },
    { 3330.589111f, -4889.819824f, 181.074188f },
};

const float LegionDemonPathMain_R[8][3] =
{
    { 3458.743896f, -5076.001953f, 213.596954f },
    { 3450.093506f, -5062.541504f, 213.596939f },
    { 3449.012207f, -5060.859375f, 213.373108f },
    { 3431.711426f, -5033.939453f, 196.782898f },
    { 3393.866455f, -4975.051758f, 196.782440f },
    { 3380.890869f, -4954.861816f, 181.706879f },
    { 3340.883301f, -4892.608887f, 181.074188f },
    { 3336.558105f, -4885.878906f, 181.074188f },
};

const float LegionDemonPathAdd_L[6][3] =
{
    { 3291.662f, -4829.250f, 181.074f }, { 3286.402f, -4818.348f, 181.472f }, 
    { 3269.146f, -4929.237f, 181.017f }, { 3256.296f, -4940.878f, 181.679f }, 
    { 3273.471f, -4935.967f, 181.017f }, { 3257.839f, -4943.137f, 181.679f },
};

const float LegionDemonPathAdd_R[6][3] =
{
    { 3297.631f, -4825.309f, 181.074f }, { 3290.197f, -4816.363f, 181.471f },
    { 3397.937f, -4846.362f, 181.079f }, { 3411.875f, -4841.136f, 181.705f },
    { 3402.262f, -4853.092f, 181.079f }, { 3414.072f, -4844.689f, 181.705f },
};

class npc_perotharn_intro_legion_demon : public CreatureScript
{
    public:
        npc_perotharn_intro_legion_demon() : CreatureScript("npc_perotharn_intro_legion_demon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_MOVE_ADDITIONAL_PATH = 1,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 demonId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LEGION_DEMON_ID)
                {
                    demonId = data;
                    uint8 waypointsCount = 8;

                    Movement::MoveSplineInit init(me);

                    G3D::Vector3 vertice0(0, 0, 0);
                    init.Path().push_back(vertice0);

                    switch (data)
                    {
                        case DATA_LEGION_DEMON_L_L:
                            waypointsCount = 7;
                        case DATA_LEGION_DEMON_C_L:
                        case DATA_LEGION_DEMON_L_R:
                            {
                                for (uint8 i = 0; i < waypointsCount; ++i)
                                {
                                    G3D::Vector3 vertice1(LegionDemonPathMain_L[i][0], LegionDemonPathMain_L[i][1], LegionDemonPathMain_L[i][2]);
                                    init.Path().push_back(vertice1);
                                }
                            }
                            break;

                        case DATA_LEGION_DEMON_R_L:
                            waypointsCount = 7;
                        case DATA_LEGION_DEMON_C_R:
                        case DATA_LEGION_DEMON_R_R:
                            {
                                for (uint8 i = 0; i < waypointsCount; ++i)
                                {
                                    G3D::Vector3 vertice1(LegionDemonPathMain_R[i][0], LegionDemonPathMain_R[i][1], LegionDemonPathMain_R[i][2]);
                                    init.Path().push_back(vertice1);
                                }
                            }
                            break;

                        default:
                            me->DespawnOrUnsummon();
                            return;
                    }

                    init.SetWalk(true);
                    init.SetVelocity(7.5);
                    init.SetUncompressed();
                    init.Launch();

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_ADDITIONAL_PATH), me->m_Events.CalculateTime(me->GetSplineDuration() - 250));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_MOVE_ADDITIONAL_PATH)
                {
                    if (InstanceScript* instance = me->GetInstanceScript())
                    {
                        if (instance->GetData(TYPE_PATH_LEFT_STATUS) == PATH_STATE_CLOSED)
                        {
                            if (instance->GetData(TYPE_PATH_RIGHT_STATUS) == PATH_STATE_CLOSED)
                            {
                                if (demonId == DATA_LEGION_DEMON_L_R || demonId == DATA_LEGION_DEMON_R_R)
                                    demonId = DATA_LEGION_DEMON_C_R;

                                if (demonId == DATA_LEGION_DEMON_L_L || demonId == DATA_LEGION_DEMON_R_L)
                                    demonId = DATA_LEGION_DEMON_C_L;
                            }
                            else
                            {
                                if (demonId == DATA_LEGION_DEMON_L_R)
                                    demonId = DATA_LEGION_DEMON_R_R;

                                if (demonId == DATA_LEGION_DEMON_L_L)
                                    demonId = DATA_LEGION_DEMON_R_L;
                            }
                        }
                    }

                    Movement::MoveSplineInit init(me);

                    switch (demonId)
                    {
                        case DATA_LEGION_DEMON_C_L:
                            init.MoveTo(LegionDemonPathAdd_L[0][0], LegionDemonPathAdd_L[0][1], LegionDemonPathAdd_L[0][2]);
                            init.MoveTo(LegionDemonPathAdd_L[1][0], LegionDemonPathAdd_L[1][1], LegionDemonPathAdd_L[1][2]);
                            break;
                        case DATA_LEGION_DEMON_L_R:
                            init.MoveTo(LegionDemonPathAdd_L[2][0], LegionDemonPathAdd_L[2][1], LegionDemonPathAdd_L[2][2]);
                            init.MoveTo(LegionDemonPathAdd_L[3][0], LegionDemonPathAdd_L[3][1], LegionDemonPathAdd_L[3][2]);
                            break;
                        case DATA_LEGION_DEMON_L_L:
                            init.MoveTo(LegionDemonPathAdd_L[4][0], LegionDemonPathAdd_L[4][1], LegionDemonPathAdd_L[4][2]);
                            init.MoveTo(LegionDemonPathAdd_L[5][0], LegionDemonPathAdd_L[5][1], LegionDemonPathAdd_L[5][2]);
                            break;
                        case DATA_LEGION_DEMON_C_R:
                            init.MoveTo(LegionDemonPathAdd_R[0][0], LegionDemonPathAdd_R[0][1], LegionDemonPathAdd_R[0][2]);
                            init.MoveTo(LegionDemonPathAdd_R[1][0], LegionDemonPathAdd_R[1][1], LegionDemonPathAdd_R[1][2]);
                            break;
                        case DATA_LEGION_DEMON_R_R:
                            init.MoveTo(LegionDemonPathAdd_R[2][0], LegionDemonPathAdd_R[2][1], LegionDemonPathAdd_R[2][2]);
                            init.MoveTo(LegionDemonPathAdd_R[3][0], LegionDemonPathAdd_R[3][1], LegionDemonPathAdd_R[3][2]);
                            break;
                        case DATA_LEGION_DEMON_R_L:
                            init.MoveTo(LegionDemonPathAdd_R[4][0], LegionDemonPathAdd_R[4][1], LegionDemonPathAdd_R[4][2]);
                            init.MoveTo(LegionDemonPathAdd_R[5][0], LegionDemonPathAdd_R[5][1], LegionDemonPathAdd_R[5][2]);
                            break;
                    }

                    init.SetWalk(true);
                    init.SetVelocity(5);
                    init.SetUncompressed();
                    init.Launch();

                    me->DespawnOrUnsummon(me->GetSplineDuration() + 2000);
                }
            }

            void SpellHit(Unit* caster, const SpellInfo * /*spell*/) override
            {
                if (caster->GetTypeId() == TYPEID_PLAYER)
                    instance->SetGuidData(TYPE_TROUBLEMAKER_GUID, caster->GetGUID());
            }

            void DamageTaken(Unit* attacker, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                instance->SetGuidData(TYPE_TROUBLEMAKER_GUID, attacker->GetGUID());
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

const float DemonEscapePath_0[3][3]=
{
    { 3273.478f, -4915.859f, 192.660f },
    { 3272.918f, -4930.472f, 181.019f },
    { 3257.883f, -4941.032f, 181.679f },
};

const float DemonEscapePath_1[3][3] =
{
    { 3380.374f, -4843.822f, 197.307f },
    { 3394.236f, -4851.858f, 181.078f },
    { 3413.192f, -4843.623f, 181.705f },
};

const float DemonEscapePath_2[3] = { 3287.761f, -4818.502f, 216.906f };

const float DemonEscapePath_3[3][3] =
{
    { 3320.140f, -4867.536f, 204.455f },
    { 3301.391f, -4838.933f, 181.078f },
    { 3288.323f, -4818.880f, 181.472f },
};

class npc_perotharn_intro_guardian_demon : public CreatureScript
{
    public:
        npc_perotharn_intro_guardian_demon() : CreatureScript("npc_perotharn_intro_guardian_demon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_MOVE_DOWN_0       = 1,
                EVENT_MOVE_PORTAL_0     = 2,
                EVENT_MOVE_DOWN_1       = 3,
                EVENT_MOVE_PORTAL_1     = 4,
                EVENT_MOVE_DOWN_2       = 5,
                EVENT_MOVE_DOWN_3       = 6,
                EVENT_MOVE_PORTAL_3     = 7,
                EVENT_SAY_CLOSING_2     = 8,

                SAY_PORTAL_CLOSING_1    = 1,
                SAY_PORTAL_CLOSING_2    = 2,
                SAY_KILL_PLAYER         = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetImmuneToPullPushEffects(true);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 74426, false);
            }

            void EnterCombat(Unit* who)
            {
                me->CastSpell(who, 102561, false);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    sCreatureTextMgr->SendChat(me, SAY_KILL_PLAYER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_GUARDIAN_DEMON_ESCAPE_ID)
                {
                    switch (data)
                    {
                        case 0:
                            sCreatureTextMgr->SendChat(me, SAY_PORTAL_CLOSING_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->GetMotionMaster()->MoveSplinePoint(DemonEscapePath_0[0][0], DemonEscapePath_0[0][1], DemonEscapePath_0[0][2], 7.f, true, true);
                            events.ScheduleEvent(EVENT_SAY_CLOSING_2, me->GetSplineDuration());
                            events.ScheduleEvent(EVENT_MOVE_DOWN_0, 14000);
                            break;
                        case 1:
                            sCreatureTextMgr->SendChat(me, SAY_PORTAL_CLOSING_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->GetMotionMaster()->MoveSplinePoint(DemonEscapePath_1[0][0], DemonEscapePath_1[0][1], DemonEscapePath_1[0][2], 7.f, true, true);
                            events.ScheduleEvent(EVENT_SAY_CLOSING_2, me->GetSplineDuration());
                            events.ScheduleEvent(EVENT_MOVE_DOWN_1, 14000);
                            break;
                        case 2:
                            me->GetMotionMaster()->MoveSplinePoint(DemonEscapePath_2[0], DemonEscapePath_2[1], DemonEscapePath_2[2], 7.f, true, true, (Unit*)NULL, 5.23f);
                            events.ScheduleEvent(EVENT_MOVE_DOWN_2, 45000);
                            break;
                        case 3:
                            sCreatureTextMgr->SendChat(me, SAY_PORTAL_CLOSING_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->GetMotionMaster()->MoveSplinePoint(DemonEscapePath_3[0][0], DemonEscapePath_3[0][1], DemonEscapePath_3[0][2], 7.f, true, true);
                            events.ScheduleEvent(EVENT_SAY_CLOSING_2, me->GetSplineDuration());
                            events.ScheduleEvent(EVENT_MOVE_DOWN_3, 37000);
                            break;
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_DOWN_0:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->GetMotionMaster()->MoveLand(0, DemonEscapePath_0[0][0], DemonEscapePath_0[0][1], 181.f);
                            events.ScheduleEvent(EVENT_MOVE_PORTAL_0, 3500);
                            break;
                        case EVENT_MOVE_PORTAL_0:
                            {
                                Movement::MoveSplineInit init(me);

                                G3D::Vector3 vertice0(0, 0, 0);
                                init.Path().push_back(vertice0);

                                for (uint8 i = 1; i < 3; ++i)
                                {
                                    G3D::Vector3 vertice1(DemonEscapePath_0[i][0], DemonEscapePath_0[i][1], DemonEscapePath_0[i][2]);
                                    init.Path().push_back(vertice1);
                                }

                                init.SetVelocity(5.f);
                                init.SetWalk(true);
                                init.SetUncompressed();
                                init.Launch();
                            }
                            break;
                        case EVENT_MOVE_DOWN_1:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->GetMotionMaster()->MoveLand(0, DemonEscapePath_1[0][0], DemonEscapePath_1[0][1], 181.f);
                            events.ScheduleEvent(EVENT_MOVE_PORTAL_1, 3500);
                            break;
                        case EVENT_MOVE_PORTAL_1:
                            {
                                Movement::MoveSplineInit init(me);

                                G3D::Vector3 vertice0(0, 0, 0);
                                init.Path().push_back(vertice0);

                                for (uint8 i = 1; i < 3; ++i)
                                {
                                    G3D::Vector3 vertice1(DemonEscapePath_1[i][0], DemonEscapePath_1[i][1], DemonEscapePath_1[i][2]);
                                    init.Path().push_back(vertice1);
                                }

                                init.SetVelocity(5.f);
                                init.SetWalk(true);
                                init.SetUncompressed();
                                init.Launch();
                            }
                            break;
                        case EVENT_MOVE_DOWN_2:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->GetMotionMaster()->MoveLand(0, DemonEscapePath_2[0], DemonEscapePath_2[1], 181.f);
                            break;
                        case EVENT_MOVE_DOWN_3:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->GetMotionMaster()->MoveLand(0, DemonEscapePath_3[0][0], DemonEscapePath_3[0][1], 181.f);
                            events.ScheduleEvent(EVENT_MOVE_PORTAL_3, 3500);
                            break;
                        case EVENT_MOVE_PORTAL_3:
                            {
                                Movement::MoveSplineInit init(me);

                                G3D::Vector3 vertice0(0, 0, 0);
                                init.Path().push_back(vertice0);

                                for (uint8 i = 1; i < 3; ++i)
                                {
                                    G3D::Vector3 vertice1(DemonEscapePath_3[i][0], DemonEscapePath_3[i][1], DemonEscapePath_3[i][2]);
                                    init.Path().push_back(vertice1);
                                }

                                init.SetVelocity(5.f);
                                init.SetWalk(true);
                                init.SetUncompressed();
                                init.Launch();
                            }
                            break;
                        case EVENT_SAY_CLOSING_2:
                            sCreatureTextMgr->SendChat(me, SAY_PORTAL_CLOSING_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (Unit* victim = me->GetVictim())
                    me->CastSpell(victim, 102561, false);

                DoMeleeAttackIfReady();
            }
        };
};

const float IllidanWP[180][3]=
{
    { 3175.041f, -4882.592f, 194.1483f },
    { 3179.541f, -4889.592f, 194.1483f },
    { 3185.791f, -4894.342f, 194.1483f },
    { 3192.041f, -4898.092f, 194.1483f },
    { 3194.407f, -4898.674f, 194.3566f },
    // First pause, waiting for players
    { 3197.438f, -4898.878f, 194.357f },
    { 3204.533f, -4899.527f, 194.357f },
    { 3210.930f, -4899.449f, 194.253f },
    { 3216.774f, -4899.453f, 194.180f },
    { 3221.436f, -4899.519f, 192.300f },
    { 3228.554f, -4899.428f, 188.483f },
    { 3234.969f, -4899.193f, 185.043f },
    { 3242.194f, -4898.949f, 180.981f },
    { 3249.116f, -4897.537f, 180.981f },
    { 3255.681f, -4895.914f, 181.077f },
    { 3261.573f, -4894.518f, 181.077f },
    { 3268.772f, -4892.982f, 181.077f },
    { 3274.753f, -4892.117f, 181.077f },
    { 3281.744f, -4892.283f, 181.077f },
    { 3285.975f, -4894.252f, 181.077f },
    { 3291.826f, -4898.053f, 181.077f },
    { 3294.851f, -4901.126f, 181.077f },
    // Second pause, wall of smoke
    { 3308.337f, -4920.556f, 181.078f },
    { 3310.968f, -4926.206f, 181.078f },
    { 3311.898f, -4938.648f, 181.212f },
    { 3309.515f, -4946.922f, 181.078f },
    { 3307.341f, -4951.566f, 181.078f },
    { 3305.137f, -4955.941f, 181.078f },
    { 3303.276f, -4960.713f, 181.078f },
    { 3301.398f, -4965.109f, 181.078f },
    { 3299.225f, -4970.270f, 181.078f },
    { 3297.111f, -4975.824f, 181.078f },
    { 3295.639f, -4980.003f, 181.078f },
    // Third pause, attack first crystal
    { 3300.422f, -4985.462f, 181.077f },
    { 3304.267f, -4988.622f, 181.077f },
    { 3307.641f, -4991.385f, 181.077f },
    { 3311.771f, -4994.691f, 181.127f },
    { 3316.808f, -4998.261f, 181.078f },
    { 3322.097f, -5001.205f, 181.078f },
    { 3327.282f, -5002.978f, 181.078f },
    { 3333.262f, -5004.512f, 181.078f },
    { 3339.533f, -5005.060f, 181.078f },
    { 3345.601f, -5005.073f, 181.078f },
    { 3352.237f, -5004.537f, 181.078f },
    { 3358.352f, -5003.008f, 181.078f },
    { 3363.766f, -5001.217f, 181.078f },
    { 3369.556f, -4999.057f, 181.078f },
    { 3375.038f, -4996.747f, 181.078f },
    { 3380.399f, -4994.184f, 181.078f },
    { 3386.293f, -4991.104f, 181.078f },
    { 3391.488f, -4988.206f, 181.078f },
    { 3396.346f, -4985.205f, 181.078f },
    { 3401.117f, -4981.669f, 181.078f },
    { 3405.519f, -4976.895f, 181.078f },
    { 3409.294f, -4972.287f, 181.078f },
    { 3413.533f, -4967.467f, 181.078f },
    { 3418.422f, -4962.292f, 181.078f },
    { 3423.308f, -4957.610f, 181.078f },
    { 3427.572f, -4953.144f, 181.078f },
    { 3431.150f, -4948.563f, 181.098f },
    { 3434.637f, -4943.176f, 181.169f },
    { 3437.455f, -4937.940f, 181.093f },
    { 3439.850f, -4931.515f, 181.077f },
    { 3440.718f, -4923.777f, 181.077f },
    { 3440.726f, -4917.030f, 181.077f },
    { 3440.331f, -4910.124f, 181.078f },
    { 3439.930f, -4904.777f, 181.078f },
    { 3439.770f, -4899.183f, 181.078f },
    { 3440.057f, -4894.646f, 181.078f },
    { 3441.314f, -4890.424f, 181.078f },
    // Fourth pause, attack second crystal
    { 3435.257f, -4882.271f, 181.078f },
    { 3430.575f, -4877.229f, 181.078f },
    { 3426.139f, -4872.918f, 181.078f },
    { 3420.986f, -4869.113f, 181.078f },
    { 3415.975f, -4866.130f, 181.078f },
    { 3411.110f, -4863.896f, 181.078f },
    { 3406.133f, -4862.246f, 181.078f },
    // Fifth pause, wait for second portal close
    { 3401.956f, -4860.174f, 181.078f },
    { 3396.714f, -4856.481f, 181.078f },
    { 3392.985f, -4852.964f, 181.078f },
    { 3390.783f, -4850.392f, 181.078f },
    { 3388.455f, -4846.907f, 181.078f },
    { 3386.681f, -4842.718f, 181.078f },
    { 3385.167f, -4837.823f, 181.078f },
    { 3383.729f, -4832.182f, 181.078f },
    { 3382.670f, -4827.290f, 181.078f },
    { 3381.944f, -4822.683f, 181.078f },
    { 3381.850f, -4818.616f, 181.060f },
    { 3382.511f, -4814.704f, 180.981f },
    { 3383.233f, -4811.976f, 182.138f },
    { 3384.472f, -4808.707f, 184.008f },
    { 3386.399f, -4804.454f, 186.511f },
    { 3388.485f, -4800.021f, 189.139f },
    { 3390.410f, -4796.044f, 191.507f },
    { 3392.098f, -4792.717f, 193.506f },
    { 3393.719f, -4789.750f, 194.180f },
    { 3395.590f, -4786.796f, 194.180f },
    { 3399.085f, -4782.438f, 194.141f },
    { 3402.917f, -4778.520f, 194.141f },
    { 3406.454f, -4775.649f, 194.141f },
    { 3411.022f, -4772.846f, 194.141f },
    { 3415.089f, -4771.102f, 194.141f },
    { 3419.095f, -4769.860f, 194.141f },
    { 3424.532f, -4769.498f, 194.141f },
    { 3427.596f, -4770.225f, 192.646f },
    { 3429.887f, -4771.094f, 191.333f },
    { 3432.734f, -4774.616f, 189.732f },
    { 3435.223f, -4777.991f, 189.732f },
    { 3438.076f, -4781.835f, 189.732f },
    { 3440.549f, -4785.376f, 189.732f },
    { 3443.248f, -4789.738f, 189.732f },
    { 3446.256f, -4794.871f, 189.732f },
    { 3449.240f, -4799.750f, 189.732f },
    // Sixth pause, waiting to slain demon
    { 3453.078f, -4806.285f, 189.732f },
    { 3455.554f, -4810.784f, 189.732f },
    { 3457.572f, -4814.339f, 189.732f },
    { 3459.050f, -4817.121f, 191.357f },
    { 3461.010f, -4820.708f, 193.549f },
    { 3462.772f, -4823.997f, 194.180f },
    { 3465.328f, -4828.317f, 194.132f },
    { 3468.249f, -4833.500f, 194.132f },
    { 3470.846f, -4838.199f, 194.132f },
    { 3472.974f, -4842.213f, 194.132f },
    // Seventh pause, attack third crystal
    { 3465.477f, -4827.847f, 194.132f },
    { 3462.953f, -4823.382f, 194.132f },
    { 3461.494f, -4820.733f, 193.681f },
    { 3460.551f, -4818.983f, 192.615f },
    { 3457.756f, -4813.841f, 189.730f },
    { 3455.919f, -4810.458f, 189.730f },
    { 3454.237f, -4807.389f, 189.730f },
    { 3452.303f, -4803.916f, 189.730f },
    { 3449.395f, -4799.000f, 189.730f },
    { 3446.080f, -4793.634f, 189.730f },
    { 3444.290f, -4790.626f, 189.730f },
    { 3441.104f, -4785.322f, 189.730f },
    { 3439.463f, -4782.766f, 189.730f },
    { 3435.896f, -4777.841f, 189.730f },
    { 3433.353f, -4774.929f, 189.730f },
    { 3430.575f, -4773.249f, 190.549f },
    { 3427.416f, -4771.750f, 192.422f },
    { 3425.432f, -4771.041f, 193.550f },
    { 3422.700f, -4770.446f, 194.180f },
    { 3418.521f, -4770.739f, 194.180f },
    { 3413.784f, -4772.811f, 194.141f },
    { 3409.611f, -4774.889f, 194.141f },
    { 3403.959f, -4778.372f, 194.141f },
    { 3401.742f, -4780.236f, 194.141f },
    { 3398.822f, -4783.280f, 194.141f },
    { 3396.120f, -4786.638f, 194.141f },
    { 3394.077f, -4789.488f, 194.141f },
    { 3392.569f, -4791.864f, 194.030f },
    { 3391.062f, -4794.653f, 192.331f },
    { 3390.315f, -4796.111f, 191.454f },
    { 3388.912f, -4798.923f, 189.769f },
    { 3387.444f, -4802.078f, 187.903f },
    { 3385.387f, -4806.778f, 185.152f },
    { 3384.410f, -4809.033f, 183.836f },
    { 3382.461f, -4813.779f, 180.981f },
    { 3381.312f, -4817.085f, 181.000f },
    { 3380.192f, -4820.409f, 181.077f },
    { 3378.765f, -4824.965f, 181.077f },
    { 3377.321f, -4829.530f, 181.077f },
    { 3375.993f, -4833.765f, 181.077f },
    { 3374.328f, -4839.236f, 181.077f },
    { 3373.094f, -4843.375f, 181.077f },
    { 3372.004f, -4846.818f, 181.077f },
    { 3370.546f, -4851.127f, 181.293f },
    { 3369.064f, -4854.042f, 181.078f },
    { 3366.220f, -4857.549f, 181.078f },
    { 3362.656f, -4860.564f, 181.078f },
    { 3359.077f, -4863.510f, 181.078f },
    { 3355.693f, -4865.780f, 181.078f },
    { 3352.006f, -4868.237f, 181.078f },
    { 3348.404f, -4870.608f, 181.078f },
    { 3344.422f, -4873.032f, 181.078f },
    { 3340.128f, -4875.631f, 181.078f },
    { 3335.879f, -4878.381f, 181.077f },
    { 3332.321f, -4880.817f, 181.077f },
    { 3331.350f, -4883.604f, 181.077f },
    { 3332.699f, -4886.181f, 181.077f },
};

const Position StalkerSP = { 3324.963f, -4898.221f, 181.160f, 3.718f };

#define GOSSIP_START_1 "I am ready to be hidden by your shadowcloak."
#define GOSSIP_START_2 "Let's go."

class npc_perotharn_intro_illidan_hunting : public CreatureScript
{
    public:
        npc_perotharn_intro_illidan_hunting() : CreatureScript("npc_perotharn_intro_illidan_hunting") { }

    private:
        enum
        {
            EVENT_INITIALIZE                = 1,
            EVENT_SAY_NOW                   = 2,
            EVENT_WALL_OF_SHADOW            = 3,
            EVENT_ACTIVATE_DISTRACT_STALKER = 4,
            EVENT_WALL_OF_SHADOW_FINISHING  = 5,
            EVENT_WALL_OF_SHADOW_FADE       = 6,
            EVENT_WALL_OF_SHADOW_DONE       = 7,
            EVENT_CONSUME_ESSENCE           = 8,
            EVENT_START_HUNTING             = 9,
            EVENT_DESTROY_PORTAL_L          = 10,
            EVENT_DESTROY_PORTAL_R          = 11,
            EVENT_DESTROY_PORTAL_C          = 12,
            EVENT_CONTINUE_HUNTING          = 13,
            EVENT_TO_THE_LAST_PORTAL        = 14,
            EVENT_SAY_SMASH_CRYSTAL         = 15,
            EVENT_SAY_ATTACK_NOW            = 16,
            EVENT_SAY_ANOTHER_DEMON         = 17,
            EVENT_CALL_PEROTHARN            = 18,
            EVENT_SAY_HUNTER                = 19,
            EVENT_SAY_YOU_DID_WELL          = 20,
            EVENT_JUMP_AWAY                 = 21,
            EVENT_SHADOWCLOAK               = 22,
            EVENT_SAY_PEROTHARNS_MAGIC      = 23,
            EVENT_INTERRUPT_DRAIN_ESSENCE   = 24,
            EVENT_PEROTHARN_CAMUFLAGE       = 25,
            EVENT_HIDE_FROM_PEROTHARN       = 26,
            EVENT_SAY_AGGRO_PEROTHARN       = 27,

            SPELL_RETURN_TO_SHADOWS         = 105635,
            SPELL_WALL_OF_SHADOW            = 104400,
            SPELL_WALL_SMOKE                = 110082,
            SPELL_SHADOWCLOAK               = 105915,

            ACTION_START_HUNTING            = 1,

            FACTION_AGGRESSIVE              = 2385,
            FACTION_PASSIVE                 = 2386,

            SAY_HELLO                       = 0,
            SAY_THINK                       = 1,
            SAY_NOW                         = 2,
            SAY_HIDE                        = 3,
            SAY_COME                        = 4,
            SAY_WARNING                     = 5,
            SAY_PALACE                      = 6,
            SAY_HOLD                        = 7,
            SAY_FADE                        = 8,
            SAY_ENTER_COMBAT                = 9,
            SAY_SMASH_CRYSTAL               = 10,
            SAY_ATTACK_NOW                  = 11,
            SAY_LEAVING                     = 12,
            SAY_SULFUR                      = 13,
            SAY_FINAL_PORTAL                = 14,
            SAY_CUT_THIS_ONE                = 15,
            SAY_UN_AWARE                    = 16,
            SAY_DEMONS                      = 17,
            SAY_DEMONS_2                    = 18,
            SAY_EASY                        = 19,
            SAY_ANOTHER_DEMON               = 20,
            SAY_NOTHING                     = 21,
            SAY_MAGIC                       = 22,
            SAY_RETURN_TO_SHADOWS           = 23,
            SAY_STRENGTH                    = 24,
            SAY_HUNTER                      = 25,
            SAY_YOU_DID_WELL                = 26,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + 1:
                    {
                        if (InstanceScript* instance = creature->GetInstanceScript())
                        {
                            instance->DoCastSpellOnPlayers(102994);
                            instance->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_IN_PROGRESS);
                        }

                        if (creature->IsAIEnabled())
                            sCreatureTextMgr->SendChat(creature, SAY_HIDE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                        player->PlayerTalkClass->ClearMenus();
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_START_2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
                    }
                    break;
                case GOSSIP_ACTION_INFO_DEF + 2:
                    {
                        if (creature->IsAIEnabled())
                            creature->AI()->DoAction(ACTION_START_HUNTING);

                        player->CLOSE_GOSSIP_MENU();
                    }
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) == ILLIDAN_HUNTING_INIT_ILLIDAN)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_START_1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                else
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_START_2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
                , stalkers(creature)
                , currentWpId(0)
                , reload(false)
            { }

            InstanceScript* instance;
            EventMap commonEvents;
            EventMap combatEvents;
            SummonList stalkers;
            uint8 currentWpId;
            bool init;
            bool reload;
            bool passive;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());

                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) < ILLIDAN_HUNTING_INIT_ILLIDAN)
                {
                    init = false;
                    me->SetVisible(false);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                }
                else
                {
                    init = true;
                    commonEvents.ScheduleEvent(EVENT_SHADOWCLOAK, 250);
                }

                me->SetReactDistance(10.f);
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                combatEvents.Reset();
                passive = true;
                me->setFaction(FACTION_PASSIVE);
            }

            void EnterEvadeMode() override
            {
                SmoothEscortAI::EnterEvadeMode();

                if (instance->GetBossState(TYPE_PEROTHARN) != DONE)
                    me->CastSpell(me, SPELL_SHADOWCLOAK, true);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 58200)
                {
                    stalkers.Summon(summoned);
                    summoned->CastSpell(summoned, SPELL_WALL_SMOKE, false);
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                if (summoned->GetEntry() == 58200)
                    stalkers.Despawn(summoned);
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_PORTAL_L_STATE:
                        {
                            if (currentWpId == 32 && data == DATA_PORTAL_UNPROTECTED)
                            {
                                commonEvents.CancelEvent(EVENT_SAY_ATTACK_NOW);
                                commonEvents.ScheduleEvent(EVENT_DESTROY_PORTAL_L, 1000);
                                commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, 2500);
                            }
                        }
                        break;
                    case TYPE_PORTAL_R_STATE:
                        {
                            if (currentWpId == 69 && data == DATA_PORTAL_UNPROTECTED)
                            {
                                commonEvents.CancelEvent(EVENT_SAY_ATTACK_NOW);
                                commonEvents.ScheduleEvent(EVENT_DESTROY_PORTAL_R, 1000);
                                commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, 2500);
                            }
                        }
                        break;
                    case TYPE_PORTAL_C_STATE:
                        {
                            if (currentWpId == 122 && data == DATA_PORTAL_UNPROTECTED)
                            {
                                sCreatureTextMgr->SendChat(me, SAY_FINAL_PORTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                commonEvents.CancelEvent(EVENT_SAY_ATTACK_NOW);
                                commonEvents.ScheduleEvent(EVENT_DESTROY_PORTAL_C, 1000);
                                commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, 25000);
                            }
                        }
                        break;
                    case TYPE_ILLIDAN_HUNTING_EVENT:
                        {
                            if (!init && data == ILLIDAN_HUNTING_INIT_ILLIDAN)
                            {
                                init = true;
                                me->SetVisible(true);
                                commonEvents.ScheduleEvent(EVENT_INITIALIZE, 250);
                            }
                        }
                        break;
                    case TYPE_FIRE_WALL_LAST_PORTAL:
                        {
                            if (data == DONE)
                            {
                                commonEvents.ScheduleEvent(EVENT_CONTINUE_HUNTING, 1000);
                                sCreatureTextMgr->SendChat(me, SAY_UN_AWARE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                        }
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_HUNTING:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        commonEvents.CancelEvent(EVENT_SAY_NOW);
                        commonEvents.ScheduleEvent(EVENT_START_HUNTING, 3500);
                        break;
                    case ACTION_ENGAGE_ILLIDAN:
                        {
                            if (me->getFaction() == FACTION_PASSIVE)
                            {
                                passive = false;
                                me->setFaction(FACTION_AGGRESSIVE);
                            }
                        }
                        break;
                    case ACTION_PEROTHARN_DIED:
                        commonEvents.ScheduleEvent(EVENT_SAY_HUNTER, 3000);
                        break;
                    case ACTION_PORTAL_CLOSED:
                        {
                            if (!reload)
                            {
                                if (me->getFaction() == FACTION_AGGRESSIVE)
                                {
                                    passive = true;
                                    me->setFaction(FACTION_PASSIVE);
                                }

                                sCreatureTextMgr->SendChat(me, SAY_LEAVING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                SetEscortPaused(false);
                                commonEvents.CancelEvent(EVENT_SAY_SMASH_CRYSTAL);
                            }
                        }
                        break;
                    case ACTION_PLAYERS_DIED:
                        stalkers.DespawnAll();
                        break;
                    case ACTION_ILLIDAN_HUNTING_EVENT_RELOAD:
                        reload = true;
                        break;
                    case ACTION_DRAIN_ESSENCE:
                        commonEvents.ScheduleEvent(EVENT_SAY_PEROTHARNS_MAGIC, 3000);
                        break;
                    case ACTION_ILLIDAN_RECOVERED:
                        me->SetReactState(REACT_AGGRESSIVE);
                        sCreatureTextMgr->SendChat(me, SAY_STRENGTH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!passive)
                    SmoothEscortAI::MoveInLineOfSight(who);

                if (reload && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 400.f && !who->ToPlayer()->IsGameMaster())
                {
                    reload = false;
                    instance->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_RELOAD);

                    switch (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT))
                    {
                        case ILLIDAN_HUNTING_IN_PROGRESS:
                            {
                                for (uint8 i = 5; i < 180; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                SetEscortPaused(true);
                                Start();
                                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                commonEvents.ScheduleEvent(EVENT_SAY_NOW, 1000);
                            }
                            break;
                        case ILLIDAN_HUNTING_FIRST_PORTAL:
                            {
                                for (uint8 i = 33; i < 180; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                Start();
                                sCreatureTextMgr->SendChat(me, SAY_LEAVING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                            break;
                        case ILLIDAN_HUNTING_SECOND_PORTAL:
                            {
                                for (uint8 i = 70; i < 180; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                Start();
                                sCreatureTextMgr->SendChat(me, SAY_LEAVING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                            break;
                        case ILLIDAN_HUNTING_THIRD_PORTAL_FIRE_WALL:
                            {
                                for (uint8 i = 113; i < 180; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                Start();
                                sCreatureTextMgr->SendChat(me, SAY_LEAVING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                            break;
                        case ILLIDAN_HUNTING_THIRD_PORTAL:
                            {
                                for (uint8 i = 123; i < 180; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                Start();
                                sCreatureTextMgr->SendChat(me, SAY_LEAVING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                            break;
                        case ILLIDAN_HUNTING_DONE:
                            commonEvents.ScheduleEvent(EVENT_SAY_ATTACK_NOW, 1000);
                            break;
                    }
                }
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 4:
                        sCreatureTextMgr->SendChat(me, SAY_THINK, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        SetEscortPaused(true);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        commonEvents.ScheduleEvent(EVENT_SAY_NOW, 10000);
                        break;
                    case 12:
                        {
                            if (instance->GetData(TYPE_PATH_LEFT_STATUS) == PATH_STATE_OPEN)
                                sCreatureTextMgr->SendChat(me, SAY_WARNING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        }
                        break;
                    case 21:
                        {
                            if (instance->GetData(TYPE_PATH_LEFT_STATUS) == PATH_STATE_OPEN)
                            {
                                sCreatureTextMgr->SendChat(me, SAY_HOLD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                SetEscortPaused(true);
                                instance->SetData(TYPE_PATH_LEFT_STATUS, PATH_STATE_CLOSED);
                                commonEvents.ScheduleEvent(EVENT_WALL_OF_SHADOW, 1000);
                            }
                        }
                        break;
                    case 32:
                        {
                            if (instance->GetData(TYPE_PATH_LEFT_STATUS) == PATH_STATE_OPEN)
                            {
                                currentWpId = 32;
                                SetEscortPaused(true);

                                if (instance->GetData(TYPE_PORTAL_L_STATE) == DATA_PORTAL_UNPROTECTED)
                                {
                                    commonEvents.ScheduleEvent(EVENT_DESTROY_PORTAL_L, 1000);
                                    commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, 2500);
                                }
                                else
                                    commonEvents.ScheduleEvent(EVENT_SAY_ATTACK_NOW, 1000);
                            }
                        }
                        break;
                    case 45:
                        sCreatureTextMgr->SendChat(me, SAY_PALACE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case 69:
                        {
                            if (instance->GetData(TYPE_PATH_RIGHT_STATUS) == PATH_STATE_OPEN)
                            {
                                currentWpId = 69;
                                SetEscortPaused(true);

                                if (instance->GetData(TYPE_PORTAL_R_STATE) == DATA_PORTAL_UNPROTECTED)
                                {
                                    commonEvents.ScheduleEvent(EVENT_DESTROY_PORTAL_R, 1000);
                                    commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, 2500);
                                }
                                else
                                    commonEvents.ScheduleEvent(EVENT_SAY_ATTACK_NOW, 1000);
                            }
                        }
                        break;
                    case 76:
                        {
                            if (instance->GetData(TYPE_PAUSE_AT_SECOND_PORTAL) == NOT_STARTED)
                            {
                                sCreatureTextMgr->SendChat(me, SAY_SULFUR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                SetEscortPaused(true);
                                commonEvents.ScheduleEvent(EVENT_TO_THE_LAST_PORTAL, 21000);
                            }
                        }
                        break;
                    case 112:
                        {
                            if (instance->GetData(TYPE_FIRE_WALL_LAST_PORTAL) == NOT_STARTED)
                            {
                                sCreatureTextMgr->SendChat(me, SAY_CUT_THIS_ONE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                SetEscortPaused(true);
                            }
                        }
                        break;
                    case 122:
                        {
                            if (instance->GetData(TYPE_PATH_CENTER_STATUS) == PATH_STATE_OPEN)
                            {
                                currentWpId = 122;
                                SetEscortPaused(true);

                                if (instance->GetData(TYPE_PORTAL_C_STATE) == DATA_PORTAL_UNPROTECTED)
                                {
                                    sCreatureTextMgr->SendChat(me, SAY_FINAL_PORTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                    commonEvents.ScheduleEvent(EVENT_DESTROY_PORTAL_C, 1000);
                                    commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, 25000);
                                }
                                else
                                    commonEvents.ScheduleEvent(EVENT_SAY_ATTACK_NOW, 1000);
                            }
                        }
                        break;
                    case 130:
                        sCreatureTextMgr->SendChat(me, SAY_DEMONS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case 160:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_CONTINUE_HUNTING, 10000);
                        break;
                    case 161:
                        sCreatureTextMgr->SendChat(me, SAY_DEMONS_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case 179:
                        sCreatureTextMgr->SendChat(me, SAY_EASY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        commonEvents.ScheduleEvent(EVENT_SAY_ANOTHER_DEMON, 5000);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                    damage = 0;
            }

            void EnterCombat(Unit* /*who*/)
            {
                commonEvents.CancelEvent(EVENT_SAY_ATTACK_NOW);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, false);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, false);

                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) != ILLIDAN_HUNTING_DONE)
                {
                    combatEvents.ScheduleEvent(EVENT_CONSUME_ESSENCE, 30000);
                    sCreatureTextMgr->SendChat(me, SAY_ENTER_COMBAT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                }
                else
                    commonEvents.ScheduleEvent(EVENT_SAY_AGGRO_PEROTHARN, 3000);
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);

                commonEvents.Update(diff);

                if (me->IsInEvadeMode())
                    return;

                if (uint32 eventId = commonEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INITIALIZE:
                            {
                                for (uint8 i = 0; i < 180; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                Start();
                                me->CastSpell(me, SPELL_SHADOWCLOAK, true);
                                sCreatureTextMgr->SendChat(me, SAY_HELLO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                            break;
                        case EVENT_SAY_NOW:
                            sCreatureTextMgr->SendChat(me, SAY_NOW, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_SAY_NOW, urand(25000, 50000));
                            break;
                        case EVENT_START_HUNTING:
                            sCreatureTextMgr->SendChat(me, SAY_COME, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            SetEscortPaused(false);
                            break;
                        case EVENT_WALL_OF_SHADOW:
                            {
                                me->SetFacingTo(5.98f);

                                if (Creature* stalker = me->SummonCreature(54506, StalkerSP, TEMPSUMMON_TIMED_DESPAWN, 10000))
                                {
                                    stalker->GetMotionMaster()->MovePoint(0, 3312.383f, -4906.39f, 181.2015f);
                                    me->CastSpell(stalker, SPELL_WALL_OF_SHADOW, false);
                                }

                                commonEvents.ScheduleEvent(EVENT_ACTIVATE_DISTRACT_STALKER, 5000);
                            }
                            break;
                        case EVENT_ACTIVATE_DISTRACT_STALKER:
                            {
                                for (SummonList::const_iterator itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, *itr))
                                        stalker->SetObjectScale(1.f);

                                commonEvents.ScheduleEvent(EVENT_WALL_OF_SHADOW_FADE, 10000);
                            }
                            break;
                        case EVENT_WALL_OF_SHADOW_FADE:
                            sCreatureTextMgr->SendChat(me, SAY_FADE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            SetEscortPaused(false);
                            commonEvents.ScheduleEvent(EVENT_WALL_OF_SHADOW_FINISHING, 3000);
                            break;
                        case EVENT_WALL_OF_SHADOW_FINISHING:
                            {
                                for (SummonList::const_iterator itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, *itr))
                                        stalker->SetObjectScale(0.1f);

                                commonEvents.ScheduleEvent(EVENT_WALL_OF_SHADOW_DONE, 2000);
                            }
                            break;
                        case EVENT_WALL_OF_SHADOW_DONE:
                            stalkers.DespawnAll();
                            instance->SetData(TYPE_PATH_LEFT_STATUS, PATH_STATE_OPEN);
                            break;
                        case EVENT_DESTROY_PORTAL_L:
                            instance->SetData(TYPE_PORTAL_REMOVE_LOCK_ID, 0);
                            break;
                        case EVENT_DESTROY_PORTAL_R:
                            instance->SetData(TYPE_PORTAL_REMOVE_LOCK_ID, 1);
                            break;
                        case EVENT_DESTROY_PORTAL_C:
                            instance->SetData(TYPE_PORTAL_REMOVE_LOCK_ID, 2);
                            break;
                        case EVENT_CONTINUE_HUNTING:
                            SetEscortPaused(false);
                            break;
                        case EVENT_TO_THE_LAST_PORTAL:
                            instance->SetData(TYPE_PAUSE_AT_SECOND_PORTAL, DONE);
                            sCreatureTextMgr->SendChat(me, SAY_LEAVING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            SetEscortPaused(false);
                            break;
                        case EVENT_SAY_SMASH_CRYSTAL:
                            sCreatureTextMgr->SendChat(me, SAY_SMASH_CRYSTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_SAY_SMASH_CRYSTAL, urand(25000, 50000));
                            break;
                        case EVENT_SAY_ATTACK_NOW:
                            sCreatureTextMgr->SendChat(me, SAY_ATTACK_NOW, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_SAY_ATTACK_NOW, urand(25000, 50000));
                            break;
                        case EVENT_SAY_ANOTHER_DEMON:
                            sCreatureTextMgr->SendChat(me, SAY_ANOTHER_DEMON, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_CALL_PEROTHARN, 3500);
                            break;
                        case EVENT_CALL_PEROTHARN:
                            instance->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_DONE);
                            commonEvents.ScheduleEvent(EVENT_SAY_ATTACK_NOW, urand(25000, 50000));
                            break;
                        case EVENT_SAY_HUNTER:
                            sCreatureTextMgr->SendChat(me, SAY_HUNTER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                            commonEvents.ScheduleEvent(EVENT_SAY_YOU_DID_WELL, 15000);
                            commonEvents.ScheduleEvent(EVENT_JUMP_AWAY, me->GetSplineDuration());
                            break;
                        case EVENT_SAY_YOU_DID_WELL:
                            sCreatureTextMgr->SendChat(me, SAY_YOU_DID_WELL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_JUMP_AWAY:
                            me->GetMotionMaster()->MoveJump(3434.138f, -5127.918f, 213.119f, 20.f, 20.f);
                            me->DespawnOrUnsummon(me->GetSplineDuration() + 500);
                            break;
                        case EVENT_SHADOWCLOAK:
                            me->CastSpell(me, SPELL_SHADOWCLOAK, true);
                            break;
                        case EVENT_SAY_AGGRO_PEROTHARN:
                            sCreatureTextMgr->SendChat(me, SAY_NOTHING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SAY_PEROTHARNS_MAGIC:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->RemoveAllAuras();
                            me->GetMotionMaster()->MoveFall();
                            sCreatureTextMgr->SendChat(me, SAY_MAGIC, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTERRUPT_DRAIN_ESSENCE, 1000);
                            break;
                        case EVENT_INTERRUPT_DRAIN_ESSENCE:
                            me->CastSpell((Unit*)NULL, 105543, false);
                            commonEvents.ScheduleEvent(EVENT_PEROTHARN_CAMUFLAGE, 5000);
                            break;
                        case EVENT_PEROTHARN_CAMUFLAGE:
                            {
                                me->CastStop();
                                me->CastSpell(me, 105547, false);

                                if (Creature* perotharn = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_PEROTHARN)))
                                    if (perotharn->IsAIEnabled())
                                        perotharn->AI()->DoAction(ACTION_PEROTHARN_CAMUFLAGE);

                                commonEvents.ScheduleEvent(EVENT_HIDE_FROM_PEROTHARN, 2000);
                            }
                            break;
                        case EVENT_HIDE_FROM_PEROTHARN:
                            me->CastSpell((Unit*)NULL, 105635, false);
                            sCreatureTextMgr->SendChat(me, SAY_RETURN_TO_SHADOWS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                combatEvents.Update(diff);

                if (uint32 eventId = combatEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CONSUME_ESSENCE:
                            me->CastSpell(me->GetVictim(), 104738, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_perotharn_intro_shadowcloak_helper_stalker : public CreatureScript
{
    public:
        npc_perotharn_intro_shadowcloak_helper_stalker() : CreatureScript("npc_perotharn_intro_shadowcloak_helper_stalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    me->DespawnOrUnsummon();
            }
        };
};

class npc_perotharn_intro_corrupted_arcanist : public CreatureScript
{
    public:
        npc_perotharn_intro_corrupted_arcanist() : CreatureScript("npc_perotharn_intro_corrupted_arcanist") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , portalId(0)
            { }

            enum
            {
                EVENT_ARCANE_ANNIHILATION   = 1,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 portalId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 110048, false);
                me->CastSpell(me, 107877, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Creature* illidan = me->GetCreature(*me, instance->GetGuidData(TYPE_ILLIDAN_HUNTING)))
                    if (illidan->IsAIEnabled())
                        illidan->AI()->DoAction(ACTION_ENGAGE_ILLIDAN);

                events.ScheduleEvent(EVENT_ARCANE_ANNIHILATION, 0);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LEGION_PORTAL_ID)
                    portalId = data;
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_PORTAL_GUARD_SLAIN_ID, portalId);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_ARCANE_ANNIHILATION)
                {
                    me->CastSpell(me->GetVictim(), 107865, false);
                    events.ScheduleEvent(EVENT_ARCANE_ANNIHILATION, 0);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_perotharn_intro_dreadlord_defender : public CreatureScript
{
    public:
        npc_perotharn_intro_dreadlord_defender() : CreatureScript("npc_perotharn_intro_dreadlord_defender") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , portalId(0)
            { }

            enum
            {
                EVENT_CARRION_SWARM     = 1,
                EVENT_DEMONIC_WARDING   = 2,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 portalId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Creature* illidan = me->GetCreature(*me, instance->GetGuidData(TYPE_ILLIDAN_HUNTING)))
                    if (illidan->IsAIEnabled())
                        illidan->AI()->DoAction(ACTION_ENGAGE_ILLIDAN);

                me->CastSpell((Unit*)NULL, 107900, false);
                events.ScheduleEvent(EVENT_CARRION_SWARM, urand(2500, 5000));
                events.ScheduleEvent(EVENT_DEMONIC_WARDING, urand(2000, 10000));
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LEGION_PORTAL_ID)
                    portalId = data;
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SetData(TYPE_PORTAL_GUARD_SLAIN_ID, portalId);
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
                        case EVENT_CARRION_SWARM:
                            me->CastSpell(me->GetVictim(), 107840, false);
                            events.ScheduleEvent(EVENT_CARRION_SWARM, urand(5000, 10000));
                            break;
                        case EVENT_DEMONIC_WARDING:
                            me->CastSpell((Unit*)NULL, 107900, false);
                            events.ScheduleEvent(EVENT_CARRION_SWARM, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_perotharn_intro_fel_crystal_stalker : public CreatureScript
{
    public:
        npc_perotharn_intro_fel_crystal_stalker() : CreatureScript("npc_perotharn_intro_fel_crystal_stalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , crystalId(0)
            { }

            enum
            {
                ACTION_SHATTER_FEL_CRYSTAL  = 1,
            };

            InstanceScript* instance;
            uint8 crystalId;
            bool active;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                uint8 pathId = 0;

                switch (crystalId)
                {
                    case 0:
                        pathId = TYPE_PATH_LEFT_STATUS;
                        break;
                    case 1:
                        pathId = TYPE_PATH_RIGHT_STATUS;
                        break;
                    case 2:
                        pathId = TYPE_PATH_CENTER_STATUS;
                        break;
                }

                if (instance->GetData(pathId) == PATH_STATE_OPEN)
                {
                    active = true;
                    me->CastSpell(me, 105055, false);
                    me->CastSpell(me, 105046, false);
                }
                else
                {
                    active = false;
                    me->CastSpell(me, 105119, false);
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_DEACTIVATE_CRYSTAL_ID && active)
                {
                    active = false;
                    crystalId = data;
                    me->RemoveAllAuras();
                    me->CastSpell((Unit*)NULL, 105074, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SHATTER_FEL_CRYSTAL), me->m_Events.CalculateTime(4000));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SHATTER_FEL_CRYSTAL)
                {
                    me->CastSpell((Unit*)NULL, 105004, false);
                    me->CastSpell((Unit*)NULL, 105079, false);
                    me->CastSpell(me, 105119, false);

                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->SetData(TYPE_DESTROYED_CRYSTAL_ID, crystalId);
                }
            }
        };
};

class go_perotharn_intro_portal_energy_focus : public GameObjectScript
{
    public:
        go_perotharn_intro_portal_energy_focus(const char* scriptName, uint8 portalId)
            : GameObjectScript(scriptName)
            , m_portalId(portalId)
        { }

    private:
        uint8 m_portalId;

        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(TYPE_DEACTIVATE_CRYSTAL_ID, m_portalId);

            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            return true;
        }
};

const Position FireWallStalkerSP = { 3194.479f, -4922.984f, 194.411f, 4.695f };

class npc_perotharn_intro_legion_demon_door_guard : public CreatureScript
{
    public:
        npc_perotharn_intro_legion_demon_door_guard() : CreatureScript("npc_perotharn_intro_legion_demon_door_guard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , demonId(0)
            { }

            enum
            {
                ACTION_GO_TO_FIRE_WALL      = 1,
                ACTION_SET_FACING           = 2,
                ACTION_SUMMON_FIRE_WALL     = 3,
                ACTION_FIRE_WALL_SUMMONED   = 4,

                EVENT_STRIKE_FEAR           = 1,
                EVENT_CRUSHING_LEAP         = 2,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 demonId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_LEGION_DEMON_DOOR_GUARD_ID:
                        demonId = data;
                        break;
                    case TYPE_PEROTHARN_ENTRANCE_INTRO:
                        {
                            if (data == TO_BE_DECIDED)
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GO_TO_FIRE_WALL), me->m_Events.CalculateTime(2500));
                        }
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_GO_TO_FIRE_WALL:
                        me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SET_FACING), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_SET_FACING:
                        me->SetFacingTo(4.8f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_FIRE_WALL), me->m_Events.CalculateTime(500));
                        break;
                    case ACTION_SUMMON_FIRE_WALL:
                        {
                            if (Creature* fireWall = me->SummonCreature(56096, FireWallStalkerSP, TEMPSUMMON_TIMED_DESPAWN, 5000))
                                fireWall->CastSpell(fireWall, 105247, false);

                            me->CastSpell(me, 105243, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FIRE_WALL_SUMMONED), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_FIRE_WALL_SUMMONED:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        instance->SetData(TYPE_PEROTHARN_ENTRANCE_INTRO, DONE);
                        break;
                }
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_DOCUMENTING_THE_TIMEWAYS) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109265, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_SLAIN_DEMON_DOOR_GUARD_ID, demonId);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (demonId == DATA_SECOND_FIRE_WALL_GUARD)
                    if (Creature* illidan = me->GetCreature(*me, instance->GetGuidData(TYPE_ILLIDAN_HUNTING)))
                        if (illidan->IsAIEnabled())
                            illidan->AI()->DoAction(ACTION_ENGAGE_ILLIDAN);

                events.ScheduleEvent(EVENT_STRIKE_FEAR, urand(2500, 5000));
                events.ScheduleEvent(EVENT_CRUSHING_LEAP, urand(5000, 10000));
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
                        case EVENT_STRIKE_FEAR:
                            me->CastSpell((Unit*)NULL, 103913, false);
                            events.ScheduleEvent(EVENT_STRIKE_FEAR, urand(2500, 5000));
                            break;
                        case EVENT_CRUSHING_LEAP:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.0f, true))
                                    me->CastSpell(target, 108474, false);

                                events.ScheduleEvent(EVENT_CRUSHING_LEAP, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const float FirewallCosmeticPos[7][3] =
{
    // 1 tick
    { 3204.615f, -4935.365f, 194.4112f },
    { 3182.099f, -4933.120f, 194.4112f },
    // 2 tick
    { 3201.065f, -4937.566f, 194.4112f },
    { 3185.144f, -4935.979f, 194.4112f },
    // 3 tick
    { 3197.066f, -4938.774f, 194.4112f },
    { 3188.825f, -4937.952f, 194.4112f },
    // 4 tick
    { 3192.892f, -4938.905f, 194.4112f },
};

class spell_perotharn_intro_summon_fel_firewall_cosmetic_ph : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_summon_fel_firewall_cosmetic_ph() : SpellScriptLoader("spell_perotharn_intro_summon_fel_firewall_cosmetic_ph") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                {
                    uint8 const tickId = aurEff->GetTickNumber();

                    if (tickId < 4)
                    {
                        uint8 j = (tickId - 1) * 2;

                        for (uint8 i = j; i <= j + 1; ++i)
                            caster->CastSpell(FirewallCosmeticPos[i][0], FirewallCosmeticPos[i][1], FirewallCosmeticPos[i][2], 105250, false);
                    }
                    else
                        caster->CastSpell(FirewallCosmeticPos[6][0], FirewallCosmeticPos[6][1], FirewallCosmeticPos[6][2], 105250, false);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_perotharn_intro_distract_demon_missile : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_distract_demon_missile() : SpellScriptLoader("spell_perotharn_intro_distract_demon_missile") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Function(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetOriginalCaster())
                {
                    if (GetExplTargetDest())
                    {
                        float x, y, z;
                        GetExplTargetDest()->GetPosition(x, y, z);
                        caster->SummonCreature(58200, x, y, z);
                    }
                }
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::Function, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_intro_shadowcloak_aggro_check_stealth : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_shadowcloak_aggro_check_stealth() : SpellScriptLoader("spell_perotharn_intro_shadowcloak_aggro_check_stealth") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_intro_shadowcloak_illidan_install_stalker : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_shadowcloak_illidan_install_stalker() : SpellScriptLoader("spell_perotharn_intro_shadowcloak_illidan_install_stalker") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                enum
                {
                    SPELL_SHADOWCLOAK_ARROW     = 105924,
                    SPELL_SHADOWCLOAK_CIRCLE    = 102951,
                };

                if (Unit* caster = GetCaster())
                {
                    if (Creature* stalker = caster->SummonCreature(56389, *caster))
                    {
                        stalker->setActive(true);
                        stalker->EnterVehicle(caster);
                        stalker->CastSpell(stalker, SPELL_SHADOWCLOAK_ARROW, true);
                        stalker->CastSpell(stalker, SPELL_SHADOWCLOAK_CIRCLE, true);
                    }
                }
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_SET_VEHICLE_ID, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_perotharn_intro_shadowcloak_player_install_stalker : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_shadowcloak_player_install_stalker() : SpellScriptLoader("spell_perotharn_intro_shadowcloak_player_install_stalker") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void AfterApplyExtra(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                enum
                {
                    SPELL_SHADOWCLOAK_CIRCLE    = 102951,
                };

                if (Unit* target = GetTarget())
                {
                    if (Creature* stalker = target->SummonCreature(55154, *target))
                    {
                        stalker->EnterVehicle(target);
                        stalker->CastSpell(stalker, SPELL_SHADOWCLOAK_CIRCLE, true);
                    }

                    target->CastSpell(target, 103004, true);
                    target->CastSpell(target, 103319, true);
                    target->CastSpell(target, 103420, true);
                    target->CastSpell(target, 103020, true);

                    if (Player* player = target->ToPlayer())
                        if (Pet* pet = player->GetPet())
                            player->CastSpell(pet, 110231, false);
                }
            }

            void AfterRemoveExtra(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->RemoveAura(103004);
                    target->RemoveAura(103319);
                    target->RemoveAura(103420);
                    target->RemoveAura(103020);

                    if (Player* player = target->ToPlayer())
                        if (Pet* pet = player->GetPet())
                            pet->RemoveAura(110231);
                }
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::AfterApplyExtra, EFFECT_0, SPELL_AURA_SET_VEHICLE_ID, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::AfterRemoveExtra, EFFECT_0, SPELL_AURA_SET_VEHICLE_ID, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_perotharn_intro_portal_kill_effect : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_portal_kill_effect() : SpellScriptLoader("spell_perotharn_intro_portal_kill_effect") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->DespawnOrUnsummon(300);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_perotharn_intro_fel_crystal_arc : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_fel_crystal_arc() : SpellScriptLoader("spell_perotharn_intro_fel_crystal_arc") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);

            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class at_perotharn_intro_nozdormu_near_entrance : public AreaTriggerScript
{
    public:
        at_perotharn_intro_nozdormu_near_entrance() : AreaTriggerScript("at_perotharn_intro_nozdormu_near_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) == ILLIDAN_HUNTING_NOT_STARTED)
                    instance->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_NOZDORMU);

            return true;
        }
};

class at_perotharn_intro_perotharn_near_entrance : public AreaTriggerScript
{
    public:
        at_perotharn_intro_perotharn_near_entrance() : AreaTriggerScript("at_perotharn_intro_perotharn_near_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) == ILLIDAN_HUNTING_INIT_NOZDORMU)
                    instance->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_PEROTHARN);

            return true;
        }
};

class at_perotharn_intro_illidan_near_entrance : public AreaTriggerScript
{
    public:
        at_perotharn_intro_illidan_near_entrance() : AreaTriggerScript("at_perotharn_intro_illidan_near_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) != ILLIDAN_HUNTING_DONE)
                    instance->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_ILLIDAN);

            return true;
        }
};

class spell_perotharn_intro_night_elf_illusion : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_night_elf_illusion() : SpellScriptLoader("spell_perotharn_intro_night_elf_illusion") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    if (Player* player = target->ToPlayer())
                    {
                        switch (player->GetTeam())
                        {
                            case HORDE:
                                {
                                    switch (player->getGender())
                                    {
                                        case GENDER_MALE:
                                            player->CastSpell(player, 108463, false);
                                            break;
                                        case GENDER_FEMALE:
                                            player->CastSpell(player, 108464, false);
                                            break;
                                    }
                                }
                                break;
                            case ALLIANCE:
                                {
                                    switch (player->getGender())
                                    {
                                        case GENDER_MALE:
                                            player->CastSpell(player, 108465, false);
                                            break;
                                        case GENDER_FEMALE:
                                            player->CastSpell(player, 108466, false);
                                            break;
                                    }
                                }
                                break;
                        }
                    }
                }
            }

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveAurasByType(SPELL_AURA_TRANSFORM);
            }

            void Register()
            {
                OnEffectApply += AuraEffectRemoveFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_perotharn_intro_shadowcloak_periodic : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_shadowcloak_periodic() : SpellScriptLoader("spell_perotharn_intro_shadowcloak_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (aurEff->GetTickNumber() % 3 == 0)
                    if (Unit* caster = GetCaster())
                        if (!caster->IsInCombat())
                            if (Aura* aura = caster->GetAura(103020))
                                if (aura->GetStackAmount() < 30)
                                    aura->ModStackAmount(1);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_perotharn_intro_shadow_walk : public SpellScriptLoader
{
    public:
        spell_perotharn_intro_shadow_walk() : SpellScriptLoader("spell_perotharn_intro_shadow_walk") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    uint8 stakAmount = GetStackAmount();

                    if (Aura* aura = target->AddAura(103018, target))
                        aura->SetDuration(stakAmount * 1000);
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_perotharn()
{
    new boss_perotharn();
    new npc_perotharn_eye("npc_perotharn_eye_on_stalker", 105375);
    new npc_perotharn_eye("npc_perotharn_eye_on_player", 107670);
    new npc_perotharn_intro_legion_demon();
    new npc_perotharn_intro_guardian_demon();
    new npc_perotharn_intro_illidan_hunting();
    new npc_perotharn_intro_shadowcloak_helper_stalker();
    new npc_perotharn_intro_corrupted_arcanist();
    new npc_perotharn_intro_dreadlord_defender();
    new npc_perotharn_intro_fel_crystal_stalker();
    new npc_perotharn_intro_legion_demon_door_guard();

    new go_perotharn_intro_portal_energy_focus("go_perotharn_intro_portal_energy_focus_l", 0);
    new go_perotharn_intro_portal_energy_focus("go_perotharn_intro_portal_energy_focus_r", 1);
    new go_perotharn_intro_portal_energy_focus("go_perotharn_intro_portal_energy_focus_c", 2);

    new at_perotharn_intro_nozdormu_near_entrance();
    new at_perotharn_intro_perotharn_near_entrance();
    new at_perotharn_intro_illidan_near_entrance();

    new achievement_perotharn_lazy_eye();

    new spell_perotharn_drain_essence_damage();
    new spell_perotharn_hunting_channel();
    new spell_perotharn_hunting_summon_circle_trigger();
    new spell_perotharn_hunting_lock_on_stalker();
    new spell_perotharn_hunting_lock_on_player();
    new spell_perotharn_fel_fireball_aggro();
    new spell_perotharn_fel_decay_heal_aura();
    new spell_perotharn_intro_summon_fel_firewall_cosmetic_ph();
    new spell_perotharn_intro_distract_demon_missile();
    new spell_perotharn_intro_shadowcloak_aggro_check_stealth();
    new spell_perotharn_intro_shadowcloak_illidan_install_stalker();
    new spell_perotharn_intro_shadowcloak_player_install_stalker();
    new spell_perotharn_intro_portal_kill_effect();
    new spell_perotharn_intro_fel_crystal_arc();
    new spell_perotharn_intro_night_elf_illusion();
    new spell_perotharn_intro_shadowcloak_periodic();
    new spell_perotharn_intro_shadow_walk();
}

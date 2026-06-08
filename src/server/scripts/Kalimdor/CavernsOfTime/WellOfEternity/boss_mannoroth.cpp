#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedSmoothEscortAI.h"
#include "CreatureTextMgr.h"
#include "Vehicle.h"
#include "well_of_eternity.h"
#include <array>

enum
{
    ACTION_MALFURION_SAY_MANNOROTH          = -1,
    ACTION_MALFURION_SAY_CANNOT_BREAK       = -2,
    ACTION_TYRANDE_SAY_HE_KNOWS             = -3,
    ACTION_TYRANDE_SAY_MOTHER_MOON          = -4,
    ACTION_TYRANDE_BLESSING_OF_ELUNE        = -5,
    ACTION_ANNIHILATORS_DONE                = -6,
    ACTION_TO_DOOMBRINGER                   = -7,
    ACTION_ATTACK_DOOMBRINGER               = -8,
    ACTION_TYRANDE_SAY_VIAL                 = -9,
    ACTION_TO_SHADOWBATS                    = -10,
    ACTION_MANNOROTH_YELL_RABBLE            = -11,
    ACTION_TYRANDE_SAY_DEMON_MAGIC          = -12,
    ACTION_CALL_SHADOWBATS                  = -13,
    ACTION_TO_VAROTHEN                      = -14,
    ACTION_ATTACK_SHADOWBATS                = -15,
    ACTION_ATTACK_MANNOROTH                 = -16,
    ACTION_MAGICAL_BLADE                    = -17,
    ACTION_INFERNAL_ARMOR                   = -18,
    ACTION_DEBILITATING_FLAY_REMOVE         = -19,
    ACTION_DEBILITATING_FLAY_APPLY          = -20,
    ACTION_OPEN_DEMONIC_PORTAL              = -21,
    ACTION_PORTAL_IS_OPENED                 = -22,
    ACTION_INFERTO                          = -23,
    ACTION_TYRANDE_COLLAPSES                = -24,
    ACTION_TYRANDE_SAY_ILLIDAN_1            = -25,
    ACTION_TYRANDE_SAY_ILLIDAN_2            = -26,
    ACTION_MANNOROTH_DEFEATED               = -27,
    ACTION_PLAYER_KILLED                    = -28,
    ACTION_DEBILITATORS_DONE                = -29,

    TYPE_SHADOWBAT_COMBAT_ID                = 101,
    TYPE_DEVASTATOR_ID                      = 102,
    TYPE_ACHIEVEMENT_DATA                   = 103,
};

const Position DoomguardDevastatorSP = { 3408.654f, -5468.643f, -9.908f, 4.224f };

const Position DebilitatorSP[2]=
{
    { 3295.438f, -5687.229f, 14.189f, 5.742f },
    { 3324.479f, -5694.274f, 13.962f, 3.176f },
};

const Position NetherTearSP = { 3339.809f, -5698.500f, 15.504f, 3.979f };

class boss_mannoroth : public CreatureScript
{
    public:
        boss_mannoroth() : CreatureScript("boss_mannoroth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature): BossAI(creature, TYPE_MANNOROTH) { }

            enum
            {
                EVENT_FELBLADE              = 1,
                EVENT_FEL_FIRESTORM         = 2,
                EVENT_RETURN_TO_COMBAT      = 3,
                EVENT_SUMMON_DEBILITATORS   = 4,
                EVENT_OPEN_DEMONIC_PORTAL   = 5,
                EVENT_SUMMON_FELHOUND       = 6,
                EVENT_SUMMON_FELGUARD       = 7,
                EVENT_SUMMON_DOOMGUARD      = 8,
                EVENT_SUMMON_INFERNO        = 9,
                EVENT_FEL_DRAIN             = 10,
                EVENT_EMOTE_INFERNO         = 11,
                EVENT_EMBEDDED_BLADE_2      = 12,
                EVENT_FINALE                = 13,
                EVENT_FINALE_ANIMKIT        = 14,
                EVENT_MOVE_TO_THE_PORTAL    = 15,
                EVENT_PORTAL_PULL           = 16,

                ACTION_SAY_AGGRO            = 1,
                ACTION_SUMMON_DEBILITATORS  = 2,

                SAY_RABBLE                  = 1,
                SAY_ENTER_COMBAT            = 2,
                SAY_FEL_FIRESTORM           = 3,
                SAY_SUMMON_DEBILITATORS     = 4,
                SAY_YOUR_BLOOD_IS_MINE_ELF  = 5,
                SAY_OPEN_DEMONIC_PORTAL     = 6,
                EMOTE_FELGUARD_POUR         = 7,
                EMOTE_DOOMGUARD_POUR        = 8,
                SAY_BURNING_EYES            = 9,
                EMOTE_INFERNO               = 10,
                SAY_RRRAAAGHHH              = 11,
                SAY_RIPPED                  = 12,
                SAY_KILL_PLAYER             = 13,
            };

            ObjectGuid netherTearGUID;
            uint8 eventHealthPct;
            bool achievement;
            bool bladeUsed;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                Reset();

                if (instance->GetData(TYPE_MANNOROTH_EVENT) < MANNOROTH_EVENT_VAROTHEN)
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                me->CastSpell(me, 102920, true);
                me->SetReactState(REACT_DEFENSIVE);
                eventHealthPct = 90;
                achievement = false;
                bladeUsed = false;

                if (Creature* netherTear = ObjectAccessor::GetCreature(*me, netherTearGUID))
                    netherTear->DespawnOrUnsummon();
            }

            void EnterEvadeMode()
            {
                instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_FAIL);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_MANNOROTH_EVENT && data == MANNOROTH_EVENT_VAROTHEN)
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint32(achievement);

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MANNOROTH_YELL_RABBLE:
                        sCreatureTextMgr->SendChat(me, SAY_RABBLE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_SAY_AGGRO:
                        sCreatureTextMgr->SendChat(me, SAY_ENTER_COMBAT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_MAGICAL_BLADE:
                        {
                            bladeUsed = true;
                            events.DelayEvents(5000);
                            events.CancelEvent(EVENT_SUMMON_DEBILITATORS);

                            if (Spell* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                            {
                                switch (spell->GetSpellInfo()->Id)
                                {
                                    case 103888:
                                        events.CancelEvent(EVENT_FELBLADE);
                                        events.RescheduleEvent(EVENT_FEL_FIRESTORM, 5000);
                                        break;
                                    case 103966:
                                        events.CancelEvent(EVENT_FEL_FIRESTORM);
                                        events.RescheduleEvent(EVENT_FELBLADE, 5000);
                                        break;
                                    case 105041:
                                        events.CancelEvent(EVENT_SUMMON_FELHOUND);
                                        events.RescheduleEvent(EVENT_OPEN_DEMONIC_PORTAL, 5000);
                                        break;
                                    case 105141:
                                        events.CancelEvent(EVENT_EMOTE_INFERNO);
                                        events.RescheduleEvent(EVENT_SUMMON_INFERNO, 5000);
                                        break;
                                }
                            }
                            else if (Spell* spell = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                            {
                                if (spell->GetSpellInfo()->Id == 103888)
                                {
                                    me->RemoveAura(103888);
                                    me->RemoveAura(103894);
                                    events.CancelEvent(EVENT_FELBLADE);
                                    events.RescheduleEvent(EVENT_FEL_FIRESTORM, 5000);
                                }
                            }

                            if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_LLIDAN)))
                                me->SetFacingTo(me->GetAngle(illidan));

                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastStop();
                            me->CastSpell(me, 109542, false);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN_NO_SHEATHE);
                            sCreatureTextMgr->SendChat(me, SAY_RRRAAAGHHH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_RETURN_TO_COMBAT, 4000);

                            if (Creature* blade = me->SummonCreature(55838, *me))
                            {
                                blade->SetReactState(REACT_PASSIVE);
                                blade->CastSpell(blade, 104823, true);
                                blade->EnterVehicle(me);
                            }

                            for (uint8 i = 0; i < 6; ++i)
                                if (Creature* strikePoint = me->SummonCreature(55839 , *me))
                                    strikePoint->EnterVehicle(me);
                        }
                        break;
                    case ACTION_MANNOROTH_EVENT_FAIL:
                        {
                            if (Creature* netherTear = ObjectAccessor::GetCreature(*me, netherTearGUID))
                                netherTear->DespawnOrUnsummon();

                            netherTearGUID.Clear();
                            summons.DespawnAll();
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                        }
                        break;
                    case ACTION_MANNOROTH_NETHER_PORTAL:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_DEBILITATORS), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_SUMMON_DEBILITATORS:
                        {
                            for (uint8 i = 0; i < 2; ++i)
                                me->SummonCreature(55762, DebilitatorSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                        }
                        break;
                    case ACTION_PLAYER_KILLED:
                        sCreatureTextMgr->SendChat(me, SAY_KILL_PLAYER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        break;
                    case ACTION_DEBILITATORS_DONE:
                        {
                            if (!bladeUsed)
                                events.ScheduleEvent(EVENT_SUMMON_DEBILITATORS, urand(50000, 75000));
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55838:
                    case 55839:
                        summons.Summon(summoned);
                        return;
                    case 54020:
                        netherTearGUID = summoned->GetGUID();
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54020:
                        netherTearGUID.Clear();
                        break;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(RAND(EVENT_FELBLADE, EVENT_FEL_FIRESTORM), urand(7000, 14000));
                events.ScheduleEvent(EVENT_SUMMON_DEBILITATORS, urand(50000, 75000));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_AGGRO), me->m_Events.CalculateTime(4000));

                if (instance->GetData(TYPE_MANNOROTH_EVENT) == MANNOROTH_EVENT_VAROTHEN)
                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_MANNOROTH);

                for (uint8 i = 0; i < 2; ++i)
                    me->SummonCreature(45979, DebilitatorSP[i]);

                me->SummonCreature(54020, NetherTearSP);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(eventHealthPct, damage))
                {
                    switch (eventHealthPct)
                    {
                        case 90:
                            {
                                eventHealthPct = 80;

                                if (instance->GetData(TYPE_MANNOROTH_EVENT) == MANNOROTH_EVENT_MANNOROTH)
                                {
                                    achievement = true;
                                    events.ScheduleEvent(EVENT_FEL_DRAIN, 0);
                                }
                            }
                            break;
                        case 80:
                            eventHealthPct = 70;
                            events.ScheduleEvent(EVENT_OPEN_DEMONIC_PORTAL, 0);
                            break;
                        case 70:
                            eventHealthPct = 60;
                            events.ScheduleEvent(EVENT_SUMMON_FELGUARD, 0);
                            break;
                        case 60:
                            eventHealthPct = 50;
                            events.ScheduleEvent(EVENT_SUMMON_DOOMGUARD, 0);
                            break;
                        case 50:
                            eventHealthPct = 5;
                            events.ScheduleEvent(EVENT_SUMMON_INFERNO, 0);
                            break;
                        case 5:
                            eventHealthPct = 0;
                            events.ScheduleEvent(EVENT_FINALE, 0);
                            break;
                    }
                }

                if (damage >= me->GetHealth())
                    damage = 0;
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    sCreatureTextMgr->SendChat(me, SAY_KILL_PLAYER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();

                if (Creature* netherTear = ObjectAccessor::GetCreature(*me, netherTearGUID))
                    netherTear->DespawnOrUnsummon();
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
                        case EVENT_FELBLADE:
                            me->CastSpell(me, 103966, false);
                            events.ScheduleEvent(EVENT_FEL_FIRESTORM, urand(30000, 40000));
                            break;
                        case EVENT_FEL_FIRESTORM:
                            me->CastSpell(me, 103888, false);
                            me->CastSpell(me, 103894, false);
                            sCreatureTextMgr->SendChat(me, SAY_FEL_FIRESTORM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_FELBLADE, urand(20000, 30000));
                            break;
                        case EVENT_RETURN_TO_COMBAT:
                            {
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                                me->SetReactState(REACT_AGGRESSIVE);

                                if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_LLIDAN)))
                                    if (illidan->IsAIEnabled())
                                        illidan->AI()->DoAction(ACTION_INFERNAL_ARMOR);
                            }
                            break;
                        case EVENT_SUMMON_DEBILITATORS:
                            me->CastSpell((Unit*)NULL, 104625, false);
                            sCreatureTextMgr->SendChat(me, SAY_SUMMON_DEBILITATORS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_FEL_DRAIN:
                            sCreatureTextMgr->SendChat(me, SAY_YOUR_BLOOD_IS_MINE_ELF, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->CastSpell((Unit*)NULL, 104961, false);
                            break;
                        case EVENT_OPEN_DEMONIC_PORTAL:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_OPEN_DEMONIC_PORTAL);

                                sCreatureTextMgr->SendChat(me, SAY_OPEN_DEMONIC_PORTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                me->CastSpell((Unit*)NULL, 105041, false);
                                events.ScheduleEvent(EVENT_SUMMON_FELHOUND, 6000);
                            }
                            break;
                        case EVENT_SUMMON_FELHOUND:
                            {
                                me->CastSpell(me, 105053, false);

                                if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_LLIDAN)))
                                    if (illidan->IsAIEnabled())
                                        illidan->AI()->DoAction(ACTION_PORTAL_IS_OPENED);
                            }
                            break;
                        case EVENT_SUMMON_FELGUARD:
                            me->CastSpell(me, 105057, false);
                            sCreatureTextMgr->SendChat(me, EMOTE_FELGUARD_POUR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SUMMON_DOOMGUARD:
                            me->CastSpell(me, 105061, false);
                            sCreatureTextMgr->SendChat(me, EMOTE_DOOMGUARD_POUR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SUMMON_INFERNO:
                            me->CastSpell(me, 105141, false);
                            sCreatureTextMgr->SendChat(me, SAY_BURNING_EYES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_EMOTE_INFERNO, 14000);
                            break;
                        case EVENT_EMOTE_INFERNO:
                            {
                                sCreatureTextMgr->SendChat(me, EMOTE_INFERNO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_INFERTO);
                            }
                            break;
                        case EVENT_EMBEDDED_BLADE_2:
                            me->RemoveAura(109542);
                            me->CastSpell(me, 104820, false);
                            break;
                        case EVENT_FINALE:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_MANNOROTH_DEFEATED);

                                if (Creature* netherTear = ObjectAccessor::GetCreature(*me, netherTearGUID))
                                {
                                    netherTear->RemoveAllAuras();
                                    netherTear->DespawnOrUnsummon(2000);
                                }

                                if (Player* player = instance->GetValidLootRecipient())
                                    player->RewardPlayerAndGroupAtKill(me, false);

                                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                                me->RemoveAura(105061);
                                me->RemoveAura(105057);
                                me->RemoveAura(105053);
                                me->CastSpell((Unit*)NULL, 105576, false);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_DONE);
                                instance->SetBossState(TYPE_MANNOROTH, DONE);
                                events.Reset();
                                events.ScheduleEvent(EVENT_FINALE_ANIMKIT, 4000);
                            }
                            break;
                        case EVENT_FINALE_ANIMKIT:
                            me->RemoveAura(105430);
                            me->CastSpell(me, 105422, false);
                            events.ScheduleEvent(EVENT_MOVE_TO_THE_PORTAL, 7500);
                            break;
                        case EVENT_MOVE_TO_THE_PORTAL:
                            {
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(3379.76f, -5713.32f, 13.81201f, false);
                                init.SetWalk(true);
                                init.SetOrientationInversed();
                                init.SetVelocity(1.85f);
                                init.Launch();

                                sCreatureTextMgr->SendChat(me, SAY_RIPPED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                events.ScheduleEvent(EVENT_PORTAL_PULL, 17000);
                            }
                            break;
                        case EVENT_PORTAL_PULL:
                            me->CastSpell(me, 105334, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const Position ShadowbatSP[2]=
{
    { 3310.451f, -5694.563f, 15.283f, 2.932f },
    { 3298.726f, -5721.524f, 16.112f, 2.356f },
};

class boss_mannoroth_captain_varothen : public CreatureScript
{
    public:
        boss_mannoroth_captain_varothen() : CreatureScript("boss_mannoroth_captain_varothen") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        class DropBladeEvent : public BasicEvent
        {
            public:
                DropBladeEvent(Unit* caster)
                    : m_caster(caster)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    m_caster->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, 0);
                    m_caster->CastSpell((Unit*)NULL, 104815, false);
                    return true;
                }

            private:
                Unit* m_caster;
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , shadowbatCount(0)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_MAGISTRIKE    = 1,

                SAY_HIGHGUARD       = 1,
                SAY_ENTER_COMBAT    = 2,
                SAY_DIED            = 3,
                SAY_KILL_PLAYER     = 4,
            };

            InstanceScript* instance;
            SummonList summons;
            EventMap events;
            std::array<ObjectGuid, 2> shadowbatGUID;
            ObjectGuid varothenBladeGUID;
            uint8 shadowbatCount;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();

                if (instance->GetData(TYPE_MANNOROTH_EVENT) < MANNOROTH_EVENT_VAROTHEN)
                {
                    for (uint8 i = 0; i < 2; ++i)
                    {
                        if (Creature* shadowbat = me->SummonCreature(55453, ShadowbatSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                        {
                            shadowbatGUID[i] = shadowbat->GetGUID();

                            if (Creature* rider = me->SummonCreature(55426, *shadowbat, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                                rider->EnterVehicle(shadowbat);
                        }
                    }

                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                me->setActive(true);
            }

            void Reset()
            {
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                me->SetReactState(REACT_DEFENSIVE);
                events.Reset();
            }

            void EnterEvadeMode()
            {
                instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_FAIL);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CALL_SHADOWBATS:
                        {
                            sCreatureTextMgr->SendChat(me, SAY_HIGHGUARD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                            for (uint8 i = 0; i < 2; ++i)
                                if (Creature* shadowbat = ObjectAccessor::GetCreature(*me, shadowbatGUID[i]))
                                    if (shadowbat->IsAIEnabled())
                                        shadowbat->AI()->SetData(TYPE_SHADOWBAT_COMBAT_ID, i);

                            shadowbatCount = 2;
                        }
                        break;
                    case ACTION_MANNOROTH_EVENT_FAIL:
                        {
                            for (uint8 i = 0; i < 2; ++i)
                                if (Creature* shadowbat = ObjectAccessor::GetCreature(*me, shadowbatGUID[i]))
                                    shadowbat->DespawnOrUnsummon();

                            if (Creature* blade = ObjectAccessor::GetCreature(*me, varothenBladeGUID))
                                blade->DespawnOrUnsummon();

                            summons.DespawnAll();
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                        }
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55837:
                        varothenBladeGUID.Clear();
                        break;
                    case 55453:
                        {
                            for (uint8 i = 0; i < 2; ++i)
                            {
                                if (summoned->GetGUID() == shadowbatGUID[i])
                                {
                                    shadowbatGUID[i].Clear();
                                    return;
                                }
                            }
                        }
                        break;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55837:
                        varothenBladeGUID = summoned->GetGUID();
                        return;
                    case 55453:
                        return;
                }

                summons.Summon(summoned);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                if (summoned->GetEntry() == 55453)
                {
                    --shadowbatCount;

                    if (!shadowbatCount)
                    {
                        instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_VAROTHEN);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (instance->GetData(TYPE_MANNOROTH_EVENT) == MANNOROTH_EVENT_VAROTHEN)
                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_MANNOROTH);

                sCreatureTextMgr->SendChat(me, SAY_ENTER_COMBAT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                events.ScheduleEvent(EVENT_MAGISTRIKE, urand(1500, 3000));
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    sCreatureTextMgr->SendChat(me, SAY_KILL_PLAYER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_DOCUMENTING_THE_TIMEWAYS) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109273, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                sCreatureTextMgr->SendChat(me, SAY_DIED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                me->m_Events.AddEvent(new DropBladeEvent(me), me->m_Events.CalculateTime(2000));
                instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_MANNOROTH_PHASE_2);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_MAGISTRIKE)
                {
                    me->CastSpell(me->GetVictim(), 103669, false);
                    events.ScheduleEvent(EVENT_MAGISTRIKE, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

const float IllidanWP[33][3] =
{
    { 3131.947f, -5558.172f, 18.060f },
    { 3126.359f, -5588.873f, 19.347f },
    { 3132.787f, -5570.671f, 18.489f },
    { 3136.177f, -5560.564f, 18.100f },
    { 3140.731f, -5563.721f, 18.030f },
    { 3146.439f, -5567.162f, 18.011f },
    { 3153.847f, -5572.227f, 18.041f },
    { 3160.057f, -5576.880f, 18.025f },
    { 3165.350f, -5581.905f, 18.003f },
    { 3169.232f, -5586.356f, 17.953f },
    { 3172.858f, -5592.439f, 17.691f },
    { 3175.177f, -5598.146f, 17.538f },
    { 3177.315f, -5605.065f, 17.707f },
    { 3180.003f, -5613.177f, 17.914f },
    { 3183.625f, -5621.983f, 18.000f },
    { 3187.072f, -5630.428f, 18.054f },
    { 3189.876f, -5638.264f, 18.055f },
    { 3192.742f, -5646.078f, 18.051f },
    { 3195.958f, -5653.157f, 18.007f },
    { 3199.254f, -5659.906f, 18.011f },
    { 3202.474f, -5666.392f, 18.011f },
    { 3206.050f, -5671.897f, 18.033f },
    { 3210.853f, -5675.986f, 18.100f },
    { 3214.979f, -5678.210f, 18.221f },
    { 3220.406f, -5680.539f, 18.455f },
    { 3224.791f, -5682.012f, 18.773f }, // At Doombringer

    { 3243.103f, -5691.289f, 18.608f },
    { 3256.833f, -5693.681f, 17.031f }, // At Shadowbats

    { 3266.166f, -5704.230f, 16.917f },
    { 3277.325f, -5705.929f, 16.494f },
    { 3286.601f, -5706.409f, 16.211f },
    { 3292.738f, -5707.146f, 16.108f },
    { 3299.845f, -5707.927f, 15.994f }, // At Varothen
};

class npc_mannoroth_illidan : public CreatureScript
{
    public:
        npc_mannoroth_illidan() : CreatureScript("npc_mannoroth_illidan") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
                , reload(false)
                , passive(true)
            { }

            enum
            {
                EVENT_DEMON_RUSH                            = 1,
                EVENT_AURA_OF_IMMOLATION                    = 2,
                EVENT_DARKLANCE                             = 3,
                EVENT_DARKLANCE_MANNOROTH                   = 4,
                EVENT_TAUNT_MANNOROTH                       = 5,
                EVENT_DEMON_RUSH_MANNOROTH                  = 6,

                EVENT_INTRO_ILLIDAN_SAY_BROTHER             = 1,
                EVENT_INTRO_MALFURION_SAY_MANNOROTH         = 2,
                EVENT_INTRO_MALFURION_SAY_CANNOT_BREAK      = 3,
                EVENT_INTRO_ILLIDAN_SAY_SHALL_BREAK         = 4,
                EVENT_INTRO_TYRANDE_SAY_HE_KNOWS            = 5,
                EVENT_INTRO_ILLIDAN_SAY_LET_THEM_COME       = 6,
                EVENT_INTRO_ILLIDAN_CAST_IMMOLATION         = 7,
                EVENT_INTRO_TYRANDE_SAY_MOTHER_MOON         = 8,
                EVENT_INTRO_TYRANDE_CAST_BLESSING_OF_ELUNE  = 9,
                EVENT_INTRO_ILLIDAN_ATTACK_DEMONS           = 10,
                EVENT_CONTINUE_HUNTING_TO_DOOMBRINGER       = 11,
                EVENT_DOOMBRINGER_ILLIDAN_SAY_FUN           = 12,
                EVENT_DOOMBRINGER_ILLIDAN_SAY_IDEA          = 13,
                EVENT_DOOMBRINGER_TYRANDE_SAY_VIAL          = 14,
                EVENT_DOOMBRINGER_ILLIDAN_SAY_PEOPLE        = 15,
                EVENT_DOOMBRINGER_ILLIDAN_CAST_VIAL         = 16,
                EVENT_DOOMBRINGER_ILLIDAN_SAY_POWER         = 17,
                EVENT_DOOMBRINGER_ILLIDAN_ATTACK            = 18,
                EVENT_DOOMBRINGER_DONE                      = 19,
                EVENT_CONTINUE_HUNTING_TO_SHADOWBATS        = 20,
                EVENT_SHADOWBATS_MANNOROTH_YELL_RABBLE      = 21,
                EVENT_SHADOWBATS_VAROTHEN_SAY_HIGHGUARD     = 22,
                EVENT_SHADOWBATS_TYRANDE_SAY_DEMON_MAGIC    = 23,
                EVENT_SHADOWBATS_ILLIDAN_SAY_REAL_ONE       = 24,
                EVENT_CONTINUE_HUNTING_TO_VAROTHEN          = 25,
                EVENT_ENCOUNTER_ILLIDAN_SAY_CONNECTED       = 26,
                EVENT_ENCOUNTER_ILLIDAN_SAY_SARGERAS_POWER  = 27,
                EVENT_ENCOUNTER_TYRANDE_SAY_ILLIDAN_1       = 28,
                EVENT_ENCOUNTER_ILLIDAN_SAY_SAVIOR          = 29,
                EVENT_ENCOUNTER_TYRANDE_SAY_ILLIDAN_2       = 30,
                EVENT_ENCOUNTER_ILLIDAN_SAY_DEMONIC         = 31,
                EVENT_OUTRO_MOVE_TO_TYRANDE                 = 32,
                EVENT_OUTRO_KNEEL_BEFORE_TYRANDE            = 33,

                SAY_BROTHER                                 = 1,
                SAY_SHALL_BREAK                             = 2,
                SAY_LET_THEM_COME                           = 3,
                SAY_PITIFUL_CREATURES                       = 4,
                SAY_FUN                                     = 5,
                SAY_IDEA                                    = 6,
                SAY_PEOPLE                                  = 7,
                EMOTE_VIAL                                  = 8,
                SAY_POWER                                   = 9,
                SAY_REAL_ONE                                = 10,
                SAY_HANDLE_VAROTHEN                         = 11,
                EMOTE_PORTAL                                = 12,
                SAY_CONNECTED                               = 13,
                SAY_INFERNAL_ARMOR                          = 14,
                SAY_SARGERAS_POWER                          = 15,
                SAY_SAVIOR                                  = 16,
                SAY_DEMONIC                                 = 17,
            };

            InstanceScript* instance;
            EventMap commonEvents;
            EventMap events;
            bool reload;
            bool passive;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode()
            {
                switch (instance->GetData(TYPE_MANNOROTH_EVENT))
                {
                    case MANNOROTH_EVENT_MANNOROTH:
                    case MANNOROTH_EVENT_MANNOROTH_PHASE_2:
                        instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_FAIL);
                        break;
                    default:
                        SmoothEscortAI::EnterEvadeMode();
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MANNOROTH_EVENT_RELOAD:
                        reload = true;
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                        break;
                    case ACTION_PORTAL_IS_OPENED:
                        sCreatureTextMgr->SendChat(me, EMOTE_PORTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        commonEvents.ScheduleEvent(EVENT_ENCOUNTER_ILLIDAN_SAY_CONNECTED, 7000);
                        break;
                    case ACTION_TYRANDE_COLLAPSES:
                        commonEvents.ScheduleEvent(EVENT_ENCOUNTER_ILLIDAN_SAY_SARGERAS_POWER, 5000);
                        break;
                    case ACTION_INFERNAL_ARMOR:
                        sCreatureTextMgr->SendChat(me, SAY_INFERNAL_ARMOR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_MANNOROTH_EVENT_FAIL:
                        instance->DoRemoveAurasDueToSpellOnPlayers(105009);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_MANNOROTH_EVENT)
                {
                    switch (data)
                    {
                        case MANNOROTH_EVENT_INTRO:
                            commonEvents.ScheduleEvent(EVENT_INTRO_ILLIDAN_SAY_BROTHER, 250);
                            break;
                        case MANNOROTH_EVENT_DOOMBRINGER:
                            {
                                passive = true;
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                sCreatureTextMgr->SendChat(me, SAY_PITIFUL_CREATURES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                commonEvents.Reset();
                                commonEvents.ScheduleEvent(EVENT_CONTINUE_HUNTING_TO_DOOMBRINGER, 250);

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_ANNIHILATORS_DONE);

                                if (reload)
                                {
                                    reload = false;

                                    for (uint8 i = 2; i < 33; ++i)
                                        AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                    Start(true);
                                }
                            }
                            break;
                        case MANNOROTH_EVENT_SHADOWBATS:
                            me->RemoveAura(103952);
                            passive = true;
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            commonEvents.ScheduleEvent(EVENT_CONTINUE_HUNTING_TO_SHADOWBATS, 250);
                            break;
                        case MANNOROTH_EVENT_VAROTHEN:
                            SetCombatMovement(true);
                            passive = true;
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            commonEvents.Reset();
                            commonEvents.ScheduleEvent(EVENT_CONTINUE_HUNTING_TO_VAROTHEN, 250);
                            break;
                        case MANNOROTH_EVENT_MANNOROTH:
                            {
                                passive = false;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                                if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                                {
                                    me->SetInCombatWith(mannoroth);
                                    mannoroth->SetInCombatWith(me);
                                    mannoroth->SetInCombatWithZone();
                                    me->AddThreat(mannoroth, std::numeric_limits<float>::max());
                                    mannoroth->AddThreat(me, std::numeric_limits<float>::max());
                                }

                                if (Creature* varothen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_VAROTHEN)))
                                    if (!varothen->IsInCombat())
                                        varothen->SetInCombatWithZone();

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_ATTACK_MANNOROTH);
                            }
                            break;
                        case MANNOROTH_EVENT_DONE:
                            passive = true;
                            me->RemoveAllAuras();
                            me->SetReactState(REACT_PASSIVE);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->DeleteThreatList();
                            me->CombatStop(true);
                            me->CastStop();
                            me->StopMoving();
                            me->RemoveAllAuras();
                            instance->DoRemoveAurasDueToSpellOnPlayers(105009);
                            events.Reset();
                            commonEvents.Reset();
                            commonEvents.ScheduleEvent(EVENT_OUTRO_MOVE_TO_TYRANDE, 500);
                            break;
                    }
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!passive)
                    SmoothEscortAI::MoveInLineOfSight(who);

                if (reload && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 100.f && !who->ToPlayer()->IsGameMaster())
                {
                    reload = false;
                    uint32 eventId = instance->GetData(TYPE_MANNOROTH_EVENT);
                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_INITIALIZE);

                    if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                        if (tyrande->IsAIEnabled())
                            tyrande->AI()->SetData(TYPE_MANNOROTH_EVENT_RELOAD, eventId);

                    switch (eventId)
                    {
                        case MANNOROTH_EVENT_ANNIHILATORS:
                            commonEvents.ScheduleEvent(EVENT_INTRO_ILLIDAN_ATTACK_DEMONS, 0);
                            break;
                        case MANNOROTH_EVENT_DOOMBRINGER:
                            {
                                for (uint8 i = 26; i < 33; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                SetEscortPaused(true);
                                Start(true);
                                commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_SAY_FUN, 0);
                            }
                            break;
                        case MANNOROTH_EVENT_SHADOWBATS:
                            {
                                for (uint8 i = 28; i < 33; ++i)
                                    AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                SetEscortPaused(true);
                                Start(true);
                                SetCombatMovement(false);
                                passive = false;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                commonEvents.ScheduleEvent(EVENT_SHADOWBATS_MANNOROTH_YELL_RABBLE, 0);
                            }
                            break;
                        case MANNOROTH_EVENT_VAROTHEN:
                            sCreatureTextMgr->SendChat(me, SAY_HANDLE_VAROTHEN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                    }
                }
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 1:
                        {
                            if (instance->GetData(TYPE_MANNOROTH_EVENT) == MANNOROTH_EVENT_ANNIHILATORS)
                            {
                                SetEscortPaused(true);
                                passive = false;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                                if (Creature* demon = me->FindNearestCreature(55519, 40.f))
                                    me->CastSpell(demon, 104205, false);
                                else
                                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_ANNIHILATORS_SPECIAL);
                            }
                        }
                        break;
                    case 2:
                        {
                            if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                if (tyrande->IsAIEnabled())
                                    tyrande->AI()->DoAction(ACTION_TO_DOOMBRINGER);
                        }
                        break;
                    case 25:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_SAY_FUN, 500);
                        break;
                    case 27:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_SHADOWBATS_MANNOROTH_YELL_RABBLE, 500);
                        break;
                    case 29:
                        {
                            if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                if (tyrande->IsAIEnabled())
                                    tyrande->AI()->DoAction(ACTION_TO_VAROTHEN);
                        }
                        break;
                    case 32:
                        sCreatureTextMgr->SendChat(me, SAY_HANDLE_VAROTHEN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                }
            }

            bool ShouldResetEmoteStateOnCombat() const
            {
                return false;
            }

            void EnterCombat(Unit* /*who*/)
            {
                switch (instance->GetData(TYPE_MANNOROTH_EVENT))
                {
                    case MANNOROTH_EVENT_INTRO:
                        events.ScheduleEvent(EVENT_AURA_OF_IMMOLATION, urand(2500, 5000));
                        events.ScheduleEvent(EVENT_DEMON_RUSH, urand(7000, 14000));
                        break;
                    case MANNOROTH_EVENT_DOOMBRINGER:
                        events.ScheduleEvent(EVENT_DARKLANCE, urand(2500, 5000));
                        events.ScheduleEvent(EVENT_AURA_OF_IMMOLATION, urand(2500, 5000));
                        events.ScheduleEvent(EVENT_DEMON_RUSH, urand(7000, 14000));
                        break;
                    case MANNOROTH_EVENT_SHADOWBATS:
                        events.ScheduleEvent(EVENT_DARKLANCE, urand(2500, 5000));
                        break;
                    case MANNOROTH_EVENT_MANNOROTH:
                        events.ScheduleEvent(EVENT_TAUNT_MANNOROTH, 7000);
                        events.ScheduleEvent(EVENT_DARKLANCE_MANNOROTH, 7000);
                        events.ScheduleEvent(EVENT_AURA_OF_IMMOLATION, 8000);
                        events.ScheduleEvent(EVENT_DARKLANCE, 9000);
                        events.ScheduleEvent(EVENT_DEMON_RUSH_MANNOROTH, 10000);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                    damage = 0;
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                commonEvents.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);

                if (me->IsInEvadeMode())
                    return;

                commonEvents.Update(diff);

                if (uint32 eventId = commonEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_ILLIDAN_SAY_BROTHER:
                            sCreatureTextMgr->SendChat(me, SAY_BROTHER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_MALFURION_SAY_MANNOROTH, 5000);
                            break;
                        case EVENT_INTRO_MALFURION_SAY_MANNOROTH:
                            {
                                if (Creature* malfurion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_MALFURION)))
                                    if (malfurion->IsAIEnabled())
                                        malfurion->AI()->DoAction(ACTION_MALFURION_SAY_MANNOROTH);

                                commonEvents.ScheduleEvent(EVENT_INTRO_MALFURION_SAY_CANNOT_BREAK, 6000);
                            }
                            break;
                        case EVENT_INTRO_MALFURION_SAY_CANNOT_BREAK:
                            {
                                if (Creature* malfurion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_MALFURION)))
                                    if (malfurion->IsAIEnabled())
                                        malfurion->AI()->DoAction(ACTION_MALFURION_SAY_CANNOT_BREAK);

                                commonEvents.ScheduleEvent(EVENT_INTRO_ILLIDAN_SAY_SHALL_BREAK, 5000);
                            }
                            break;
                        case EVENT_INTRO_ILLIDAN_SAY_SHALL_BREAK:
                            sCreatureTextMgr->SendChat(me, SAY_SHALL_BREAK, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_TYRANDE_SAY_HE_KNOWS, 6000);
                            break;
                        case EVENT_INTRO_TYRANDE_SAY_HE_KNOWS:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_SAY_HE_KNOWS);

                                commonEvents.ScheduleEvent(EVENT_INTRO_ILLIDAN_SAY_LET_THEM_COME, 6000);
                            }
                            break;
                        case EVENT_INTRO_ILLIDAN_SAY_LET_THEM_COME:
                            sCreatureTextMgr->SendChat(me, SAY_LET_THEM_COME, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_ILLIDAN_CAST_IMMOLATION, 2000);
                            break;
                        case EVENT_INTRO_ILLIDAN_CAST_IMMOLATION:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                            commonEvents.ScheduleEvent(EVENT_INTRO_TYRANDE_SAY_MOTHER_MOON, 3000);
                            break;
                        case EVENT_INTRO_TYRANDE_SAY_MOTHER_MOON:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_SAY_MOTHER_MOON);

                                commonEvents.ScheduleEvent(EVENT_INTRO_TYRANDE_CAST_BLESSING_OF_ELUNE, 5000);
                            }
                            break;
                        case EVENT_INTRO_TYRANDE_CAST_BLESSING_OF_ELUNE:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_BLESSING_OF_ELUNE);

                                commonEvents.ScheduleEvent(EVENT_INTRO_ILLIDAN_ATTACK_DEMONS, 1000);
                            }
                            break;
                        case EVENT_INTRO_ILLIDAN_ATTACK_DEMONS:
                            {
                                if (instance->GetData(TYPE_MANNOROTH_EVENT) <= MANNOROTH_EVENT_ANNIHILATORS)
                                {
                                    for (uint8 i = 0; i < 33; ++i)
                                        AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                    Start(true);
                                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_ANNIHILATORS);
                                }
                                else
                                {
                                    for (uint8 i = 2; i < 33; ++i)
                                        AddWaypoint(i, IllidanWP[i][0], IllidanWP[i][1], IllidanWP[i][2]);

                                    Start(true);
                                }
                            }
                            break;
                        case EVENT_CONTINUE_HUNTING_TO_DOOMBRINGER:
                            SetEscortPaused(false);
                            break;
                        case EVENT_DOOMBRINGER_ILLIDAN_SAY_FUN:
                            sCreatureTextMgr->SendChat(me, SAY_FUN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_SAY_IDEA, 5000);
                            break;
                        case EVENT_DOOMBRINGER_ILLIDAN_SAY_IDEA:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            sCreatureTextMgr->SendChat(me, SAY_IDEA, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_TYRANDE_SAY_VIAL, 3500);
                            break;
                        case EVENT_DOOMBRINGER_TYRANDE_SAY_VIAL:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_SAY_VIAL);

                                commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_SAY_PEOPLE, 6000);
                            }
                            break;
                        case EVENT_DOOMBRINGER_ILLIDAN_SAY_PEOPLE:
                            sCreatureTextMgr->SendChat(me, SAY_PEOPLE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_CAST_VIAL, 3500);
                            break;
                        case EVENT_DOOMBRINGER_ILLIDAN_CAST_VIAL:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                            me->CastSpell(me, 103952, false);
                            sCreatureTextMgr->SendChat(me, EMOTE_VIAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_SAY_POWER, 5000);
                            break;
                        case EVENT_DOOMBRINGER_ILLIDAN_SAY_POWER:
                            sCreatureTextMgr->SendChat(me, SAY_POWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_DOOMBRINGER_ILLIDAN_ATTACK, 3500);
                            break;
                        case EVENT_DOOMBRINGER_ILLIDAN_ATTACK:
                            {
                                if (Creature* doombringer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_DOOMBRINGER)))
                                {
                                    passive = false;
                                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    doombringer->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    AttackStart(doombringer);
                                    me->CastSpell(doombringer, 104205, true);

                                    if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                        if (tyrande->IsAIEnabled())
                                            tyrande->AI()->DoAction(ACTION_ATTACK_DOOMBRINGER);
                                }
                            }
                            break;
                        case EVENT_CONTINUE_HUNTING_TO_SHADOWBATS:
                            {
                                SetEscortPaused(false);

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TO_SHADOWBATS);
                            }
                            break;
                        case EVENT_SHADOWBATS_MANNOROTH_YELL_RABBLE:
                            {
                                if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                                    if (mannoroth->IsAIEnabled())
                                        mannoroth->AI()->DoAction(ACTION_MANNOROTH_YELL_RABBLE);

                                commonEvents.ScheduleEvent(EVENT_SHADOWBATS_VAROTHEN_SAY_HIGHGUARD, 7000);
                            }
                            break;
                        case EVENT_SHADOWBATS_VAROTHEN_SAY_HIGHGUARD:
                            {
                                SetCombatMovement(false);
                                passive = false;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_ATTACK_SHADOWBATS);

                                if (Creature* varothen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_VAROTHEN)))
                                    if (varothen->IsAIEnabled())
                                        varothen->AI()->DoAction(ACTION_CALL_SHADOWBATS);

                                commonEvents.ScheduleEvent(EVENT_SHADOWBATS_TYRANDE_SAY_DEMON_MAGIC, 10000);
                            }
                            break;
                        case EVENT_SHADOWBATS_TYRANDE_SAY_DEMON_MAGIC:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_SAY_DEMON_MAGIC);

                                commonEvents.ScheduleEvent(EVENT_SHADOWBATS_ILLIDAN_SAY_REAL_ONE, 5000);
                            }
                            break;
                        case EVENT_SHADOWBATS_ILLIDAN_SAY_REAL_ONE:
                            sCreatureTextMgr->SendChat(me, SAY_REAL_ONE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_CONTINUE_HUNTING_TO_VAROTHEN:
                            SetEscortPaused(false);
                            break;
                        case EVENT_ENCOUNTER_ILLIDAN_SAY_CONNECTED:
                            {
                                sCreatureTextMgr->SendChat(me, SAY_CONNECTED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_PORTAL_IS_OPENED);
                            }
                            break;
                        case EVENT_ENCOUNTER_ILLIDAN_SAY_SARGERAS_POWER:
                            sCreatureTextMgr->SendChat(me, SAY_SARGERAS_POWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->CastSpell(me, 104998, false);
                            commonEvents.ScheduleEvent(EVENT_ENCOUNTER_TYRANDE_SAY_ILLIDAN_1, 7000);
                            break;
                        case EVENT_ENCOUNTER_TYRANDE_SAY_ILLIDAN_1:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_SAY_ILLIDAN_1);

                                commonEvents.ScheduleEvent(EVENT_ENCOUNTER_ILLIDAN_SAY_SAVIOR, 4000);
                            }
                            break;
                        case EVENT_ENCOUNTER_ILLIDAN_SAY_SAVIOR:
                            sCreatureTextMgr->SendChat(me, SAY_SAVIOR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_ENCOUNTER_TYRANDE_SAY_ILLIDAN_2, 8000);
                            break;
                        case EVENT_ENCOUNTER_TYRANDE_SAY_ILLIDAN_2:
                            {
                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_SAY_ILLIDAN_2);

                                commonEvents.ScheduleEvent(EVENT_ENCOUNTER_ILLIDAN_SAY_DEMONIC, 3000);
                            }
                            break;
                        case EVENT_ENCOUNTER_ILLIDAN_SAY_DEMONIC:
                            sCreatureTextMgr->SendChat(me, SAY_DEMONIC, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->CastSpell(me, 105009, true);
                            break;
                        case EVENT_OUTRO_MOVE_TO_TYRANDE:
                            me->GetMotionMaster()->MovePointSmooth(3321.793f, -5711.583f, 16.378f);
                            events.ScheduleEvent(EVENT_OUTRO_KNEEL_BEFORE_TYRANDE, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_OUTRO_KNEEL_BEFORE_TYRANDE:
                            {
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);

                                if (Creature* tyrande = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_TYRANDE)))
                                    me->SetFacingToObject(tyrande);
                            }
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEMON_RUSH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 40.0f))
                                    me->CastSpell(target, 104205, false);

                                events.ScheduleEvent(EVENT_DEMON_RUSH, urand(7000, 14000));
                            }
                            break;
                        case EVENT_AURA_OF_IMMOLATION:
                            me->CastSpell(me, 104379, false);
                            events.ScheduleEvent(EVENT_AURA_OF_IMMOLATION, urand(10000, 15000));
                            break;
                        case EVENT_DARKLANCE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f))
                                    me->CastSpell(target, 104394, false);

                                events.ScheduleEvent(EVENT_DARKLANCE, urand(7000, 14000));
                            }
                            break;
                        case EVENT_DARKLANCE_MANNOROTH:
                            {
                                if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                                    me->CastSpell(mannoroth, 104394, false);

                                events.ScheduleEvent(EVENT_DARKLANCE_MANNOROTH, urand(7000, 14000));
                            }
                            break;
                        case EVENT_DEMON_RUSH_MANNOROTH:
                            {
                                if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                                    me->CastSpell(mannoroth, 104205, false);

                                events.DelayEvents(me->GetSplineDuration() + 1000);
                                events.ScheduleEvent(EVENT_DEMON_RUSH_MANNOROTH, urand(3500, 7000));
                            }
                            break;
                        case EVENT_TAUNT_MANNOROTH:
                            {
                                if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                                    me->CastSpell(mannoroth, 104461, false);

                                events.ScheduleEvent(EVENT_TAUNT_MANNOROTH, urand(12000, 14000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const float TyrandeWP[37][3] =
{
    { 3136.177f, -5560.564f, 18.100f },
    { 3140.731f, -5563.721f, 18.030f },
    { 3146.439f, -5567.162f, 18.011f },
    { 3153.847f, -5572.227f, 18.041f },
    { 3160.057f, -5576.880f, 18.025f },
    { 3165.350f, -5581.905f, 18.003f },
    { 3169.232f, -5586.356f, 17.953f },
    { 3172.858f, -5592.439f, 17.691f },
    { 3175.177f, -5598.146f, 17.538f },
    { 3177.315f, -5605.065f, 17.707f },
    { 3180.003f, -5613.177f, 17.914f },
    { 3183.625f, -5621.983f, 18.000f },
    { 3187.072f, -5630.428f, 18.054f },
    { 3189.876f, -5638.264f, 18.055f },
    { 3192.742f, -5646.078f, 18.051f },
    { 3195.958f, -5653.157f, 18.007f },
    { 3199.254f, -5659.906f, 18.011f },
    { 3202.474f, -5666.392f, 18.011f },
    { 3206.050f, -5671.897f, 18.033f },
    { 3208.237f, -5675.672f, 18.012f },
    { 3213.786f, -5681.508f, 18.021f },
    { 3217.557f, -5684.670f, 18.117f }, // At Abyssal Doombringer

    { 3220.135f, -5687.268f, 18.011f },
    { 3224.683f, -5690.676f, 18.026f },
    { 3229.758f, -5693.948f, 18.008f },
    { 3235.439f, -5697.081f, 17.984f },
    { 3241.255f, -5699.575f, 17.892f },
    { 3247.821f, -5701.218f, 17.733f },
    { 3254.248f, -5702.491f, 17.505f }, // At Shadowbats

    { 3255.378f, -5702.905f, 17.476f },
    { 3263.291f, -5703.674f, 17.044f },
    { 3270.247f, -5702.766f, 16.566f },
    { 3279.164f, -5701.703f, 16.063f },
    { 3285.900f, -5701.031f, 15.850f },
    { 3291.634f, -5700.480f, 16.170f },
    { 3296.749f, -5699.988f, 15.903f },
    { 3301.077f, -5699.260f, 15.648f }, // At Varothen
};

class npc_mannoroth_tyrande : public CreatureScript
{
    public:
        npc_mannoroth_tyrande() : CreatureScript("npc_mannoroth_tyrande") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , summons(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_LUNAR_SHOT_1              = 1,
                EVENT_LUNAR_SHOT_2              = 2,
                EVENT_LUNAR_SHOT_3              = 3,
                EVENT_SUMMON_DEMONS             = 4,
                EVENT_SAY_HANDLE_THE_DEMONS     = 5,
                EVENT_EMOTE_DEBILITATING_FLAY   = 6,
                EVENT_MOVE_TO_OUT_OF_ARROWS     = 7,
                EVENT_OUT_OF_ARROWS             = 8,
                EVENT_EMOTE_MOON_GODDESS        = 9,
                EVENT_COLLAPS                   = 10,
                EVENT_SAY_HOLD_THEM_BACK        = 11,
                EVENT_EMOTE_COLLAPSES           = 12,

                SAY_HE_KNOWS                    = 1,
                SAY_MOTHER_MOON                 = 2,
                EMOTE_BLESSING_OF_ELUNE         = 3,
                SAY_VIAL                        = 4,
                SAY_DEMON_MAGIC                 = 5,
                SAY_HANDLE_THE_DEMONS           = 6,
                SAY_DEBILITATING_FLAY           = 7,
                EMOTE_DEBILITATING_FLAY         = 8,
                EMOTE_CAN_HOLD                  = 9,
                SAY_HOLD_THEM_BACK              = 10,
                SAY_OUT_OF_ARROWS               = 11,
                EMOTE_MOON_GODDESS              = 12,
                SAY_TOO_MANY                    = 13,
                EMOTE_COLLAPSES                 = 14,
                SAY_ILLIDAN_1                   = 15,
                SAY_ILLIDAN_2                   = 16,
                SAY_PORTAL_COLLAPSING           = 17,

                STAGE_NORMAL                    = 0x0,
                STAGE_BEFORE_OUT_OF_ARROWS      = 0x1,
                STAGE_ON_OUT_OF_ARROWS          = 0x2,
                STAGE_BEFORE_COLLAPS            = 0x4,
                STAGE_ON_COLLAPS                = 0x8,
            };

            InstanceScript* instance;
            SummonList summons;
            EventMap events;
            uint8 debilitatingFlayCount;
            uint8 stage;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();

                if (instance->GetData(TYPE_MANNOROTH_EVENT) > MANNOROTH_EVENT_ANNIHILATORS)
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY_BOW);

                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
                debilitatingFlayCount = 0;
                stage = 0;
            }

            void EnterEvadeMode()
            {
                switch (instance->GetData(TYPE_MANNOROTH_EVENT))
                {
                    case MANNOROTH_EVENT_MANNOROTH:
                    case MANNOROTH_EVENT_MANNOROTH_PHASE_2:
                        instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_FAIL);
                        break;
                    default:
                        SmoothEscortAI::EnterEvadeMode();
                        break;
                }
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TYRANDE_SAY_HE_KNOWS:
                        sCreatureTextMgr->SendChat(me, SAY_HE_KNOWS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_TYRANDE_SAY_MOTHER_MOON:
                        sCreatureTextMgr->SendChat(me, SAY_MOTHER_MOON, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_TYRANDE_BLESSING_OF_ELUNE:
                        me->SetStandState(UNIT_STAND_STATE_KNEEL);
                        me->CastSpell(me, 103917, false);
                        break;
                    case ACTION_ANNIHILATORS_DONE:
                        me->CastStop();
                        me->RemoveAllAuras();
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        break;
                    case ACTION_TO_DOOMBRINGER:
                        {
                            for (uint8 i = 0; i < 37; ++i)
                                AddWaypoint(i, TyrandeWP[i][0], TyrandeWP[i][1], TyrandeWP[i][2]);

                            events.Reset();
                            Start(true);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY_BOW);
                        }
                        break;
                    case ACTION_TYRANDE_SAY_VIAL:
                        sCreatureTextMgr->SendChat(me, SAY_VIAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_TYRANDE_SAY_DEMON_MAGIC:
                        sCreatureTextMgr->SendChat(me, SAY_DEMON_MAGIC, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_TYRANDE_SAY_ILLIDAN_1:
                        sCreatureTextMgr->SendChat(me, SAY_ILLIDAN_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_TYRANDE_SAY_ILLIDAN_2:
                        sCreatureTextMgr->SendChat(me, SAY_ILLIDAN_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_TO_SHADOWBATS:
                    case ACTION_TO_VAROTHEN:
                        {
                            if (me->IsInCombat())
                            {
                                me->DeleteThreatList();
                                me->CombatStop(true);
                            }

                            events.Reset();
                            me->SetReactState(REACT_PASSIVE);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            SetEscortPaused(false);
                        }
                        break;
                    case ACTION_ATTACK_MANNOROTH:
                        {
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->GetMotionMaster()->MoveSplinePoint(3308.306f, -5695.144f, 15.46227f, 7.5f, false, false, NULL, 1.201f, true);

                            if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                            {
                                me->SetInCombatWith(mannoroth);
                                me->AddThreat(mannoroth, 0.0f);
                            }
                        }
                        break;
                    case ACTION_ATTACK_DOOMBRINGER:
                        {
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                            if (Creature* doombringer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_DOOMBRINGER)))
                                AttackStart(doombringer);
                        }
                        break;
                    case ACTION_ATTACK_SHADOWBATS:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_MANNOROTH_EVENT_FAIL:
                        summons.DespawnAll();
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY_BOW);
                        break;
                    case ACTION_DEBILITATING_FLAY_APPLY:
                        {
                            if (!debilitatingFlayCount)
                            {
                                sCreatureTextMgr->SendChat(me, SAY_DEBILITATING_FLAY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                                me->RemoveAura(105072);
                                me->CastSpell(me, 103917, false);
                                events.CancelEvent(EVENT_LUNAR_SHOT_2);
                                events.ScheduleEvent(EVENT_EMOTE_DEBILITATING_FLAY, 2000);
                            }

                            ++debilitatingFlayCount;
                        }
                        break;
                    case ACTION_DEBILITATING_FLAY_REMOVE:
                        {
                            --debilitatingFlayCount;

                            if (!debilitatingFlayCount)
                            {
                                sCreatureTextMgr->SendChat(me, EMOTE_CAN_HOLD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                me->RemoveAura(103917);

                                switch (stage)
                                {
                                    case STAGE_NORMAL:
                                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY_BOW);
                                        me->SetStandState(UNIT_STAND_STATE_STAND);
                                        events.ScheduleEvent(EVENT_LUNAR_SHOT_3, 1000);
                                        events.ScheduleEvent(EVENT_SAY_HOLD_THEM_BACK, 2000);
                                        events.ScheduleEvent(EVENT_LUNAR_SHOT_2, 2500);
                                        break;
                                    case STAGE_BEFORE_OUT_OF_ARROWS:
                                        events.ScheduleEvent(EVENT_LUNAR_SHOT_3, 1000);
                                        events.ScheduleEvent(EVENT_MOVE_TO_OUT_OF_ARROWS, 2500);
                                        break;
                                    case STAGE_ON_OUT_OF_ARROWS:
                                        me->CastSpell(me, 105072, true);
                                        me->CastSpell((Unit*)NULL, 105075, true);
                                        break;
                                }

                                if (Creature* mannoroth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH)))
                                    if (mannoroth->IsAIEnabled())
                                        mannoroth->AI()->DoAction(ACTION_DEBILITATORS_DONE);
                            }
                        }
                        break;
                    case ACTION_OPEN_DEMONIC_PORTAL:
                        events.CancelEvent(EVENT_SUMMON_DEMONS);
                        break;
                    case ACTION_PORTAL_IS_OPENED:
                        {
                            stage = STAGE_BEFORE_OUT_OF_ARROWS;

                            if (!debilitatingFlayCount)
                                events.ScheduleEvent(EVENT_MOVE_TO_OUT_OF_ARROWS, 7000);
                        }
                        break;
                    case ACTION_INFERTO:
                        me->RemoveAllAuras();
                        stage = STAGE_BEFORE_COLLAPS;
                        events.ScheduleEvent(EVENT_COLLAPS, 5000);
                        break;
                    case ACTION_MANNOROTH_DEFEATED:
                        events.Reset();
                        me->RemoveAllAuras();
                        me->SetStandState(UNIT_STAND_STATE_KNEEL);
                        me->DeleteThreatList();
                        me->CombatStop(true);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        sCreatureTextMgr->SendChat(me, SAY_PORTAL_COLLAPSING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_MANNOROTH_EVENT_RELOAD)
                {
                    switch (data)
                    {
                        case MANNOROTH_EVENT_ANNIHILATORS:
                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            me->CastSpell(me, 103917, true);
                            break;
                        case MANNOROTH_EVENT_DOOMBRINGER:
                            {
                                for (uint8 i = 22; i < 37; ++i)
                                    AddWaypoint(i, TyrandeWP[i][0], TyrandeWP[i][1], TyrandeWP[i][2]);

                                SetEscortPaused(true);
                                Start(true);
                            }
                            break;
                        case MANNOROTH_EVENT_SHADOWBATS:
                            {
                                for (uint8 i = 29; i < 37; ++i)
                                    AddWaypoint(i, TyrandeWP[i][0], TyrandeWP[i][1], TyrandeWP[i][2]);

                                SetEscortPaused(true);
                                Start(true);
                            }
                            break;
                    }
                }
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 21:
                    case 28:
                    case 36:
                        SetEscortPaused(true);
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                summons.Despawn(summoned);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);

                if (me->IsInCombat() && summoned->GetEntry() == 55739)
                    summoned->SetInCombatWithZone();
            }

            void AttackStart(Unit* who)
            {
                if (!HasEscortState(ESCORT_STATE_COMBAT))
                {
                    AddEscortState(ESCORT_STATE_COMBAT);
                    me->StopMoving();
                    me->SetHomePosition(*me);
                }

                me->Attack(who, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 99203, false);

                switch (instance->GetData(TYPE_MANNOROTH_EVENT))
                {
                    case MANNOROTH_EVENT_DOOMBRINGER:
                    case MANNOROTH_EVENT_SHADOWBATS:
                        events.ScheduleEvent(EVENT_LUNAR_SHOT_1, 250);
                        break;
                    case MANNOROTH_EVENT_MANNOROTH:
                        events.ScheduleEvent(EVENT_SUMMON_DEMONS, 250);
                        events.ScheduleEvent(EVENT_LUNAR_SHOT_2, 20000);
                        events.ScheduleEvent(EVENT_SAY_HANDLE_THE_DEMONS, 20000);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                summons.DespawnAll();
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LUNAR_SHOT_1:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 150.0f))
                                    me->CastSpell(target, 104214, false);

                                events.ScheduleEvent(EVENT_LUNAR_SHOT_1, 2000);
                            }
                            break;
                        case EVENT_LUNAR_SHOT_2:
                            {
                                for (SummonList::iterator itr = summons.begin(); itr != summons.end();)
                                {
                                    if (Creature* demon = ObjectAccessor::GetCreature(*me, *itr))
                                    {
                                        if (me->GetExactDist2dSq(demon) < 900.f || !demon->IsFlying())
                                        {
                                            me->CastSpell(demon, 104313, false);
                                            itr = summons.erase(itr);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }

                                events.ScheduleEvent(EVENT_LUNAR_SHOT_2, urand(1000, 3000));
                            }
                            break;
                        case EVENT_SUMMON_DEMONS:
                            {
                                uint8 indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
                                std::random_shuffle(indexes, indexes + 10);

                                for (uint8 i = 0; i < urand(1, 10); ++i)
                                {
                                    if (Creature* demon = me->SummonCreature(55739, DoomguardDevastatorSP, TEMPSUMMON_DESPAWN_OUT_OF_COMBAT_OR_CORPSE_TIMED_DESPAWN, 10000))
                                    {
                                        if (demon->IsAIEnabled())
                                            demon->AI()->SetData(TYPE_DEVASTATOR_ID, indexes[i]);

                                        me->SetInCombatWith(demon);
                                        me->AddThreat(demon, std::numeric_limits<float>::max());
                                    }
                                }

                                events.ScheduleEvent(EVENT_SUMMON_DEMONS, urand(5000, 10000));
                            }
                            break;
                        case EVENT_SAY_HANDLE_THE_DEMONS:
                            sCreatureTextMgr->SendChat(me, SAY_HANDLE_THE_DEMONS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_EMOTE_DEBILITATING_FLAY:
                            sCreatureTextMgr->SendChat(me, EMOTE_DEBILITATING_FLAY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SAY_HOLD_THEM_BACK:
                            sCreatureTextMgr->SendChat(me, SAY_HOLD_THEM_BACK, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_MOVE_TO_OUT_OF_ARROWS:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            me->GetMotionMaster()->MovePointSmooth(3319.5f, -5711.17f, 16.390f);
                            events.CancelEvent(EVENT_LUNAR_SHOT_2);
                            events.ScheduleEvent(EVENT_OUT_OF_ARROWS, me->GetSplineDuration() + 250);
                            break;
                        case EVENT_OUT_OF_ARROWS:
                            sCreatureTextMgr->SendChat(me, SAY_OUT_OF_ARROWS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->SetFacingTo(0.9250245f);
                            me->CastSpell(me, 105072, false);
                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            stage = STAGE_ON_OUT_OF_ARROWS;
                            events.ScheduleEvent(EVENT_EMOTE_MOON_GODDESS, 6000);
                            break;
                        case EVENT_EMOTE_MOON_GODDESS:
                            sCreatureTextMgr->SendChat(me, EMOTE_MOON_GODDESS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_COLLAPS:
                            me->RemoveAura(105072);
                            me->CastSpell((Unit*)NULL, 105075, false);
                            stage = STAGE_ON_COLLAPS;
                            sCreatureTextMgr->SendChat(me, SAY_TOO_MANY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_EMOTE_COLLAPSES, 1500);
                            break;
                        case EVENT_EMOTE_COLLAPSES:
                            {
                                me->SetStandState(UNIT_STAND_STATE_DEAD);
                                sCreatureTextMgr->SendChat(me, EMOTE_COLLAPSES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                if (Creature* illidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_MANNOROTH_LLIDAN)))
                                    if (illidan->IsAIEnabled())
                                        illidan->AI()->DoAction(ACTION_TYRANDE_COLLAPSES);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_mannoroth_malfurion : public CreatureScript
{
    public:
        npc_mannoroth_malfurion() : CreatureScript("npc_mannoroth_malfurion") { }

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
                SAY_MANNOROTH       = 1,
                SAY_CANNOT_BREAK    = 2,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                me->CastSpell(me, 28892, false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MALFURION_SAY_MANNOROTH:
                        sCreatureTextMgr->SendChat(me, SAY_MANNOROTH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_MALFURION_SAY_CANNOT_BREAK:
                        sCreatureTextMgr->SendChat(me, SAY_CANNOT_BREAK, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_shadowbat : public CreatureScript
{
    public:
        npc_mannoroth_shadowbat() : CreatureScript("npc_mannoroth_shadowbat") { }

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

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                me->CastSpell(me, 103714, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SHADOWBAT_COMBAT_ID)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();

                    if (Creature* enemy = ObjectAccessor::GetCreature(*me, instance->GetGuidData(data == 1 ? TYPE_MANNOROTH_TYRANDE : TYPE_MANNOROTH_LLIDAN)))
                        AttackStart(enemy);

                    if (Vehicle* vehicle = me->GetVehicleKit())
                    {
                        if (Unit* passenger = vehicle->GetPassenger(0))
                        {
                            if (Creature* rider = passenger->ToCreature())
                            {
                                rider->SetReactState(REACT_AGGRESSIVE);
                                rider->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                rider->SetInCombatWithZone();
                            }
                        }
                    }
                }
            }

            void PassengerBoarded(Unit* who, int8 seatId, bool apply)
            {
                if (!apply)
                {
                    if (Creature* creature = who->ToCreature())
                    {
                        creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        creature->SetInCombatWithZone();
                    }
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() != TYPEID_UNIT || !attacker->ToCreature()->IsPet())
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 103763, me->GetGUID()), me->m_Events.CalculateTime(9000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_highguard_elite : public CreatureScript
{
    public:
        npc_mannoroth_highguard_elite() : CreatureScript("npc_mannoroth_highguard_elite") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() != TYPEID_UNIT || !attacker->ToCreature()->IsPet())
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_dreadlord_debilitator : public CreatureScript
{
    public:
        npc_mannoroth_dreadlord_debilitator() : CreatureScript("npc_mannoroth_dreadlord_debilitator") { }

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
                ACTION_DEBILITATING_FLAY    = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, 104468, false);
                me->setActive(true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DEBILITATING_FLAY), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DEBILITATING_FLAY)
                {
                    me->CastSpell((Unit*)NULL, 104678, false);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
            }
        };
};

class npc_mannoroth_doomguard_annihilator : public CreatureScript
{
    public:
        npc_mannoroth_doomguard_annihilator() : CreatureScript("npc_mannoroth_doomguard_annihilator") { }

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

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                ASSERT(instance);
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
               me->GetMotionMaster()->MoveRandom(10.f);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() != TYPEID_UNIT || !attacker->ToCreature()->IsPet())
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
                }
            }

            void EnterCombat(Unit* who)
            {
                if (instance->GetData(TYPE_DOOMGUARD_ANNIHILATOR) == NOT_STARTED)
                {
                    instance->SetData(TYPE_DOOMGUARD_ANNIHILATOR, IN_PROGRESS);
                    instance->SetGuidData(TYPE_DOOMGUARD_ANNIHILATOR_ATTACKER, who->GetGUID());
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SetData(TYPE_DOOMGUARD_ANNIHILATOR, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class at_mannoroth_intro_trigger : public AreaTriggerScript
{
    public:
        at_mannoroth_intro_trigger() : AreaTriggerScript("at_mannoroth_intro_trigger") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (player->IsGameMaster())
                return false;

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_MANNOROTH_EVENT) == MANNOROTH_EVENT_NOT_STARTED)
                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_INTRO);

            return true;
        }
};

class npc_mannoroth_abyssal_doombringer : public CreatureScript
{
    public:
        npc_mannoroth_abyssal_doombringer() : CreatureScript("npc_mannoroth_abyssal_doombringer") { }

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
                EVENT_ABYSSAL_FLAMES    = 1,
            };

            EventMap events;
            ObjectGuid bunnyGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_DEFENSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);

                if (Creature* bunny = me->SummonCreature(55091, 3261.205f, -5729.215f, 18.3052f))
                {
                    bunnyGUID = bunny->GetGUID();
                    me->CastSpell(bunny, 105218, false);
                }
            }

            void Reset()
            {
                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                    me->CastSpell(bunny, 105218, false);

                events.Reset();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_MANNOROTH_EVENT_FAIL)
                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                        bunny->DespawnOrUnsummon();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ABYSSAL_FLAMES, urand(2500, 5000));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() != TYPEID_UNIT || !attacker->ToCreature()->IsPet())
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                    bunny->DespawnOrUnsummon();

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_SHADOWBATS);

                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ABYSSAL_FLAMES)
                {
                    me->CastSpell((Unit*)NULL, 103992, false);
                    events.ScheduleEvent(EVENT_ABYSSAL_FLAMES, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_varothens_magical_blade : public CreatureScript
{
    public:
        npc_mannoroth_varothens_magical_blade() : CreatureScript("npc_mannoroth_varothens_magical_blade") { }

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
                SAY_FALL    = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->CastSpell(me, 104819, false);
                sCreatureTextMgr->SendChat(me, SAY_FALL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
            }

            void OnSpellClick(Unit* player, bool& /*result*/)
            {
                me->RemoveAllAuras();
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->DespawnOrUnsummon(2000);
            }
        };
};

const float DevastatorWP[10][5][3] =
{
    {
        { 3357.474f, -5547.452f, 24.29367f },
        { 3313.903f, -5614.545f, 24.29367f },
        { 3303.010f, -5631.319f, 24.29367f },
        { 3279.000f, -5682.336f, 15.31894f },
        { 3279.000f, -5682.336f, 14.48349f },
    },
    {
        { 3368.940f, -5553.808f, 24.29367f },
        { 3335.131f, -5626.312f, 24.29367f },
        { 3326.678f, -5644.438f, 24.29367f },
        { 3317.091f, -5689.652f, 16.03567f },
        { 3317.091f, -5689.652f, 14.43956f },
    },
    {
        { 3374.035f, -5542.883f, 47.44930f },
        { 3340.225f, -5615.387f, 47.44930f },
        { 3331.773f, -5633.513f, 47.44930f },
        { 3318.348f, -5697.379f, 18.37994f },
        { 3318.348f, -5697.379f, 15.62094f },
    },
    {
        { 3364.538f, -5551.612f, 24.29367f },
        { 3326.908f, -5622.248f, 24.29367f },
        { 3317.590f, -5639.907f, 24.29367f },
        { 3302.158f, -5687.079f, 15.95357f },
        { 3302.158f, -5687.079f, 14.58357f },
    },
    {
        { 3367.696f, -5539.583f, 47.44930f },
        { 3327.696f, -5608.865f, 47.44930f },
        { 3317.696f, -5626.186f, 47.44930f },
        { 3294.333f, -5692.125f, 17.83296f },
        { 3294.333f, -5692.125f, 15.21835f },
    },
    {
        { 3364.039f, -5537.342f, 47.44930f },
        { 3320.468f, -5604.436f, 47.44930f },
        { 3309.575f, -5621.209f, 47.44930f },
        { 3282.053f, -5690.539f, 17.56600f },
        { 3282.053f, -5690.539f, 14.96298f },
    },
    {
        { 3371.937f, -5555.142f, 24.29367f },
        { 3340.678f, -5628.782f, 24.29367f },
        { 3332.864f, -5647.192f, 24.29367f },
        { 3328.057f, -5697.724f, 16.05773f },
        { 3328.057f, -5697.724f, 13.69173f },
    },
    {
        { 3376.647f, -5544.046f, 47.44930f },
        { 3345.388f, -5617.687f, 47.44930f },
        { 3337.573f, -5636.097f, 47.44930f },
        { 3332.752f, -5704.702f, 18.07463f },
        { 3332.752f, -5704.720f, 15.32363f },
    },
    {
        { 3370.197f, -5540.969f, 47.44930f },
        { 3332.639f, -5611.605f, 47.44930f },
        { 3323.250f, -5629.264f, 47.44930f },
        { 3302.829f, -5695.563f, 17.70306f },
        { 3302.829f, -5695.563f, 15.38756f },
    },
    {
        { 3361.669f, -5550.022f, 24.29367f },
        { 3321.669f, -5619.305f, 24.29367f },
        { 3311.669f, -5636.625f, 24.29367f },
        { 3287.510f, -5687.536f, 15.84707f },
        { 3287.510f, -5687.536f, 14.11728f },
    },
};

class npc_mannoroth_doomguard_devastator : public CreatureScript
{
    public:
        npc_mannoroth_doomguard_devastator() : CreatureScript("npc_mannoroth_doomguard_devastator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , devastatorId(0)
            { }

            enum
            {
                ACTION_ON_GROUND    = 1,
                ACTION_START_FIGHT  = 2,
            };

            uint8 devastatorId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
                me->SetWalk(false);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->CastSpell(me, 104468, false);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 64481, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_DEVASTATOR_ID)
                {
                    devastatorId = data;

                    for (uint8 i = 0; i < 4; ++i)
                        AddWaypoint(i, DevastatorWP[devastatorId][i][0], DevastatorWP[devastatorId][i][1], DevastatorWP[devastatorId][i][2]);

                    Start(true);
                }
            }

            void FinishEscort()
            {
                Movement::MoveSplineInit init(me);
                init.MoveTo(DevastatorWP[devastatorId][4][0], DevastatorWP[devastatorId][4][1], DevastatorWP[devastatorId][4][2], false);
                init.SetAnimation(Movement::FlyToGround);
                init.SetSmooth();
                init.SetWalk(false);
                init.SetFly();
                init.SetVelocity(2.5f);
                init.Launch();

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ON_GROUND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->SendSetPlayHoverAnim(false);
                        me->SendMovementSetSplineAnim(Movement::ToGround);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_START_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_nether_portal_demon : public CreatureScript
{
    public:
        npc_mannoroth_nether_portal_demon() : CreatureScript("npc_mannoroth_nether_portal_demon") { }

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
                me->CastSpell(me, 104468, false);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                me->CastSpell(me, 64481, false);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_infernal : public CreatureScript
{
    public:
        npc_mannoroth_infernal() : CreatureScript("npc_mannoroth_infernal") { }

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
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 64481, false);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mannoroth_fel_flames : public CreatureScript
{
    public:
        npc_mannoroth_fel_flames() : CreatureScript("npc_mannoroth_fel_flames") { }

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
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 103892, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void Reset()
            {
                me->CastSpell(me, 103892, false);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }
        };
};

class npc_mannoroth_portal_to_the_twisting_nether : public CreatureScript
{
    public:
        npc_mannoroth_portal_to_the_twisting_nether() : CreatureScript("npc_mannoroth_portal_to_the_twisting_nether") { }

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
                EVENT_DEMON_PORTAL_COSMETIC = 1,
                EVENT_PORTAL_PULL           = 2,
                EVENT_PORTAL_PULL_VISUAL    = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                events.ScheduleEvent(EVENT_DEMON_PORTAL_COSMETIC, 0);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_MANNOROTH_EVENT && data == MANNOROTH_EVENT_DONE)
                {
                    me->CastSpell(me, 105239, false);
                    me->CastSpell((Unit*)NULL, 105430, false);
                    events.ScheduleEvent(EVENT_PORTAL_PULL, 2000);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEMON_PORTAL_COSMETIC:
                            me->CastSpell(me, 102918, false);
                            events.ScheduleEvent(EVENT_DEMON_PORTAL_COSMETIC, urand(12000, 24000));
                            break;
                        case EVENT_PORTAL_PULL:
                            me->CastSpell(me, 105386, false);
                            events.ScheduleEvent(EVENT_PORTAL_PULL_VISUAL, 2000);
                            break;
                        case EVENT_PORTAL_PULL_VISUAL:
                            me->CastSpell((Unit*)NULL, 105531, false);
                            break;
                    }
                }
            }
        };
};

class spell_mannoroth_varothens_magical_blade : public SpellScriptLoader
{
    public:
        spell_mannoroth_varothens_magical_blade() : SpellScriptLoader("spell_mannoroth_varothens_magical_blade") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    if (target->GetVehicleKit())
                        target->RemoveVehicleKit();

                    if (!target->CreateVehicleKit(1811, 0))
                        return;

                    WorldPacket data(SMSG_PLAYER_VEHICLE_DATA, target->GetPackGUID().size() + 4);
                    data.appendPackGUID(target->GetGUID());
                    data << uint32(1811);
                    target->SendMessageToSet(&data, true);

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_MAGICAL_BLADE);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_mannoroth_debilitating_flay : public SpellScriptLoader
{
    public:
        spell_mannoroth_debilitating_flay() : SpellScriptLoader("spell_mannoroth_debilitating_flay") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DEBILITATING_FLAY_APPLY);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DEBILITATING_FLAY_REMOVE);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_mannoroth_blessing_of_elune_proc : public SpellScriptLoader
{
    public:
        spell_mannoroth_blessing_of_elune_proc() : SpellScriptLoader("spell_mannoroth_blessing_of_elune_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                if (Unit* target = eventInfo.GetActionTarget())
                {
                    switch (target->GetEntry())
                    {
                        case 55739:
                        case 55519:
                            return true;
                        default:
                            return false;
                    }
                }

                return false;
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_mannoroth_portal_pull_height_correction : public SpellScriptLoader
{
    public:
        spell_mannoroth_portal_pull_height_correction() : SpellScriptLoader("spell_mannoroth_portal_pull_height_correction") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                const_cast<WorldLocation*>(GetExplTargetDest())->SetPositionZ(18.05609f);
                GetHitDest()->SetPositionZ(18.05609f);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_mannoroth_portal_pull_selector : public SpellScriptLoader
{
    public:
        spell_mannoroth_portal_pull_selector() : SpellScriptLoader("spell_mannoroth_portal_pull_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_DONT_REPORT);
                    return;
                }

                if (targets.size() > 3)
                    Trinity::Containers::RandomResizeList(targets, 3);

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (Creature* creature = target->ToCreature())
                        creature->SetReactState(REACT_PASSIVE);
            }

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (Creature* creature = target->ToCreature())
                        creature->SetReactState(REACT_AGGRESSIVE);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_mannoroth_portal_pull_despawn : public SpellScriptLoader
{
    public:
        spell_mannoroth_portal_pull_despawn() : SpellScriptLoader("spell_mannoroth_portal_pull_despawn") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    uint8 const tickId = aurEff->GetTickNumber();

                    switch (tickId)
                    {
                        case 1:
                            target->SetDisplayId(11686);
                            target->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            break;
                        case 2:
                            {
                                if (Creature* creature = target->ToCreature())
                                    creature->DespawnOrUnsummon();
                            }
                            break;
                    }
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

class achievement_mannoroth_thats_not_canon : public AchievementCriteriaScript
{
    public:
        achievement_mannoroth_thats_not_canon() : AchievementCriteriaScript("achievement_mannoroth_thats_not_canon") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* mannoroth = ObjectAccessor::GetCreature(*player, instance->GetGuidData(TYPE_MANNOROTH)))
                    if (mannoroth->IsAIEnabled())
                        return bool(mannoroth->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_mannoroth()
{
    new boss_mannoroth();
    new boss_mannoroth_captain_varothen();
    new npc_mannoroth_illidan();
    new npc_mannoroth_tyrande();
    new npc_mannoroth_malfurion();
    new npc_mannoroth_shadowbat();
    new npc_mannoroth_highguard_elite();
    new npc_mannoroth_dreadlord_debilitator();
    new npc_mannoroth_doomguard_annihilator();
    new npc_mannoroth_abyssal_doombringer();
    new npc_mannoroth_varothens_magical_blade();
    new npc_mannoroth_doomguard_devastator();
    new npc_mannoroth_nether_portal_demon();
    new npc_mannoroth_infernal();
    new npc_mannoroth_fel_flames();
    new npc_mannoroth_portal_to_the_twisting_nether();

    new at_mannoroth_intro_trigger();

    new achievement_mannoroth_thats_not_canon();

    new spell_mannoroth_varothens_magical_blade();
    new spell_mannoroth_debilitating_flay();
    new spell_mannoroth_blessing_of_elune_proc();
    new spell_mannoroth_portal_pull_height_correction();
    new spell_mannoroth_portal_pull_selector();
    new spell_mannoroth_portal_pull_despawn();
}

#include "ObjectVisitors.hpp"

const Position outlawSP[4] =
{
    { -7735.246f, -1505.339f, 132.286f, 4.448f },
    { -7732.266f, -1507.803f, 132.837f, 4.564f },
    { -7729.293f, -1508.906f, 132.837f, 4.574f },
    { -7723.309f, -1510.964f, 133.185f, 4.405f }
};

const Position shamanSP[2] =
{
    { -7731.587f, -1502.534f, 132.836f, 4.322f },
    { -7721.930f, -1505.780f, 132.874f, 4.322f }
};

const Position weedMovePos = { -7717.305f, -1515.78f, 134.295f };

enum
{
    ACTION_DANNIS_ACID_KICKED_IN        = -1,
    ACTION_RESET_STANNIS                = -2
};

const Position waterSP = { -7707.0131f, -1548.243f, 133.0754f, 2.7474f };

class npc_holidays_2017_the_grinch : public CreatureScript
{
public:
    npc_holidays_2017_the_grinch() : CreatureScript("npc_holidays_2017_the_grinch") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), phase(PHASE_1), summons(me) { }

        enum
        {
            SAY_INTRO_WHATS_GOING_ON        = 0,
            SAY_INTRO_BRATS,
            SAY_INTRO_TAKE_A_CHILL_PILL,
            SAY_AGGRO,
            SAY_TREMBLE,
            SAY_WHATS_THE_MATTER,
            SAY_ACID_KICKS_IN,
            SAY_STUN_ZONE,
            SAY_FILET,
            SAY_THROW_ACID_BOTTLE,
            SAY_STONED,
            SAY_STONED_YOUR_MOTHER,
            SAT_STONED_LOOK_AT_YOURSELF,
            SAY_STONED_PITY,
            SAY_STONED_FEEL_HUNGRY,

            SAY_SLAY,
            SAY_DEATH,
            SAY_WIPE,
            SAY_PHASE_4,
            
            EMOTE_ROFL,
            EMOTE_FART,
            EMOTE_MOON,
            EMOTE_ROLLEYES,
            EMOTE_PITY,
            EMOTE_BURP,

            PHASE_1                         = 0,
            PHASE_2,
            PHASE_3,
            PHASE_4,
            PHASE_MAX,

            EVENT_ACID_SPRAY                = 1,
            EVENT_PRISMATIC_SHIELD,
            EVENT_THROW_ACID_BOTTLE,
            EVENT_SUMMON_ADDS,
            EVENT_FILET,
            EVENT_ACID_BREATH,
            EVENT_ACID_BREATH_CAST,
            EVENT_ROTATE,
            EVENT_SUPPRESSION,
            EVENT_STONED,
            EVENT_RESUME_PHASE_2,
            EVENT_MORTAL_CLEAVE,
            EVENT_LITTLE_RED_RIDING_HOOD,
            EVENT_MINOR_TREMOR,
            EVENT_PLANT_WEED,
            EVENT_MOVE_TO_WEED,
            EVENT_EAT,
            EVENT_HEAL,
            EVENT_START_PHASE_4,
            EVENT_ACID_KICK_IN,
            EVENT_CRAZED_RAGE,
            EVENT_HOLY_BOLT_VOLLEY,
            EVENT_TALK_CD,

            // Phase 1
            SPELL_PRISMATIC_SHIELD          = 38905,
            SPELL_ACID_SPRAY                = 38163,
            SPELL_THROW_ACID_BOTTLE         = 39154,
            SPELL_SPOROPHYTE_CLOUD          = 32080,
            SPELL_NOXIOUS_CLOUD             = 21070,

            // Phase 2
            SPELL_FILET                     = 32378,
            SPELL_ACID_BREATH               = 12891,
            SPELL_SUPPRESSION_AURA          = 22247,
            SPELL_STONED                    = 33652,

            // Phase 3
            SPELL_STUN_ZONE                 = 40775,
            SPELL_MORTAL_CLEAVE             = 38572,
            SPELL_CORRUPT_DEVOTION_AURA     = 38603,
            SPELL_LITTLE_RED_RIDING_HOOD    = 30768,
            SPELL_MINOR_TREMOR              = 10455,

            // Phase 4
            SPELL_HOLYFORM                  = 46565,
            SPELL_DAMAGE_REDUCTION_MAGIC    = 38860,
            SPELL_CRAZED_RAGE               = 44806,
            SPELL_HOLY_BOLT_VOLLEY          = 38838,

            // Death
            SPELL_WINTER_WONDERVOLT         = 26275,
            SPELL_SONGFLOWER_SERENADE       = 15366,
            SPELL_SUMMER_FLOWER_SHOWER      = 45417,

            SPELL_SMOKE_AURA_VISUAL         = 12898,

            NPC_BILGEWATER_OUTLAW           = 230012,
            NPC_BILGEWATER_SHAMAN           = 230013,
            NPC_LEAFLING                    = 230014,
            NPC_GRINCH_TRIGGER              = 230009,
            NPC_WEED                        = 230010,
            NPC_STANNIS                     = 230011,

            GO_WEED_SACK                    = 260010,
            GO_WATER                        = 260014
        };

        void InitializeAI() override
        {
            me->setPowerType(POWER_MANA);
            me->SetMaxPower(POWER_MANA, 10000000);
            me->SetPower(POWER_MANA, 10000000);
        }

        void Reset() override
        {
            if (GameObject* water = me->FindNearestGameObject(GO_WATER, 200.0f))
                water->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

            if (Creature* stannis = me->FindNearestCreature(NPC_STANNIS, 200.0f))
                stannis->AI()->DoAction(ACTION_RESET_STANNIS);

            Talk(SAY_WIPE);
            events.Reset();
            phase = PHASE_1;
            me->SetReactState(REACT_AGGRESSIVE);
            summons.DespawnAll();
            me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
            me->setPowerType(POWER_MANA);
            me->SetMaxPower(POWER_MANA, 10000000);
            me->SetPower(POWER_MANA, 10000000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 2.0f);
            me->SetFloatValue(UNIT_FIELD_COMBATREACH, DEFAULT_COMBAT_REACH + 1.0f);
            Talk(SAY_AGGRO);
            SchedulePhase();
            me->m_Events.AddEvent(new CombatPulseEvent(me), me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
        }

        void SchedulePhase()
        {
            switch (phase)
            {
                case PHASE_1:
                    me->AddAura(SPELL_PRISMATIC_SHIELD, me);
                    events.ScheduleEvent(EVENT_ACID_SPRAY, 3000);
                    events.ScheduleEvent(EVENT_PRISMATIC_SHIELD, 2000);
                    events.ScheduleEvent(EVENT_THROW_ACID_BOTTLE, 6000);
                    events.ScheduleEvent(EVENT_SUMMON_ADDS, 12000);
                    break;
                case PHASE_2:
                    if (GameObject* water = me->FindNearestGameObject(GO_WATER, 200.0f))
                    {
                        if (Creature* trigger = me->SummonCreature(NPC_GRINCH_TRIGGER, waterSP))
                            trigger->CastSpell(trigger, SPELL_SMOKE_AURA_VISUAL, true);

                        water->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }

                    me->RemoveAurasDueToSpell(SPELL_PRISMATIC_SHIELD);
                    events.ScheduleEvent(EVENT_FILET, 500);
                    events.ScheduleEvent(EVENT_ACID_BREATH, 10000);
                    events.ScheduleEvent(EVENT_STONED, 50000);
                    break;
                case PHASE_3:
                    if (GameObject* water = me->FindNearestGameObject(GO_WATER, 200.0f))
                        water->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                    summons.DespawnEntry(NPC_GRINCH_TRIGGER);
                    Talk(EMOTE_FART);
                    Talk(SAY_STUN_ZONE);
                    DoCastAOE(SPELL_STUN_ZONE, true);
                    DoCastAOE(SPELL_CORRUPT_DEVOTION_AURA, true);
                    events.ScheduleEvent(EVENT_MORTAL_CLEAVE, 2000);
                    events.ScheduleEvent(EVENT_LITTLE_RED_RIDING_HOOD, 12500);
                    events.ScheduleEvent(EVENT_MINOR_TREMOR, 27000);
                    events.ScheduleEvent(EVENT_PLANT_WEED, 7500);
                    break;
                case PHASE_4:
                    me->RemoveAurasDueToSpell(SPELL_STUN_ZONE);
                    me->RemoveOwnedAura(SPELL_CORRUPT_DEVOTION_AURA);
                    events.ScheduleEvent(EVENT_MOVE_TO_WEED, 0);
                    break;
                default:
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_ACID_SPRAY:
                        DoCastVictim(SPELL_ACID_SPRAY);
                        events.ScheduleEvent(EVENT_ACID_SPRAY, 5000);
                        break;
                    case EVENT_PRISMATIC_SHIELD:
                        if (!me->HasAura(SPELL_PRISMATIC_SHIELD))
                            me->AddAura(SPELL_PRISMATIC_SHIELD, me);
                        events.ScheduleEvent(EVENT_PRISMATIC_SHIELD, 2000);
                        break;
                    case EVENT_THROW_ACID_BOTTLE:
                        ThrowAcidBottles();
                        events.ScheduleEvent(EVENT_THROW_ACID_BOTTLE, 8000);
                        break;
                    case EVENT_SUMMON_ADDS:
                        SummonAdds();
                        events.ScheduleEvent(EVENT_SUMMON_ADDS, 35000);
                        break;
                    case EVENT_FILET:
                        Talk(SAY_FILET);
                        me->CastCustomSpell(SPELL_FILET, SPELLVALUE_BASE_POINT0, 100, me->GetVictim());
                        events.ScheduleEvent(EVENT_FILET, 6000);
                        break;
                    case EVENT_ACID_BREATH:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        {
                            Talk(EMOTE_BURP);
                            me->GetMotionMaster()->Clear();
                            me->StopMoving();
                            me->SetReactState(REACT_PASSIVE);
                            me->CastStop();
                            me->AttackStop();
                            me->SetFacingTo(me->GetAngle(target));
                        }

                        events.ScheduleEvent(EVENT_ACID_BREATH_CAST, 1000);
                        events.ScheduleEvent(EVENT_ROTATE, 3000);
                        events.ScheduleEvent(EVENT_ACID_BREATH, 11000);
                        break;
                    case EVENT_ACID_BREATH_CAST:
                        me->CastCustomSpell(SPELL_ACID_BREATH, SPELLVALUE_RADIUS_MOD, 4 * 10000, me);
                        events.ScheduleEvent(EVENT_SUPPRESSION, 3000);
                        break;
                    case EVENT_ROTATE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        AttackStart(me->GetVictim());
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                        break;
                    case EVENT_SUPPRESSION:
                        CastSuppressionOnStacked();
                        break;
                    case EVENT_STONED:
                        events.Reset();
                        DoCastStonedOnPlayers();
                        me->GetMotionMaster()->Clear();
                        me->StopMoving();
                        me->SetReactState(REACT_PASSIVE);
                        me->CastStop();
                        me->AttackStop();
                        me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_STONED, me->GetGUID()), me->m_Events.CalculateTime(1000));
                        me->m_Events.AddEvent(new DelayEventTalkTo(me, EMOTE_ROFL, me->GetGUID()), me->m_Events.CalculateTime(2000));
                        
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        {
                            me->m_Events.AddEvent(new DelayEventSetFacingTo(me, me->GetAngle(target)), me->m_Events.CalculateTime(4500));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_STONED_YOUR_MOTHER, target->GetGUID()), me->m_Events.CalculateTime(5000));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, EMOTE_MOON, target->GetGUID()), me->m_Events.CalculateTime(6000));
                        }

                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        {
                            me->m_Events.AddEvent(new DelayEventSetFacingTo(me, me->GetAngle(target)), me->m_Events.CalculateTime(7500));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAT_STONED_LOOK_AT_YOURSELF, target->GetGUID()), me->m_Events.CalculateTime(8000));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, EMOTE_ROLLEYES, target->GetGUID()), me->m_Events.CalculateTime(8500));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_STONED_PITY, target->GetGUID()), me->m_Events.CalculateTime(10000));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, EMOTE_PITY, target->GetGUID()), me->m_Events.CalculateTime(10500));
                        }

                        events.ScheduleEvent(EVENT_RESUME_PHASE_2, 12000);
                        break;
                    case EVENT_RESUME_PHASE_2:
                        me->SetReactState(REACT_AGGRESSIVE);
                        AttackStart(me->GetVictim());
                        SchedulePhase();
                        break;
                    case EVENT_MORTAL_CLEAVE:
                        DoCastVictim(SPELL_MORTAL_CLEAVE);
                        events.ScheduleEvent(EVENT_MORTAL_CLEAVE, 10000);
                        break;
                    case EVENT_LITTLE_RED_RIDING_HOOD:
                        Talk(SAY_WHATS_THE_MATTER);
                        DoCastVictim(SPELL_LITTLE_RED_RIDING_HOOD);
                        me->m_Events.AddEvent(new DelayEventRemoveAura(me, 30755), me->m_Events.CalculateTime(100));
                        events.ScheduleEvent(EVENT_LITTLE_RED_RIDING_HOOD, 20000);
                        break;
                    case EVENT_MINOR_TREMOR:
                        Talk(SAY_TREMBLE);
                        DoCastAOE(SPELL_MINOR_TREMOR);
                        events.ScheduleEvent(EVENT_MINOR_TREMOR, 20000);
                        break;
                    case EVENT_PLANT_WEED:
                        PlantWeed();
                        events.ScheduleEvent(EVENT_PLANT_WEED, 12000);
                        break;
                    case EVENT_MOVE_TO_WEED:
                        events.Reset();
                        Talk(SAY_PHASE_4);
                        me->GetMotionMaster()->Clear();
                        me->StopMovingAndDisableMovementGenerators();
                        me->SetReactState(REACT_PASSIVE);
                        me->CastStop();
                        me->AttackStop();
                        MoveToWeed();
                        break;
                    case EVENT_EAT:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_EAT);
                        events.ScheduleEvent(EVENT_HEAL, 1000);
                        break;
                    case EVENT_HEAL:
                        DoCastAOE(SPELL_HOLYFORM, true);
                        DoCastAOE(SPELL_DAMAGE_REDUCTION_MAGIC, true);
                        events.ScheduleEvent(EVENT_START_PHASE_4, 3000);
                        me->ModifyHealth(me->GetMaxHealth() * 0.05);
                        break;
                    case EVENT_START_PHASE_4:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                        events.ScheduleEvent(EVENT_ACID_KICK_IN, 3000);
                        events.ScheduleEvent(EVENT_CRAZED_RAGE, 6000);
                        events.ScheduleEvent(EVENT_HOLY_BOLT_VOLLEY, 8500);
                        events.ScheduleEvent(EVENT_MOVE_TO_WEED, 60000);
                        break;
                    case EVENT_ACID_KICK_IN:
                        Talk(SAY_ACID_KICKS_IN);

                        if (Creature* stannis = me->FindNearestCreature(NPC_STANNIS, 200.0f))
                        {
                            stannis->SetStandState(UNIT_STAND_STATE_STAND);
                            stannis->SetFacingToObject(me);

                            if (stannis->IsAIEnabled())
                                stannis->AI()->DoAction(ACTION_DANNIS_ACID_KICKED_IN);
                        }
                        break;
                    case EVENT_CRAZED_RAGE:
                        DoCastAOE(SPELL_CRAZED_RAGE, true);
                        events.ScheduleEvent(EVENT_CRAZED_RAGE, 12000);
                        me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 2.0f);
                        me->SetFloatValue(UNIT_FIELD_COMBATREACH, DEFAULT_COMBAT_REACH + 1.0f);
                        break;
                    case EVENT_HOLY_BOLT_VOLLEY:
                        me->CastSpell(me, SPELL_HOLY_BOLT_VOLLEY);
                        events.ScheduleEvent(EVENT_HOLY_BOLT_VOLLEY, 20000);
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void SpellHitTarget(Unit* target, const SpellInfo* spell) override
        {
            switch (spell->Id)
            {
                case SPELL_THROW_ACID_BOTTLE:
                    SummonNoxiousCloudTrigger(target);
                    break;
                case SPELL_FILET:
                    KnockBackPlayer(target);
                    break;
            }
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellInfo const* spellInfo, uint32* logDamage) override
        {
            if (phase >= PHASE_4)
                return;

            uint32 pctForPhase[PHASE_MAX] = { 75, 45, 15, 0 };

            if (me->HealthBelowPctDamaged(pctForPhase[phase], damage))
            {
                phase++;
                events.Reset();
                SchedulePhase();
            }
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellInfo const* spell, uint32* logDamage) override
        {
            if (spell)
            {
                switch (spell->Id)
                {
                    case SPELL_PRISMATIC_SHIELD:
                        damage = 800;
                        *logDamage = 800;
                        break;
                    case SPELL_ACID_SPRAY:
                    {
                        uint32 dam = urand(50000, 52000);
                        damage = dam;
                        *logDamage = dam;
                        break;
                    }
                    case SPELL_ACID_BREATH:
                        if (type == DOT)
                        {
                            uint32 stack = 1;
                            if (Aura* aura = victim->GetAura(SPELL_ACID_BREATH, me->GetGUID()))
                                stack = aura->GetStackAmount();
                            uint32 dam = urand(50000, 62000) * stack;
                            damage = dam;
                            *logDamage = dam;
                        }
                        break;
                    case SPELL_MINOR_TREMOR:
                        damage = 77000;
                        *logDamage = 77000;
                        break;
                    case SPELL_HOLY_BOLT_VOLLEY:
                    {
                        uint32 dam = urand(72000, 96000);
                        damage = dam;
                        *logDamage = dam;
                        break;
                    }
                }
            }
        }

        void SummonNoxiousCloudTrigger(Unit* target)
        {
            if (Creature* trigger = me->SummonCreature(NPC_GRINCH_TRIGGER, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 30000))
            {
                trigger->CastSpell(target, SPELL_SPOROPHYTE_CLOUD);
                trigger->CastSpell(trigger, SPELL_NOXIOUS_CLOUD, true);
                trigger->m_Events.AddEvent(new DelayEventCastSpell(trigger, SPELL_NOXIOUS_CLOUD, trigger->GetGUID()), trigger->m_Events.CalculateTime(10000));
                trigger->m_Events.AddEvent(new DelayEventCastSpell(trigger, SPELL_NOXIOUS_CLOUD, trigger->GetGUID()), trigger->m_Events.CalculateTime(20000));
            }
        }

        void KnockBackPlayer(Unit* target)
        {
            if (Player* player = target->ToPlayer())
            {
                Position source = player->GetRandomNearPosition(5.0f);
                player->KnockbackFrom(source.GetPositionX(), source.GetPositionY(), 15.0f, 10.0f);
            }
        }

        void Stoned(Unit* target)
        {
            target->CastSpell(target, SPELL_STONED, true);

            if (Aura* aura = target->GetAura(SPELL_STONED))
            {
                aura->SetMaxDuration(10000);
                aura->SetDuration(10000);
            }
        }

        void PlantWeed()
        {
            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, 0, -10.0f);
            if (!target)
                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true);

            if (target)
            {
                Position pos = target->GetNearPosition(10.0f, frand(0.0f, 6.28f));
                me->SetFacingTo(me->GetAngle(&pos));
                me->SendPlaySpellVisualKit(172, 0);

                if (Creature* weed = me->SummonCreature(NPC_WEED, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                    weed->CombatStartWithThreat(target, 1000000.0f);
            }
        }

        void MoveToWeed()
        {
            me->GetMotionMaster()->MoveSplinePoint(weedMovePos, 0.0f, false);
            events.ScheduleEvent(EVENT_HEAL, me->GetSplineDuration() + 300);
        }

        void SummonAdds()
        {
            for (uint8 i = 0; i < 4; i++)
            {
                if (Creature* outlaw = me->SummonCreature(NPC_BILGEWATER_OUTLAW, outlawSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000))
                {
                    if (outlaw->IsAIEnabled())
                        outlaw->AI()->DoZoneInCombat();
                }
            }

            for (uint8 i = 0; i < 2; i++)
            {
                if (Creature* shaman = me->SummonCreature(NPC_BILGEWATER_SHAMAN, shamanSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000))
                {
                    if (shaman->IsAIEnabled())
                        shaman->AI()->DoZoneInCombat();
                }
            }
        }

        void DoCastStonedOnPlayers()
        {
            auto const &players = me->GetMap()->GetPlayers();

            for (auto itr = players.begin(); itr != players.end(); ++itr)
            {
                if (Player* player = itr->GetSource())
                {
                    if (!player->IsGameMaster())
                        Stoned(player);
                }
            }
        }

        void CastSuppressionOnStacked()
        {
            auto const &players = me->GetMap()->GetPlayers();

            std::list<Position> positions;

            for (auto itr = players.begin(); itr != players.end(); ++itr)
            {
                std::list<Player*> stacked;

                if (Player* player = itr->GetSource())
                {
                    if (!player->IsAlive() || player->IsGameMaster())
                        continue;

                    stacked.push_back(player);

                    for (auto itr2 = players.begin(); itr2 != players.end(); ++itr2)
                    {
                        if (Player* player2 = itr2->GetSource())
                        {
                            if (!player2->IsAlive() || player2->IsGameMaster())
                                continue;

                            if (player2 != player && player2->IsWithinDist(player, 5.0f))
                                stacked.push_back(player2);
                        }
                    }

                    if (stacked.size() > 2)
                    {
                        float x = 0.0f, y = 0.0f, z = 0.0f;

                        for (Player* p : stacked)
                        {
                            x += p->GetPositionX();
                            y += p->GetPositionY();
                            z += p->GetPositionZ();
                        }

                        x /= stacked.size();
                        y /= stacked.size();
                        z /= stacked.size();

                        Position pos = Position(x, y, z);

                        bool foundNear = false;

                        for (auto itr = positions.begin(); itr != positions.end(); ++itr)
                        {
                            if ((*itr).GetExactDist(&pos) < 5.0f)
                            {
                                (*itr).m_positionX = ((*itr).m_positionX + x) / 2.0f;
                                (*itr).m_positionY = ((*itr).m_positionY + y) / 2.0f;
                                (*itr).m_positionZ = ((*itr).m_positionZ + z) / 2.0f;
                                foundNear = true;
                                break;
                            }
                        }

                        if (!foundNear)
                            positions.push_back(pos);
                    }
                }
            }

            for (Position pos : positions)
            {
                if (Creature* trigger = me->SummonCreature(NPC_GRINCH_TRIGGER, pos, TEMPSUMMON_TIMED_DESPAWN, 6000))
                    trigger->CastSpell(trigger, SPELL_SUPPRESSION_AURA, true);
            }
        }

        void ThrowAcidBottles()
        {
            Talk(SAY_THROW_ACID_BOTTLE);
            std::list<Unit*> targets;
            SelectTargetList(targets, 3, SELECT_TARGET_RANDOM, 100.0f, true, 0, -5.0f);
            for (Unit* target : targets)
                DoCast(target, SPELL_THROW_ACID_BOTTLE, true);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            auto const &players = me->GetMap()->GetPlayers();

            for (auto itr = players.begin(); itr != players.end(); ++itr)
            {
                if (Player* player = itr->GetSource())
                {
                    player->CastSpell(player, SPELL_WINTER_WONDERVOLT, true);
                    player->CastSpell(player, SPELL_SONGFLOWER_SERENADE, true);
                    player->CastSpell(player, SPELL_SUMMER_FLOWER_SHOWER, true);
                }
            }

            if (GameObject* water = me->FindNearestGameObject(GO_WATER, 200.0f))
                water->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

            if (InstanceScript* instance = me->GetInstanceScript())
            {
                instance->SetBossState(8, DONE);
                instance->SaveToDB();
            }

            events.Reset();
            summons.DespawnAll();
            me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
        }

        void KilledUnit(Unit* unit) override
        {
            if (events.GetNextEventTime(EVENT_TALK_CD) == 0)
            {
                events.ScheduleEvent(EVENT_TALK_CD, 5000);
                Talk(SAY_SLAY, unit);
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summons.Summon(summoned);
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
        }

    private:
        EventMap events;
        SummonList summons;
        uint8 phase;
    };
};

class npc_holidays_2017_bilgewater_outlaw : public CreatureScript
{
public:
    npc_holidays_2017_bilgewater_outlaw() : CreatureScript("npc_holidays_2017_bilgewater_outlaw") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), enraged(false) { }

        enum
        {
            EVENT_NET               = 1,
            EVENT_STRIKE,

            SPELL_NET               = 12024,
            SPELL_STRIKE            = 31754,
            SPELL_ENRAGE            = 12795
        };
        
        void Reset()
        {
            events.Reset();
        }

        void EnterCombat(Unit* who) override
        {
            events.ScheduleEvent(EVENT_NET, 0);
            events.ScheduleEvent(EVENT_STRIKE, urand(5000, 7000));
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_NET:
                        if (!me->IsWithinMeleeRange(me->GetVictim()))
                        {
                            DoCastVictim(SPELL_NET);
                            events.ScheduleEvent(EVENT_NET, 10000);
                        }
                        else
                            events.ScheduleEvent(EVENT_NET, 1000);
                        break;
                    case EVENT_STRIKE:
                        DoCastVictim(SPELL_STRIKE);
                        events.ScheduleEvent(EVENT_STRIKE, 8000);
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellInfo const* spellInfo, uint32* logDamage) override
        {
            if (!enraged && me->HealthBelowPctDamaged(15.0f, damage))
            {
                enraged = true;
                DoCastAOE(SPELL_ENRAGE, true);
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            events.Reset();
        }

    private:
        EventMap events;
        bool enraged;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_holidays_2017_bilgewater_shaman : public CreatureScript
{
public:
    npc_holidays_2017_bilgewater_shaman() : CreatureScript("npc_holidays_2017_bilgewater_shaman") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            EVENT_EARTH_SHIELD          = 1,
            EVENT_CHAIN_HEAL,
            EVENT_LIGHTNING_BOLT,
            EVENT_HEALING_WAVE,

            SPELL_EARTH_SHIELD          = 32734,
            SPELL_CHAIN_HEAL            = 42477,
            SPELL_LIGHTNING_BOLT        = 34345,
            SPELL_HEALING_WAVE          = 11986
        };
        
        void Reset()
        {
            events.Reset();
            SetCombatMovement(false);
        }

        class FriendliesCheck
        {
        public:
            FriendliesCheck(Unit const* funit) : i_funit(funit) {}
            bool operator()(Unit* u)
            {
                if (!u->IsTotem() && u->IsAlive() && i_funit->IsWithinDistInMap(u, 20.0f) &&
                    (u->GetEntry() == 230008 || u->GetEntry() == 230012 || u->GetEntry() == 230013) &&
                    !u->HasAura(SPELL_EARTH_SHIELD))
                {
                    if (u->ToCreature() && u->ToCreature()->IsTrigger())
                        return false;

                    return true;
                }

                return false;
            }

        private:
            Unit const* i_funit;
        };

        std::list<Creature*> FindFriendlies()
        {
            std::list<Creature*> list;
            FriendliesCheck u_check(me);
            Trinity::CreatureListSearcher<FriendliesCheck> searcher(me, list, u_check);
            Trinity::VisitAllNearbyObjects(me, 20.0f, searcher);
            return list;
        }

        void EnterCombat(Unit* who) override
        {
            events.ScheduleEvent(EVENT_EARTH_SHIELD, 0);
            events.ScheduleEvent(EVENT_CHAIN_HEAL, urand(9000, 15000));
            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
            events.ScheduleEvent(EVENT_HEALING_WAVE, 10000);
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_EARTH_SHIELD:
                        for (Unit* friendly : FindFriendlies())
                            DoCast(friendly, SPELL_EARTH_SHIELD, true);

                        events.ScheduleEvent(EVENT_EARTH_SHIELD, 30000);
                        break;
                    case EVENT_CHAIN_HEAL:
                        if (Unit* friendly = DoSelectLowestHpFriendly(40.0f, 3000))
                        {
                            me->CastCustomSpell(SPELL_CHAIN_HEAL, SPELLVALUE_BASE_POINT0, 235000, friendly);
                            events.ScheduleEvent(EVENT_CHAIN_HEAL, 12000);
                        }
                        else
                            events.ScheduleEvent(EVENT_CHAIN_HEAL, 5000);
                        break;
                    case EVENT_LIGHTNING_BOLT:
                        if (CanCastSpell(me->GetVictim(), SPELL_LIGHTNING_BOLT))
                        {
                            me->GetMotionMaster()->Clear();
                            me->StopMoving();
                            SetCombatMovement(false);
                            DoCastVictim(SPELL_LIGHTNING_BOLT);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3000);
                        }
                        else
                        {
                            SetCombatMovement(true);
                            me->GetMotionMaster()->MoveChase(me->GetVictim());
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 1000);
                        }
                        break;
                    case EVENT_HEALING_WAVE:
                        if (Unit* friendly = DoSelectLowestHpFriendly(40.0f, 3000))
                            me->CastCustomSpell(SPELL_HEALING_WAVE, SPELLVALUE_BASE_POINT0, 11220, friendly);

                        events.ScheduleEvent(EVENT_HEALING_WAVE, 5000);
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void JustDied(Unit* /*killer*/) override
        {
            events.Reset();
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellInfo const* spell, uint32* logDamage) override
        {
            if (spell)
            {
                switch (spell->Id)
                {
                    case SPELL_LIGHTNING_BOLT:
                    {
                        damage = 30000;
                        *logDamage = 30000;
                        break;
                    }
                }
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_holidays_2017_weed : public CreatureScript
{
public:
    npc_holidays_2017_weed() : CreatureScript("npc_holidays_2017_weed") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), multiplier(1.0f), rate(me->GetSpeedRate(MOVE_RUN)) { }

        enum
        {
            SPELL_EXPLODE                   = 7670,
            SPELL_TOXIN                     = 25989,
            SPELL_TOXIC_POLLEN              = 34757,
            SPELL_TOXIC_POLLEN_DAMAGE       = 34758,
            SPELL_STUN                      = 24647,

            EVENT_CHECK_DIST    = 1,
            EVENT_SPEED_UP
        };
                
        void Reset()
        {
            events.Reset();
        }

        void EnterCombat(Unit* who) override
        {
            DoCastAOE(SPELL_TOXIC_POLLEN, true);
            events.ScheduleEvent(EVENT_CHECK_DIST, 1000);
            events.ScheduleEvent(EVENT_SPEED_UP, 3000);
            me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.1f);
            me->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.1f);
            DoCastAOE(SPELL_STUN, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CHECK_DIST:
                        if (me->IsWithinDist(me->GetVictim(), 2.5f, true, false))
                        {
                            me->StopMovingAndDisableMovementGenerators();
                            me->SendPlaySpellVisualKit(836, 0);
                            me->m_Events.AddEvent(new DelayEventCastSpell(me, 7, me->GetGUID()), me->m_Events.CalculateTime(1000));
                            me->CastCustomSpell(SPELL_TOXIN, SPELLVALUE_RADIUS_MOD, 2 * 10000, me, TRIGGERED_FULL_MASK);
                        }
                        else
                            events.ScheduleEvent(EVENT_CHECK_DIST, 1000);
                        break;
                    case EVENT_SPEED_UP:
                        multiplier += 0.03f;
                        me->SetSpeed(MOVE_RUN, rate * multiplier);

                        if (multiplier == 1.12)
                        {
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_DISORIENTED, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FEAR, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_ROOT, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SLEEP, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SNARE, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FREEZE, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_POLYMORPH, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_HORROR, true);
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_DAZE, true);
                        }

                        events.ScheduleEvent(EVENT_SPEED_UP, 3000);
                        break;
                    default:
                        break;
                }
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            events.Reset();
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellInfo const* spell, uint32* logDamage) override
        {
            if (spell)
            {
                switch (spell->Id)
                {
                    case SPELL_TOXIC_POLLEN_DAMAGE:
                    {
                        uint32 dam = urand(4000, 4800);
                        damage = dam;
                        *logDamage = dam;
                        break;
                    }
                    case SPELL_TOXIN:
                    {
                        uint32 dam = urand(32000, 38400);
                        damage = dam;
                        *logDamage = dam;
                        break;
                    }
                }
            }
        }

    private:
        EventMap events;
        float rate;
        float multiplier;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_holidays_2017_grinch_trigger : public CreatureScript
{
public:
    npc_holidays_2017_grinch_trigger() : CreatureScript("npc_holidays_2017_grinch_trigger") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_NOXIOUS_CLOUD         = 21070
        };

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellInfo const* spell, uint32* logDamage) override
        {
            if (spell)
            {
                switch (spell->Id)
                {
                    case SPELL_NOXIOUS_CLOUD:
                        damage = 19000;
                        *logDamage = 19000;
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

const Position grinchSP = { -7719.996f, -1487.828f, 138.811f, 4.3543f };
const Position grinchHP = { -7741.1176f, -1531.973f, 133.266f, 4.298439f };

const GOPosition PowerupPositions[6] =
{
    { -7756.415527f, -1546.939941f, 132.794662f, 0.780557f, 0.0f, 0.0f, 0.0f, 0.0f },
    { -7740.834473f, -1538.880005f, 133.471207f, 0.580281f, 0.0f, 0.0f, 0.0f, 0.0f },
    { -7725.981445f, -1542.378052f, 134.094498f, 1.224308f, 0.0f, 0.0f, 0.0f, 0.0f },
    { -7717.717773f, -1557.772461f, 133.137711f, 4.691842f, 0.0f, 0.0f, 0.0f, 0.0f },
    { -7735.739746f, -1573.461670f, 131.812012f, 1.259652f, 0.0f, 0.0f, 0.0f, 0.0f },
    { -7751.872070f, -1566.687012f, 131.493134f, 1.188967f, 0.0f, 0.0f, 0.0f, 0.0f }
};

class npc_holidays_2017_stannis : public CreatureScript
{
public:
    npc_holidays_2017_stannis() : CreatureScript("npc_holidays_2017_stannis") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_THE_GRINCH                      = 230008,

            ACTION_INTRO                        = 0,
            ACTION_RANDOM_BUFF                  = 1000,

            SAY_INTRO_GRINCH_WHATS_GOING_ON     = 0,
            SAY_INTRO_GRINCH_BRATS,
            SAY_INTRO_GRINCH_TAKE_A_CHILL_PILL,

            EMOTE_GRINCH_ROFL                   = 19,

            SAY_INTRO_BRING_JUSTICE             = 0,
            SAY_INTRO_YOUR_REIGN_ENDS,

            EMOTE_YAWN,

            SAY_OUTRO_DREAM,
            SAY_OUTRO_SUCCEEDED,

            SPELL_THROW_ACID_BOTTLE             = 39154,

            GO_INTANGIBLE_PRESENCE              = 260015,
            GO_BLOODGEM_INFUSION                = 260016,
            GO_ENRAGE                           = 260017,
            GO_LINGERING_PRESENCE               = 260018
        };

        void InitializeAI() override
        {
            if (InstanceScript* instance = me->GetInstanceScript())
            {
                if (instance->GetBossState(8) != DONE)
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }

            me->SetObjectScale(1.3f);
        }
        
        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            player->CLOSE_GOSSIP_MENU();
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

            if (Creature* grinch = me->SummonCreature(NPC_THE_GRINCH, grinchSP))
            {
                grinch->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                grinchGUID = grinch->GetGUID();
                grinch->GetMotionMaster()->MoveSplinePath(1, false, true, 0.0f, false, true, true, false, 0.0f, me);
                grinch->SetHomePosition(grinchHP);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO), me->m_Events.CalculateTime(grinch->GetSplineDuration() + 1000));
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_INTRO:
                    if (Creature* grinch = GetGrinch())
                    {
                        me->SetFacingToObject(grinch);
                        grinch->AI()->Talk(SAY_INTRO_GRINCH_WHATS_GOING_ON, me);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 1), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_INTRO + 1:
                    Talk(SAY_INTRO_BRING_JUSTICE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 2), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_INTRO + 2:
                    if (Creature* grinch = GetGrinch())
                    {
                        grinch->AI()->Talk(SAY_INTRO_GRINCH_BRATS, me);
                        grinch->AI()->Talk(EMOTE_GRINCH_ROFL, me);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 3), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_INTRO + 3:
                    Talk(SAY_INTRO_YOUR_REIGN_ENDS);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 4), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_INTRO + 4:
                    if (Creature* grinch = GetGrinch())
                        grinch->AI()->Talk(SAY_INTRO_GRINCH_TAKE_A_CHILL_PILL, me);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 5), me->m_Events.CalculateTime(1500));
                    break;
                case ACTION_INTRO + 5:
                    if (Creature* grinch = GetGrinch())
                        grinch->CastSpell(me, SPELL_THROW_ACID_BOTTLE, true);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 6), me->m_Events.CalculateTime(1500));
                    break;
                case ACTION_INTRO + 6:
                    Talk(EMOTE_YAWN);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 7), me->m_Events.CalculateTime(1500));
                    break;
                case ACTION_INTRO + 7:
                    me->SetStandState(UNIT_STAND_STATE_SLEEP);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 8), me->m_Events.CalculateTime(1500));
                    break;
                case ACTION_INTRO + 8:
                    if (Creature* grinch = GetGrinch())
                    {
                        grinch->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                        grinch->AI()->DoZoneInCombat();
                    }
                    break;
                case ACTION_DANNIS_ACID_KICKED_IN:
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_BUFF), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_RANDOM_BUFF:
                {
                    Position pos = grinchHP;
                    me->MovePosition(pos, frand(0.0f, 30.0f), frand(0.0f, 6.28f));
                    me->SetFacingTo(me->GetAngle(&pos));
                    me->SendPlaySpellVisualKit(172, 0);
                    GOPosition goPos = { pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f };
                    if (GameObject* obj = me->GetMap()->SummonGameObject(RAND(GO_INTANGIBLE_PRESENCE, GO_BLOODGEM_INFUSION, GO_ENRAGE, GO_LINGERING_PRESENCE), goPos, 180))
                        buffGUIDs.push_back(obj->GetGUID());
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_BUFF), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                }
                case ACTION_RESET_STANNIS:
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->SetStandState(UNIT_STAND_STATE_SLEEP);
                    DespawnGOContainer(buffGUIDs);
                    break;
            }
        }

        void SummonedCreatureDies(Creature* /*summoned*/, Unit* /*killer*/) override
        {
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_OUTRO_DREAM, me->GetGUID()), me->m_Events.CalculateTime(5000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_OUTRO_SUCCEEDED, me->GetGUID()), me->m_Events.CalculateTime(10000));
            DespawnGOContainer(buffGUIDs);
        }
        
        Creature* GetGrinch()
        {
            Creature* grinch = ObjectAccessor::GetCreature(*me, grinchGUID);
            if (grinch && grinch->IsAIEnabled())
                return grinch;
            return nullptr;
        }

    private:
        ObjectGuid grinchGUID;
        GuidList buffGUIDs;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_holidays_2017_master_sandy_lee : public CreatureScript
{
public:
    npc_holidays_2017_master_sandy_lee() : CreatureScript("npc_holidays_2017_master_sandy_lee") { }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (InstanceScript* instance = player->GetInstanceScript())
        {
            if (instance->GetBossState(8) == DONE)
            {
                player->SEND_GOSSIP_MENU(90003, creature->GetGUID());
                return true;
            }
        }

        return false;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->CLOSE_GOSSIP_MENU();
        player->TeleportTo(469, -7775.0f, -1572.0f, 134.0f, 1.0f);
        return true;
    }
};

class spell_holiday_2017_acid_breath : public SpellScriptLoader
{
public:
    spell_holiday_2017_acid_breath() : SpellScriptLoader("spell_holiday_2017_acid_breath") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        enum
        {
            NPC_THE_GRINCH      = 230008
        };

        bool Load() override
        {
            size = 0;
            damage = urand(630000, 650000);
            return true;
        }

        void CountTargets(std::list<WorldObject*>& targets)
        {
            size = targets.size();
        }

        void SplitDamage()
        {
            if (GetCaster() && GetCaster()->GetEntry() == NPC_THE_GRINCH && size)
                SetHitDamage(damage / size);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CountTargets, EFFECT_1, TARGET_UNIT_CONE_ENEMY_24);
            OnHit += SpellHitFn(spell_script_impl::SplitDamage);
        }

    private:
        uint8 size;
        int32 damage;
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class spell_holiday_2017_stair_event_buffs : public SpellScriptLoader
{
public:
    spell_holiday_2017_stair_event_buffs() : SpellScriptLoader("spell_holiday_2017_stair_event_buffs") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        enum
        {
            SPELL_SPEED_BUFF_2_TRIG     = 200000,
            SPELL_SPEED_BUFF_4_TRIG     = 200001,
            SPELL_SLOW_FALL_5_TRIG      = 200002,
            SPELL_SLOW_FALL_10_TRIG     = 200003,

            SPELL_SPEED                 = 23451,
            SPELL_SLOW_FALL             = 12438
        };

        void HandleDummy(SpellEffIndex effIndex)
        {
            if (Player* player = GetHitPlayer())
            {
                switch (GetSpellInfo()->Id)
                {
                    case SPELL_SPEED_BUFF_2_TRIG:
                        player->CastCustomSpell(SPELL_SPEED, SPELLVALUE_BASE_POINT0, 200, player, TRIGGERED_FULL_MASK);
                        if (auto aura = player->GetAura(SPELL_SPEED, player->GetGUID()))
                        {
                            aura->SetMaxDuration(2000);
                            aura->SetDuration(2000);
                        }
                        break;
                    case SPELL_SPEED_BUFF_4_TRIG:
                        player->CastCustomSpell(SPELL_SPEED, SPELLVALUE_BASE_POINT0, 400, player, TRIGGERED_FULL_MASK);
                        if (auto aura = player->GetAura(SPELL_SPEED, player->GetGUID()))
                        {
                            aura->SetMaxDuration(4000);
                            aura->SetDuration(4000);
                        }
                        break;
                    case SPELL_SLOW_FALL_5_TRIG:
                        player->CastSpell(player, SPELL_SLOW_FALL, true);
                        if (auto aura = player->GetAura(SPELL_SLOW_FALL, player->GetGUID()))
                        {
                            aura->SetMaxDuration(5000);
                            aura->SetDuration(5000);
                        }
                        break;
                    case SPELL_SLOW_FALL_10_TRIG:
                        player->CastSpell(player, SPELL_SLOW_FALL, true);
                        if (auto aura = player->GetAura(SPELL_SLOW_FALL, player->GetGUID()))
                        {
                            aura->SetMaxDuration(10000);
                            aura->SetDuration(10000);
                        }
                        break;
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class go_holidays_2017_water : public GameObjectScript
{
public:
    go_holidays_2017_water() : GameObjectScript("go_holidays_2017_water") { }

private:
    enum
    {
        SPELL_ACID_BREATH       = 12891
    };

    bool OnGossipHello(Player* player, GameObject* /*go*/) override
    {
        player->RemoveAurasDueToSpell(SPELL_ACID_BREATH);
        return true;
    }
};

void AddSC_holidays_2017()
{
    new npc_holidays_2017_the_grinch();
    new npc_holidays_2017_bilgewater_outlaw();
    new npc_holidays_2017_bilgewater_shaman();
    new npc_holidays_2017_weed();
    new npc_holidays_2017_grinch_trigger();
    new npc_holidays_2017_stannis();
    new npc_holidays_2017_master_sandy_lee();
    new spell_holiday_2017_acid_breath();
    new spell_holiday_2017_stair_event_buffs();
    new go_holidays_2017_water();
}

#include "new_year_events.h"
#include "GameObject.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "CreatureTextMgr.h"
#include "TemporarySummon.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "GossipDef.h"
#include "ScriptedGossip.h"
#include "WorldSession.h"

class npc_new_year_cow : public CreatureScript
{
    enum Spells
    {
        SPELL_CHARGE        = 22641,
        SPELL_LEAP          = 97557,
        SAY_MOO             = 1,
        SAY_MOO_CHARGE      = 2
    };

    struct npc_new_year_cowAI : public ScriptedAI
    {
        npc_new_year_cowAI(Creature* creature) : ScriptedAI(creature) {}

        void Reset()
        {
        }

        void EnterCombat(Unit* /*who*/)
        {
            if (!urand(0, 3))
            {
                DoCast(urand(0, 1) ? SPELL_CHARGE : SPELL_LEAP);
                Talk(SAY_MOO_CHARGE);
            }
            else
                Talk(SAY_MOO);
        }

    private:
    };

public:
    npc_new_year_cow() : CreatureScript("npc_new_year_cow") {}

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_new_year_cowAI(creature);
    }
};

// 7929 moo
// 1466 death
// 1467 wound
// 91187 yeti charge
// 40158 scale shield
// 42971 burning visual
// 43085 horn glow

class npc_new_year_cow_king : public CreatureScript
{
    enum
    {
        SAY_INTRO           = 1,
        EMOTE_INTRO,
        SAY_AGGRO,
        EMOTE_AGGRO,
        SAY_BLIZZARD,
        EMOTE_BLIZZARD,
        SAY_CLEAVE,
        EMOTE_CLEAVE,
        SAY_STOMP,
        EMOTE_STOMP,
        SAY_DEATH,
        EMOTE_DEATH,

        NPC_TRIGGER             = 500009,
        NPC_SERVANT_1           = 500010,

        SPELL_BLIZZARD          = 70362,
        SPELL_CLEAVE            = 51857,
        SPELL_WAR_STOMP         = 19482,
        SPELL_BEAM              = 64580,
        SPELL_FROSTBOLT         = 116,
        SPELL_HORN_GLOW         = 43085,
        SPELL_SCALE_SHIELD      = 40158,
        SPELL_SPOTLIGHT         = 25824,
        SPELL_BERSERK           = 47008,
        SPELL_ROCKET_TRAIL      = 96840,

        EVENT_BLIZZARD          = 1,
        EVENT_CLEAVE            = 2,
        EVENT_WAR_STOMP         = 3,
        EVENT_ADD_PHASE_START,
        EVENT_ADD_PHASE_END,
        EVENT_SUMMON_ADD,
        EVENT_FROSTBOLT,
        EVENT_ENRAGE,
        EVENT_INTRO,

        EVENT_GROUP_NORMAL      = 1,
        EVENT_GROUP_AIR,

        SOUND_EVENT_MUSIC       = 12868,
        CURRENCY_VALOR_POINTS   = 396,
        CURRENCY_JUSTICE_POINTS = 395,

        POINT_AIR               = 5,
        POINT_LAND
    };

    struct npc_new_year_cow_kingAI : public BossAI
    {
        npc_new_year_cow_kingAI(Creature* creature) : BossAI(creature, 0)
        {
            SetCombatMovement(false);
        }

        void Reset()
        {
            airPhase = false;
            me->setActive(true);
            phase = 0;
            liftPos.Relocate(0.0f, 0.0f, 0.0f, 0.0f);
            me->SetReactState(REACT_AGGRESSIVE);

            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            instance->SetData(DATA_MUSIC, 0);
            instance->SetData(DATA_LIGHT, 2488);
            instance->SetData(DATA_WEATHER, WEATHER_STATE_LIGHT_SNOW);

            _Reset();
        }

        void TalkWhisper(uint8 /*id*/)
        {
#if 0
            sCreatureTextMgr->SendChat(me, id, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_UNIVERSAL, TEXT_RANGE_AREA, 0, TEAM_OTHER, false, NULL);

            sCreatureTextMgr->SendChat(me, id, ObjectGuid::Empty, CHAT_MSG_MONSTER_WHISPER, LANG_UNIVERSAL, TEXT_RANGE_AREA);

            const Map::PlayerList & pList = instance->instance->GetPlayers();
            if (pList.isEmpty())
                return;

            for (auto itr : pList)
            {
                Player * player = itr.getSource();
                Talk(id, itr.getSource()->GetGUID());
            }
#endif
        }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(SAY_INTRO);
            TalkWhisper(EMOTE_INTRO);
            events.ScheduleEvent(EVENT_INTRO, 5000);

            instance->SetData(DATA_MUSIC, SOUND_EVENT_MUSIC);
            instance->SetData(DATA_LIGHT, 2505);
            instance->SetData(DATA_WEATHER, WEATHER_STATE_HEAVY_SNOW);
            _EnterCombat();
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (id == POINT_AIR)
            {
            }
            else if (id == POINT_LAND)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                DoStartMovement(me->GetVictim());
                airPhase = false;
            }
        }

        void JustDied(Unit* /*killer*/)
        {
            _JustDied();
            Talk(SAY_DEATH);
            TalkWhisper(EMOTE_DEATH);
            if (Creature* creature = me->FindNearestCreature(NPC_TRIGGER, 100.0f))
                creature->DespawnOrUnsummon();

            if (GameObject * go = GameObject::GetGameObject(*me, ObjectGuid(instance->GetGuidData(DATA_LOOT_CHEST))))
            {
                go->SetDynFlags(GO_DYNFLAG_LO_ACTIVATE | GO_DYNFLAG_LO_SPARKLE);
                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }
        }

        void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* spell, uint32* /*logDamage = nullptr*/) override
        {
            if (spell)
            {
                switch (spell->Id)
                {
                    case SPELL_FROSTBOLT:
                        damage = 40000;
                        break;
                    case SPELL_CLEAVE:
                        damage = 120000;
                        break;
                    case SPELL_BLIZZARD:
                        damage = 40000;
                        break;
                    case SPELL_WAR_STOMP:
                        damage = 20000;
                        break;
                }
            }
        }

        void AttackStart(Unit* who)
        {
            if (me->Attack(who, true))
            {
                DoStartNoMovement(who);
            }
            //else BossAI::AttackStart(who);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (phase > 1)
                return;

            if (me->HealthBelowPctDamaged(phase ? 33 : 66, damage))
            {
                ++phase;
                events.CancelEventGroup(EVENT_GROUP_NORMAL);
                me->SetUInt64Value(UNIT_FIELD_TARGET, 0);
                me->SetReactState(REACT_PASSIVE);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                liftPos = *me;
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                events.ScheduleEvent(EVENT_ADD_PHASE_START, 2000);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!airPhase && !UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING) || me->GetCurrentSpell(CURRENT_CHANNELED_SPELL) != NULL)
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_INTRO:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        Talk(SAY_AGGRO);
                        TalkWhisper(EMOTE_AGGRO);
                        SetCombatMovement(false);
                        DoStartMovement(me->GetVictim());
                        events.ScheduleEvent(EVENT_BLIZZARD, urand(8000, 10000), EVENT_GROUP_NORMAL);
                        events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 6000), EVENT_GROUP_NORMAL);
                        events.ScheduleEvent(EVENT_WAR_STOMP, urand(12000, 15000), EVENT_GROUP_NORMAL);
                        events.ScheduleEvent(EVENT_ENRAGE, 600000);
                        break;
                    case EVENT_BLIZZARD:
                        Talk(SAY_BLIZZARD);
                        TalkWhisper(EMOTE_BLIZZARD);
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            DoCast(target, SPELL_BLIZZARD, true);
                        events.ScheduleEvent(EVENT_BLIZZARD, urand(12000, 15000), EVENT_GROUP_NORMAL);
                        break;
                    case EVENT_CLEAVE:
                        Talk(SAY_CLEAVE);
                        TalkWhisper(EMOTE_CLEAVE);
                        DoCastVictim(SPELL_CLEAVE, true);
                        events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 6000), EVENT_GROUP_NORMAL);
                        break;
                    case EVENT_WAR_STOMP:
                        Talk(SAY_STOMP);
                        TalkWhisper(EMOTE_STOMP);
                        DoCast(me, SPELL_WAR_STOMP, true);
                        events.ScheduleEvent(EVENT_WAR_STOMP, urand(25000, 30000), EVENT_GROUP_NORMAL);
                        break;
                    case EVENT_ADD_PHASE_START:
                        {
                            airPhase = true;
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            DoCast(me, SPELL_SPOTLIGHT, true);
                            DoCast(me, SPELL_HORN_GLOW, true);
                            DoCast(me, SPELL_SCALE_SHIELD, true);
                            Position pos = liftPos;
                            pos.m_positionZ += 15.0f;
                            me->SetHover(true);
                            DoStartNoMovement(me->GetVictim());
                            me->GetMotionMaster()->MovePoint(POINT_AIR, pos);

                            events.ScheduleEvent(EVENT_SUMMON_ADD, 6000, EVENT_GROUP_AIR);
                            events.ScheduleEvent(EVENT_FROSTBOLT, 6000, EVENT_GROUP_AIR);
                            events.ScheduleEvent(EVENT_BLIZZARD, urand(12000, 15000), EVENT_GROUP_AIR);
                            events.ScheduleEvent(EVENT_ADD_PHASE_END, 60000, EVENT_GROUP_AIR);
                        }
                        break;
                    case EVENT_ADD_PHASE_END:
                        {
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->RemoveAurasDueToSpell(SPELL_SPOTLIGHT);
                            me->RemoveAurasDueToSpell(SPELL_HORN_GLOW);
                            me->RemoveAurasDueToSpell(SPELL_SCALE_SHIELD);
                            me->SetHover(false);
                            me->GetMotionMaster()->Clear();
                            me->GetMotionMaster()->MovePoint(POINT_LAND, liftPos);
                            events.CancelEventGroup(EVENT_GROUP_AIR);

                            events.RescheduleEvent(EVENT_BLIZZARD, urand(8000, 10000), EVENT_GROUP_NORMAL);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 6000), EVENT_GROUP_NORMAL);
                            events.ScheduleEvent(EVENT_WAR_STOMP, urand(12000, 15000), EVENT_GROUP_NORMAL);
                        }
                        break;
                    case EVENT_FROSTBOLT:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        {
                            me->SetUInt64Value(UNIT_FIELD_TARGET, target->GetGUID());
                            DoCast(target, SPELL_FROSTBOLT);
                        }
                        events.ScheduleEvent(EVENT_FROSTBOLT, 1500, EVENT_GROUP_AIR);
                        break;
                    case EVENT_SUMMON_ADD:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                if (Creature* creature = me->SummonCreature(NPC_SERVANT_1, liftPos))
                                {
                                    creature->CastSpell(creature, 3390, true);
                                    creature->AddThreat(target, 100000.0f);
                                    creature->Attack(target, true);
                                }
                            events.ScheduleEvent(EVENT_SUMMON_ADD, 5000, EVENT_GROUP_AIR);
                            break;
                        }
                    case EVENT_ENRAGE:
                        DoCast(me, SPELL_BERSERK, false);
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
            EnterEvadeIfOutOfCombatArea(diff);
        }

    private:
        uint8 phase;
        Position liftPos;
        bool airPhase;
    };

public:
    npc_new_year_cow_king() : CreatureScript("npc_new_year_cow_king") {}

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_new_year_cow_kingAI(creature);
    }
};

class npc_cow_king_add : public CreatureScript
{
    enum
    {
        SPELL_EXPLOSION     = 7670,
        SPELL_EXPLOSION_EFF = 69582,
    };

    struct npc_cow_king_addAI : public ScriptedAI
    {
        npc_cow_king_addAI(Creature* creature) : ScriptedAI(creature) {}

        void Reset()
        {
            baseScale = me->GetFloatValue(OBJECT_FIELD_SCALE_X);
            me->SetFloatValue(OBJECT_FIELD_SCALE_X, 0.4f);
            speed = 0.2f;
            targetCheckTimer = 500;
            speedUpTimer = 1500;
        }

        void EnterCombat(Unit* /*who*/)
        {
            DoCast(me, 42971, true);
            me->RemoveUnitMovementFlag(MOVEMENTFLAG_WALKING);
            me->SetSpeed(MOVE_RUN, 0.5f, true);
        }

        void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* spell, uint32* /*logDamage = nullptr*/) override
        {
            if (spell && spell->Id == SPELL_EXPLOSION_EFF)
                damage = 200000;
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (targetCheckTimer <= diff)
            {
                if (me->SelectNearestPlayer(2.0f))
                {
                    DoCast(me, SPELL_EXPLOSION, true);
                    DoCast(me, SPELL_EXPLOSION_EFF, true);
                    me->DespawnOrUnsummon(1000);
                    targetCheckTimer = 5000;
                    return;
                }
                targetCheckTimer = 500;
            } else targetCheckTimer -= diff;

            if (speedUpTimer <= diff)
            {
                speed *= 1.2f;
                me->SetSpeed(MOVE_RUN, speed, true);
                if (me->GetFloatValue(OBJECT_FIELD_SCALE_X) * 1.2f < baseScale * 10)
                    me->SetFloatValue(OBJECT_FIELD_SCALE_X, me->GetFloatValue(OBJECT_FIELD_SCALE_X) * 1.2f);
                speedUpTimer = 1000;
            } else speedUpTimer -= diff;
        }
    private:
        float baseScale;
        float speed;
        uint32 targetCheckTimer;
        uint32 speedUpTimer;
    };

public:
    npc_cow_king_add() : CreatureScript("npc_cow_king_add") {}

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_cow_king_addAI(creature);
    }
};

class npc_new_year_cow_teleporter : public CreatureScript
{
    enum
    {
        OPTION_TELE_TO_EVENT            = GOSSIP_ACTION_INFO_DEF + 30,
        OPTION_TELE_TO_HOME             = GOSSIP_ACTION_INFO_DEF + 40,
        SPELL_TELEPORT_SW               = 3561,
        SPELL_TELEPORT_ORG              = 3567
    };

public:
    npc_new_year_cow_teleporter() : CreatureScript("npc_new_year_cow_teleporter") {}

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->getLevel() < 80)
        {
            player->GetSession()->SendNotification("You must be level 80 to attend this event!");
            return true;
        }

        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TAXI, "Oh won't you take me to the place where the grass is green and girls are not so pretty!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 30);
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TAXI, "Take me home.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 40);
        player->SEND_GOSSIP_MENU(800000, creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case OPTION_TELE_TO_EVENT:
                player->TeleportTo(169, -2284.8598f, -1092.7237f, 174.70184f, 2.36236f);
                break;
            case OPTION_TELE_TO_HOME:
                player->CastSpell(player, player->GetTeam() == ALLIANCE ? SPELL_TELEPORT_SW : SPELL_TELEPORT_ORG, true);
                break;
        }

        return true;
    }
};

class go_new_year_boss_teleporter : public GameObjectScript
{
    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (go->GetEntry() == 500001) // to Bob
            player->TeleportTo(37, -640.890015f, -260.718994f, 354.206848f, 0.0f);
        else
            player->TeleportTo(37, -11.189485f, 240.635269f, 292.565094f, 0.0f);

        return true;
    }

public:
    go_new_year_boss_teleporter() : GameObjectScript("go_new_year_boss_teleporter") { }
};

void AddSC_new_year_events()
{

    // Old (pre-2014)
    new npc_new_year_cow();
    new npc_new_year_cow_king();
    new npc_cow_king_add();
    new npc_new_year_cow_teleporter();
    new go_new_year_boss_teleporter();
};

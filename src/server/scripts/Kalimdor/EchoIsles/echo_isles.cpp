/*
Echo Isles (Troll Starting Zone)
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "Player.h"
#include "Vehicle.h"
#include "Creature.h"

// Novice Darkspear npcs
class npc_generic_darkspear_novice : public CreatureScript
{
    enum
    {
        NPC_TIKI_TARGET             = 38038
    };

    struct npc_generic_darkspear_noviceAI : public ScriptedAI
    {
        npc_generic_darkspear_noviceAI(Creature* c) : ScriptedAI(c) { }

        void ResetData()
        {
            uint32 cd = 0;

            switch(me->getClass())
            {
            case CLASS_ROGUE:
            case CLASS_WARRIOR:
                meleeClass = true;
                break;
            case CLASS_DRUID:
                cd = 2000;
                break;
            case CLASS_PRIEST:
                cd = 2500;
                break;
            default:
                break;
            }

            cooldown = cd ? cd : 3000;
        }

        void Reset()
        {
            spellId = me->m_spells[0];
            meleeClass = false;
            ResetData();
            castTimer = urand(cooldown, 10000);
            targetTimer = 2000;
        }

        void AttackStart(Unit* who)
        {
            if (meleeClass)
                ScriptedAI::AttackStart(who);
            else
                ScriptedAI::AttackStartNoMove(who);
        }

        void UpdateAI(uint32 diff)
        {
            if (!me->GetVictim())
            {
                if (targetTimer <= diff)
                {
                    if (Creature* tikiTarget = me->FindNearestCreature(NPC_TIKI_TARGET, meleeClass ? 5.0f : 30.0f))
                    {
                        me->Attack(tikiTarget, meleeClass);
                        if (meleeClass)
                            DoStartMovement(tikiTarget);
                    }
                    else
                        EnterEvadeMode();
                    targetTimer = 2000;
                }
                else targetTimer -= diff;

                return;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                castTimer -= diff;
                return;
            }

            if (castTimer <= diff)
            {
                if (me->getPowerType() == POWER_MANA)
                    me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
                DoCastVictim(spellId);
                castTimer = cooldown;
            }else castTimer -= diff;

            if (meleeClass)
                DoMeleeAttackIfReady();
        }

    private:
        uint32 spellId;
        uint32 castTimer;
        uint32 cooldown;
        bool meleeClass;
        uint32 targetTimer;
    };

public:
    npc_generic_darkspear_novice() : CreatureScript("npc_generic_darkspear_novice") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_generic_darkspear_noviceAI (creature);
    }
};

class npc_tiki_target_troll : public CreatureScript
{
    struct npc_tiki_target_trollAI : public ScriptedAI
    {
        npc_tiki_target_trollAI(Creature* c) : ScriptedAI(c)
        {
            SetCombatMovement(false);
            me->SetCorpseDelay(5);
        }

        void Reset()
        {
            resetTimer = 5000;
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            resetTimer = 5000;

            if (me->HealthBelowPctDamaged(75, damage) && attacker->GetTypeId() == TYPEID_UNIT && !attacker->IsPet())
                damage = 0;
        }

        void UpdateAI(uint32 diff)
        {
            if (me->GetVictim())
            {
                if (resetTimer <= diff)
                {
                    me->RemoveAllAuras();
                    me->DeleteThreatList();
                    me->CombatStop(true);
                    me->LoadCreaturesAddon();
                    resetTimer = 5000;
                }else resetTimer -= diff;
            }
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (spell->Id == 348 || spell->Id == 56641 || spell->Id == 2098 ||  spell->Id == 20271 ||
                spell->Id == 5143 || spell->Id == 73899 || spell->Id == 100)
                if (Player * pCaster = caster->ToPlayer())
                    pCaster->KilledMonsterCredit(44175);
        }

    private:
        uint32 resetTimer;
    };

public:
    npc_tiki_target_troll() : CreatureScript("npc_tiki_target_troll") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_tiki_target_trollAI (creature);
    }
};

/*
Quest "Proving Pit"
*/

#define GOSSIP_ITEM_READY "I'm ready to face my challenge."

class npc_darkspear_jailor : public CreatureScript
{
    enum
    {
        GO_CAGE             = 201968,
        NPC_SCOUT           = 38142,
        GOSSIP_TEXT         = 15251,
    };

    struct npc_darkspear_jailorAI : public ScriptedAI
    {
        npc_darkspear_jailorAI(Creature* c) : ScriptedAI(c) { }

        void Reset()
        {
            EventInProgress = false;
            emoteTimer = 2000;
            done = true;
            there = true;
            points[0] = Position(me->GetHomePosition());
            points[1] = Position(-1159.45f, -5518.75f, 12.15f, 0.05f);
            points[2] = Position(-1153.09f, -5519.39f, 11.98f, 6.2f);
        }

        Position points[3];

        void DoAction(int32 action)
        {
            if (action == 1)
            {
                if (!EventInProgress)
                {
                    EventInProgress = true;
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, 2), me->m_Events.CalculateTime(4000));

                    Movement::MoveSplineInit init(me);
                    G3D::Vector3 vertice;
                    for (int i = 0; i < 3; ++i)
                    {
                        vertice = G3D::Vector3(points[i].GetPositionX(), points[i].GetPositionY(), points[i].GetPositionZ());
                        init.Path().push_back(vertice);
                    }

                    init.SetSmooth();
                    init.SetUncompressed();
                    init.Launch();
                }
            }
            else if (action == 2)
            {
                me->HandleEmoteCommand(432);
                done = false;
            }
            else
            {
                Reset();
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!done)
            {
                if (emoteTimer <= diff)
                {
                    if (GameObject * cage = me->FindNearestGameObject(GO_CAGE, 10.0f))
                        cage->SetGoState(GO_STATE_ACTIVE);
                    if (Creature* Scout = me->FindNearestCreature(NPC_SCOUT, 10.0f))
                        Scout->AI()->DoAction(1);

                    Movement::MoveSplineInit init(me);

                    G3D::Vector3 vertice;
                    for (int i = 2; i >= 0; --i)
                    {
                        vertice = G3D::Vector3(points[i].GetPositionX(), points[i].GetPositionY(), points[i].GetPositionZ());
                        init.Path().push_back(vertice);
                    }

                    init.SetSmooth();
                    init.SetUncompressed();
                    init.Launch();

                    me->m_Events.AddEvent(new DelayEventDoAction(me, 3), me->m_Events.CalculateTime(4000));
                    emoteTimer = 2000;
                    done = true;
                }emoteTimer -= diff;
            }
        }

    private:
        bool EventInProgress;
        bool done;
        bool there;
        uint32 emoteTimer;
    };

public:
    npc_darkspear_jailor() : CreatureScript("npc_darkspear_jailor") { }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_READY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(GOSSIP_TEXT, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            creature->AI()->Talk(1,player->GetGUID());
            creature->AI()->DoAction(1);
            player->KilledMonsterCredit(creature->GetEntry(), creature->GetGUID());
        }
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_darkspear_jailorAI (creature);
    }
};

class npc_captive_spitescale_scout : public CreatureScript
{
    enum
    {
        GO_CAGE                     = 201968,
        SPELL_FROST_SHOCK           = 15089,
        NPC_JAILOR                  = 39062,
    };

    struct npc_captive_spitescale_scoutAI : public ScriptedAI
    {
        npc_captive_spitescale_scoutAI(Creature* c) : ScriptedAI(c) { }

        void Reset()
        {
            me->SetCorpseDelay(5);
            frostShockTimer = 2000;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        }

        void JustDied(Unit* killer)
        {
            if (Creature* jailor = me->FindNearestCreature(NPC_JAILOR, 30.0f))
                jailor->AI()->Talk(2, killer->GetGUID());
        }

        void JustRespawned()
        {
            if (GameObject * go = me->FindNearestGameObject(GO_CAGE, 30.0f))
                go->SetGoState(GO_STATE_READY);
            if (Creature* jailor = me->FindNearestCreature(NPC_JAILOR, 30.0f))
                jailor->AI()->DoAction(2);
        }

        void DoAction(int32 /*action*/)
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
            Talk(1);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(0,  -1151.08f, -5526.25f, 8.11f);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (frostShockTimer <= diff)
            {
                DoCastVictim(SPELL_FROST_SHOCK);
                frostShockTimer = urand(5000, 8000);
            }else frostShockTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 frostShockTimer;
    };

public:
    npc_captive_spitescale_scout() : CreatureScript("npc_captive_spitescale_scout") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_captive_spitescale_scoutAI (creature);
    }
};

/*
Quest: Saving the Young
*/
class npc_lost_bloodtalon_hatchling : public CreatureScript
{
    enum
    {
        SPELL_BLOODTALON_WHISTLE            = 70874,
        NPC_KIJARA                          = 37969
    };

    struct npc_lost_bloodtalon_hatchlingAI : public ScriptedAI
    {
        npc_lost_bloodtalon_hatchlingAI(Creature* c) : ScriptedAI(c) { }

        void Reset()
        {
            following = false;
            checkDespawnTimer = 2000;
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (!following && checkDespawnTimer && spell->Id == SPELL_BLOODTALON_WHISTLE)
            {
                if (!urand(0, 4))
                    Talk(1);
                me->RemoveUnitMovementFlag(MOVEMENTFLAG_WALKING);
                caster->ToPlayer()->KilledMonsterCredit(me->GetEntry());
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveFollow(caster, PET_FOLLOW_DIST, (float)rand_norm()*static_cast<float>(M_PI));
                following = true;
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (following)
            {
                if (checkDespawnTimer <= diff)
                {
                    if (Creature* kijara = me->FindNearestCreature(NPC_KIJARA, 10.f))
                    {
                        me->DespawnOrUnsummon(1);
                        following = false;
                        checkDespawnTimer = 0;
                    }
                    else
                        checkDespawnTimer = 2000;
                }else checkDespawnTimer -= diff;
            }
        }
    private:
        uint32 checkDespawnTimer;
        bool following;
    };

public:
    npc_lost_bloodtalon_hatchling() : CreatureScript("npc_lost_bloodtalon_hatchling") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_lost_bloodtalon_hatchlingAI (creature);
    }
};

class spell_bloodtalon_whistle : public SpellScriptLoader
{
    class MovementCheck
    {
    public:
        MovementCheck() { }

        bool operator() (WorldObject* obj)
        {
            return obj->ToUnit()->HasUnitState(UNIT_STATE_FOLLOW);
        }
    };

    class spell_bloodtalon_whistle_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_bloodtalon_whistle_SpellScript)

        void SelectTarget(WorldObjectList& targets)
        {
            targets.remove_if (MovementCheck());
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bloodtalon_whistle_SpellScript::SelectTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };

public:
    spell_bloodtalon_whistle() : SpellScriptLoader("spell_bloodtalon_whistle") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_bloodtalon_whistle_SpellScript();
    }
};

/*
Quest: Breaking the Line
*/

#define JORNUN_TEXT "Yes. Do you have a raptor that can take me there?"

const Position JumpPos[2] =
{
    { -1217.779f, -5601.198f, 14.404f, 0.0f },
    { -935.8405f, -5556.636f, -0.051f, 0.0f },
};

enum
{
    PATH_1              = 1,
    PATH_2,
    PATH_3,
    PATH_4,

    EVENT_JUMP_1        = 1,
    EVENT_PATH_2,
    EVENT_JUMP_2,
    EVENT_PATH_3,
    EVENT_DROP,
    EVENT_PATH_4
};

class DelayEventMove : public BasicEvent
{
public:
    DelayEventMove(Creature* creature, uint32 eventId) : me(creature), m_event(eventId) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        switch (m_event)
        {
            case EVENT_JUMP_1:
                me->GetMotionMaster()->MoveJump(JumpPos[0], 25.0f, 20.0f);
                me->m_Events.AddEvent(new DelayEventMove(me, EVENT_PATH_2), me->m_Events.CalculateTime(me->GetSplineDuration()));
                break;
            case EVENT_PATH_2:
                me->GetMotionMaster()->MoveSplinePath(2, false, false, 18.0f);
                me->m_Events.AddEvent(new DelayEventMove(me, EVENT_JUMP_2), me->m_Events.CalculateTime(me->GetSplineDuration()));
                break;
            case EVENT_JUMP_2:
                me->GetMotionMaster()->MoveJump(JumpPos[1], 25.0f, 20.0f);
                me->m_Events.AddEvent(new DelayEventMove(me, EVENT_PATH_3), me->m_Events.CalculateTime(me->GetSplineDuration()));
                break;
            case EVENT_PATH_3:
                me->GetMotionMaster()->MoveSplinePath(3, false, false, 18.0f);
                me->m_Events.AddEvent(new DelayEventMove(me, EVENT_DROP), me->m_Events.CalculateTime(me->GetSplineDuration()));
                break;
            case EVENT_DROP:
                if (Vehicle* veh = me->GetVehicleKit())
                    veh->RemoveAllPassengers();
                me->m_Events.AddEvent(new DelayEventMove(me, EVENT_PATH_4), me->m_Events.CalculateTime(me->GetSplineDuration()));
                break;
            case EVENT_PATH_4:
                me->GetMotionMaster()->MoveSplinePath(4, false, false, 18.0f);
                me->DespawnOrUnsummon(me->GetSplineDuration());
                break;
        }

        return true;
    }

private:
    Creature* me;
    uint32 m_event;
};

class npc_bloodtalon_thrasher : public CreatureScript
{
public:
    npc_bloodtalon_thrasher() : CreatureScript("npc_bloodtalon_thrasher") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            summoner->EnterVehicle(me);
            me->GetMotionMaster()->MoveSplinePath(1, false, false, 18.0f);
            me->m_Events.AddEvent(new DelayEventMove(me, EVENT_JUMP_1), me->m_Events.CalculateTime(me->GetSplineDuration()));
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_tortunga : public CreatureScript
{
public:
    npc_tortunga() : CreatureScript("npc_tortunga") { }

    enum
    {
        NPC_JORNUN          = 38989,
    };

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* /*quest*/)
    {
        if (Creature* jornun = creature->FindNearestCreature(NPC_JORNUN, 20.0f))
            jornun->AI()->Talk(0, player->GetGUID(), true);
        return true;
    }
};

class npc_jornun : public CreatureScript
{
public:
    npc_jornun() : CreatureScript("npc_jornun") { }

    enum
    {
        QUEST_BREAKING_THE_LINE             = 25035,
        SPELL_SUMMON_BLOODTALON_THRASHER    = 73208,
        NPC_JUNI                            = 38931
    };

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_BREAKING_THE_LINE) == QUEST_STATUS_COMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, JORNUN_TEXT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 /*action*/)
    {
        if (player->GetQuestStatus(QUEST_BREAKING_THE_LINE) == QUEST_STATUS_COMPLETE)
        {
            if (Creature* juni = creature->FindNearestCreature(NPC_JUNI, 20.0f))
                juni->AI()->Talk(0, player->GetGUID(), true);

            player->CastSpell(player, SPELL_SUMMON_BLOODTALON_THRASHER, true);
        }

        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }
};

const Position ancientEnemyPos[3] =
{
    { -716.50f, -5597.82f, 25.56f, 1.23f }, // Vanira
    { -730.68f, -5592.52f, 25.50f, 0.52f }, // Zuni
    { -722.39f, -5597.65f, 25.50f, 0.89f }, // Vol'jin
};

enum ancientEnemy
{
        NPC_ZUNI                    = 38423,
        NPC_ZARJIRA                 = 38306,
        NPC_VANIRA                  = 38437,
        NPC_VOLJIN                  = 38225,
        EVENT_INTRO                 = 1,
        SPELL_FIRES                 = 72250,
        SPELL_FIRES_BEAM            = 73294,
};

const Position VaniraSP = { -737.582f, -5622.494f, 24.588f, 1.132858f };
const Position ZuniSP = { -748.385f, -5613.997f, 24.965f, 0.983632f };

const Position ZarjiraSP = { -709.106f, -5582.087f, 25.505f, 4.096173f };

const Position ZuniMP = { -712.979f, -5576.647f, 25.506f, 0.908456f };
const Position VaniraMP = { -714.028f, -5579.191f, 25.499f, 1.096951f };

#define VOLJIN_GOSSIP       "I am ready, Vol'jin."
#define VANIRA_GOSSIP       "e me back to Darkspear Hold if you would, Vanira."
const uint32 npcId[3] = { NPC_ZUNI, NPC_VANIRA, NPC_VOLJIN };

enum
{
    QUEST_ANCIENT_ENEMY = 24814
};

struct npc_voljin_ancient_enemy : public CreatureScript
{
    npc_voljin_ancient_enemy() : CreatureScript("npc_voljin_ancient_enemy") { }

    enum
    {
        GOSSIP_VOLJIN               = 15318,

        SPELL_VOLJIN_CREDIT         = 73589,
        SPELL_SHADOW_SHOCK          = 73087,
        SPELL_SHOOT                 = 20463,

        EVENT_SHOOT                 = 2,
        EVENT_SHADOW_SHOCK          = 3,

        EVENT_COMBAT,
        EVENT_ATTACK,

        EVENT_OUTRO_1,
        EVENT_OUTRO_2,
        EVENT_OUTRO_3,
        EVENT_OUTRO_4,

        EVENT_ZUNI_MOVE_1,

        SAY_INTRO                   = 0,
        SAY_BRAZIERS                = 1,
        SAY_OUTRO_1                 = 2,
        SAY_OUTRO_2                 = 3,
        SAY_OUTRO_3                 = 4,
    };

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_ANCIENT_ENEMY) == QUEST_STATUS_INCOMPLETE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, VOLJIN_GOSSIP, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(GOSSIP_VOLJIN, creature->GetGUID());
        }

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        player->RewardPlayerAndGroupAtEvent(creature->GetEntry(), player);
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
            creature->AI()->DoAction(1);
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) 
        {
            FriendlyGUIDs.reserve(2);
        }

        void EnterEvadeMode() override { }

        void InitializeAI() override
        {
            if (!me->isDead())
                JustRespawned();
        }

        void JustRespawned() override
        {
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 14085);
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 2, 14118);

            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

            DespawnCreatureContainer(FriendlyGUIDs);
            DespawnCreature(ZarjiraGUID);

            EventInProgress = false;

            for (uint8 i = 0; i < 2; i++)
            {
                if (Creature* npc = me->SummonCreature(i == 0 ? NPC_VANIRA : NPC_ZUNI, i == 0 ? VaniraSP : ZuniSP))
                    FriendlyGUIDs[i] = npc->GetGUID();
            }

            if (Creature* zarjira = me->SummonCreature(NPC_ZARJIRA, ZarjiraSP))
                ZarjiraGUID = zarjira->GetGUID();
        }

        void AttackStart(Unit* who)
        {
            ScriptedAI::AttackStartNoMove(who);
        }

        void DoAction(int32 /*action*/)
        {
            if (EventInProgress)
                return;

            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

            EventInProgress = true;

            me->GetMotionMaster()->MoveSplinePoint(ancientEnemyPos[2]);

            if (Creature* vanira = ObjectAccessor::GetCreature(*me, FriendlyGUIDs[0]))
                vanira->GetMotionMaster()->MoveSplinePoint(ancientEnemyPos[0]);
            
            events.ScheduleEvent(EVENT_ZUNI_MOVE_1, 5000);
            events.ScheduleEvent(EVENT_INTRO, 10000);
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_SHOOT, 2000);
            events.ScheduleEvent(EVENT_SHADOW_SHOCK, 5000);
        }

        void UpdateAI(uint32 diff)
        {
            if (!EventInProgress)
                return;

            UpdateVictim();

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                    case EVENT_ZUNI_MOVE_1:
                        if (Creature* zuni = ObjectAccessor::GetCreature(*me, FriendlyGUIDs[1]))
                        {
                            zuni->SetStandState(UNIT_STAND_STATE_STAND);
                            zuni->GetMotionMaster()->MoveSplinePoint(ancientEnemyPos[1]);
                        }
                        break;
                    case EVENT_INTRO:
                        Talk(SAY_INTRO);
                        if (Creature* zarjira = me->FindNearestCreature(NPC_ZARJIRA, 30.0f))
                            zarjira->AI()->DoAction(1);
                        events.ScheduleEvent(EVENT_COMBAT, 22000);
                        break;
                    case EVENT_COMBAT:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        for (uint8 i = 0; i < 2; i++)
                            if (Creature* creature = ObjectAccessor::GetCreature(*me, FriendlyGUIDs[i]))
                                creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        if (Creature* zarjira = ObjectAccessor::GetCreature(*me, ZarjiraGUID))
                        {
                            zarjira->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_NPC);
                            zarjira->AI()->AttackStart(me);
                        }
                        events.ScheduleEvent(EVENT_ATTACK, 500);
                        break;
                    case EVENT_ATTACK:
                        if (Creature* zarjira = ObjectAccessor::GetCreature(*me, ZarjiraGUID))
                        {
                            AttackStart(zarjira);

                            for (auto& guid : FriendlyGUIDs)
                                if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                                    creature->AI()->AttackStart(zarjira);
                        }
                        break;
                    case EVENT_SHOOT:
                        DoCastVictim(SPELL_SHOOT);
                        events.ScheduleEvent(EVENT_SHOOT, urand(2000, 2500));
                        break;
                    case EVENT_SHADOW_SHOCK:
                        DoCastVictim(SPELL_SHADOW_SHOCK);
                        events.ScheduleEvent(EVENT_SHADOW_SHOCK, urand(8000, 10000));
                        break;
                    case EVENT_OUTRO_1:
                        Talk(SAY_OUTRO_1);
                        events.ScheduleEvent(EVENT_OUTRO_2, 7000);
                        break;
                    case EVENT_OUTRO_2:
                        Talk(SAY_OUTRO_2);
                        events.ScheduleEvent(EVENT_OUTRO_3, 10000);
                        break;
                    case EVENT_OUTRO_3:
                        Talk(SAY_OUTRO_3);
                        events.ScheduleEvent(EVENT_OUTRO_4, 10000);
                        break;
                    case EVENT_OUTRO_4:
                        me->GetMotionMaster()->MoveSplinePath(1);
                        me->DespawnOrUnsummon(me->GetSplineDuration() + 10000);
                        break;
                }
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            if (summoned->GetEntry() == NPC_ZARJIRA)
            {
                if (Creature* vanira = ObjectAccessor::GetCreature(*me, FriendlyGUIDs[0]))
                {
                    vanira->AttackStop();
                    vanira->StopMoving();
                    vanira->AI()->Talk(1);
                    vanira->GetMotionMaster()->MoveSplinePoint(VaniraMP, 0.0f, false);
                    vanira->m_Events.AddEvent(new DelayEventDoAction(vanira, 1), vanira->m_Events.CalculateTime(vanira->GetSplineDuration() + 200));
                }

                events.Reset();
                events.ScheduleEvent(EVENT_OUTRO_1, 3000);
            }
        }

        bool CanAIAttack(Unit const* unit) const override
        {
            if (unit->GetEntry() == NPC_ZARJIRA)
                return true;

            return false;
        }

    private:
        bool EventInProgress;
        EventMap events;
        GuidVector FriendlyGUIDs;
        ObjectGuid ZarjiraGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

struct npc_zarjira : public CreatureScript
{
    npc_zarjira() : CreatureScript("npc_zarjira") { }

    enum
    {
        NPC_FIRE_OF_THE_SEAS        = 38542,
        SPELL_FROSTBOLT             = 46987,
        SPELL_SUMMON_MANIFESTATION  = 71997,
        SPELL_DELUGE_OF_SHADOW      = 72044,
        SPELL_FROST_SURGE           = 73014,
        SPELL_FREEZING_BURST        = 73297,

        EVENT_FROSTBOLT             = 3,
        EVENT_MANIFESTATION         = 4,
        EVENT_FIRES                 = 5,
        EVENT_FREEZING_BURST        = 6,

        SAY_INTRO                   = 1,
        SAY_FIRES                   = 2,
    };

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), zuniMoved(false), freezingBurst(false) { }

        void Reset()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void AttackStart(Unit* who)
        {
            ScriptedAI::AttackStartNoMove(who);
        }

        void DoAction(int32 action)
        {
            if (action == 1)
                events.ScheduleEvent(EVENT_INTRO, 12000);
            else
            {
                if (Creature* zuni = me->FindNearestCreature(NPC_ZUNI, 100.0f))
                    zuni->RemoveAurasDueToSpell(73004);

                if (Creature* zuni = me->FindNearestCreature(NPC_VANIRA, 100.0f))
                    zuni->RemoveAurasDueToSpell(73004);

                Talk(SAY_FIRES);
                if (Creature* voljin = me->FindNearestCreature(NPC_VOLJIN, 30.0f))
                    voljin->InterruptNonMeleeSpells(true);
                me->RemoveAurasDueToSpell(SPELL_DELUGE_OF_SHADOW);
                Talk(1);
            }
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!zuniMoved && me->HealthBelowPctDamaged(10, damage))
            {
                zuniMoved = true;
                if (Creature* zuni = me->FindNearestCreature(NPC_ZUNI, 100.0f))
                {
                    zuni->AI()->Talk(0);
                    zuni->AI()->Reset();
                    zuni->InterruptNonMeleeSpells(true);
                    zuni->AttackStop();
                    zuni->StopMoving();
                    zuni->GetMotionMaster()->MoveSplinePoint(ZuniMP, 0.0f, false);
                }
            }

            if (!freezingBurst && me->HealthBelowPctDamaged(50, damage))
            {
                freezingBurst = true;
                events.DelayEvents(6000);
                events.ScheduleEvent(EVENT_FREEZING_BURST, 100);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FROSTBOLT, 0);
            events.ScheduleEvent(EVENT_MANIFESTATION, 10000);
        }

        void UpdateAI(uint32 diff)
        {
            UpdateVictim();

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                    case EVENT_INTRO:
                        Talk(0);
                        break;
                    case EVENT_FROSTBOLT:
                        if (me->GetPower(POWER_MANA) <= me->GetMaxPower(POWER_MANA) / 4)
                            me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));

                        DoCastVictim(SPELL_FROSTBOLT);
                        events.ScheduleEvent(EVENT_FROSTBOLT, urand(2500, 3000));
                        break;
                    case EVENT_MANIFESTATION:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            target->CastSpell(target, SPELL_SUMMON_MANIFESTATION, true);

                        events.ScheduleEvent(EVENT_MANIFESTATION, urand(10000, 15000));
                        break;
                    case EVENT_FREEZING_BURST:
                        DoCast(SPELL_FREEZING_BURST);
                        events.ScheduleEvent(EVENT_FIRES, 3000);
                        break;
                    case EVENT_FIRES:
                        {
                            if (Creature* creature = me->FindNearestCreature(NPC_VOLJIN, 30.0f))
                            {
                                creature->InterruptNonMeleeSpells(true);
                                creature->CastSpell(me, SPELL_DELUGE_OF_SHADOW);
                            }

                            std::list<Creature*> fires;
                            me->GetCreatureListWithEntryInGrid(fires, NPC_FIRE_OF_THE_SEAS, 30.0f);

                            for (auto fire : fires)
                            {
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                fire->CastSpell(fire, SPELL_FIRES, true);
                                fire->CastSpell(me, SPELL_FIRES_BEAM, true);
                            }
                        }
                        break;
                }
            }
        }

        bool CanAIAttack(Unit const* unit) const override
        {
            if (unit->GetEntry() == NPC_VOLJIN)
                return true;

            return false;
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCast(me, SPELL_FROST_SURGE, true);
        }

    private:
        EventMap events;
        bool zuniMoved;
        bool freezingBurst;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

struct npc_vanira_ancient_enemy : public CreatureScript
{
    npc_vanira_ancient_enemy() : CreatureScript("npc_vanira_ancient_enemy") { }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_ANCIENT_ENEMY) == QUEST_STATUS_COMPLETE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, VANIRA_GOSSIP, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(15458, creature->GetGUID());
        }

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        creature->CastSpell(player, 73949, true);
        return true;
    }
    
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            EVENT_TALK_1            = 1,
            EVENT_TALK_2,
            EVENT_TALK_3,

            EVENT_LIGHTNING_BOLT,
            
            SPELL_LIGHTNING_BOLT    = 73254
        };

        void EnterEvadeMode() override { }

        void DoAction(int32 action) override
        {
            events.Reset();
            me->SetStandState(UNIT_STAND_STATE_SIT);
            events.ScheduleEvent(EVENT_TALK_1, 35000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 6000);
        }

        void UpdateAI(uint32 diff) override
        {
            UpdateVictim();

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_TALK_1:
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        Talk(2);
                        events.ScheduleEvent(EVENT_TALK_2, 10000);
                        break;
                    case EVENT_TALK_2:
                        Talk(3);
                        events.ScheduleEvent(EVENT_TALK_3, 10000);
                        break;
                    case EVENT_TALK_3:
                        Talk(4);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                    case EVENT_LIGHTNING_BOLT:
                        DoCastVictim(SPELL_LIGHTNING_BOLT);
                        events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 8000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        bool CanAIAttack(Unit const* unit) const override
        {
            if (unit->GetEntry() == NPC_ZARJIRA)
                return true;

            return false;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

struct npc_zuni_ancient_enemy : public CreatureScript
{
    npc_zuni_ancient_enemy() : CreatureScript("npc_zuni_ancient_enemy") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            EVENT_LIGHTNING_BOLT        = 1,

            SPELL_LIGHTNING_BOLT        = 73254
        };

        void InitializeAI() override
        {
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 52875);
            me->SetStandState(UNIT_STAND_STATE_SIT);
        }
        
        void Reset() override
        {
            events.Reset();
        }

        void AttackStart(Unit* who) override
        {
            ScriptedAI::AttackStartNoMove(who);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
        }

        void EnterEvadeMode() override
        {
            events.Reset();
        }

        void UpdateAI(uint32 diff) override
        {
            UpdateVictim();

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_LIGHTNING_BOLT:
                        DoCastVictim(SPELL_LIGHTNING_BOLT);
                        events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 5000);
                        break;
                }
            }
        }

        bool CanAIAttack(Unit const* unit) const override
        {
            if (unit->GetEntry() == NPC_ZARJIRA)
                return true;

            return false;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

struct npc_fire_of_the_seas : public CreatureScript
{
    npc_fire_of_the_seas() : CreatureScript("npc_fire_of_the_seas") { }

    enum
    {
        SPELL_STAMP_OUT_FIRES       = 73296
    };

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_STAMP_OUT_FIRES)
            {
                me->RemoveAllAuras();
                me->InterruptNonMeleeSpells(true);
                if (Creature* zarjira = me->FindNearestCreature(NPC_ZARJIRA, 30.0f))
                    if (!zarjira->HasAura(SPELL_FIRES_BEAM))
                        zarjira->AI()->DoAction(2);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl (creature);
    }
};

enum
{
    SPELL_FORCECAST_RIDE_RAPTOR             = 70926,
    SPELL_RIDE_RAPTOR                       = 70925,
    SPELL_RAPTOR_ROPE_THROW                 = 70918,
    SPELL_RAPTOR_ROPE_TIGHTEN               = 70919,
    SPELL_RAPTOR_LASSO_CREDIT               = 70943,
    SPELL_RAPTOR_TURNIN_CREDIT              = 70941,

    NPC_SWIFTCLAW                           = 37989,
    NPC_SWIFTCLAW_SUMMONED                  = 38002
};

class npc_raptor_rope_bunny : public CreatureScript
{
public:
    npc_raptor_rope_bunny() : CreatureScript("npc_raptor_rope_bunny") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            if (Creature* swiftclaw = me->FindNearestCreature(NPC_SWIFTCLAW, 20.0f))
            {
                me->SummonCreature(NPC_SWIFTCLAW_SUMMONED, swiftclaw->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 90000);
                swiftclaw->DespawnOrUnsummon();
            }

            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_RAPTOR_ROPE_THROW, summoner->GetGUID(), ObjectGuid::Empty, true), me->m_Events.CalculateTime(1000));
            DoCast(summoner, SPELL_RAPTOR_ROPE_TIGHTEN, true);
            DoCast(summoner, SPELL_RAPTOR_LASSO_CREDIT, true);
            summoner->m_Events.AddEvent(new DelayEventCastSpell(summoner, SPELL_RIDE_RAPTOR, ObjectGuid::Empty, ObjectGuid::Empty, true), summoner->m_Events.CalculateTime(1000));
            summoner->m_Events.AddEvent(new DelayEventRemoveAura(summoner, SPELL_RAPTOR_ROPE_TIGHTEN), summoner->m_Events.CalculateTime(1000));
            summoner->m_Events.AddEvent(new DelayEventRemoveAura(summoner, SPELL_RAPTOR_ROPE_THROW), summoner->m_Events.CalculateTime(2000));
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class at_echo_isles_raptor_end : public AreaTriggerScript
{
public:
    at_echo_isles_raptor_end() : AreaTriggerScript("at_echo_isles_raptor_end") { }

private:

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
    {
        if (player->HasAura(70925))
        {
            if (Unit* raptor = player->GetVehicleBase())
            {
                raptor->GetVehicleKit()->RemoveAllPassengers();
                raptor->ToCreature()->DespawnOrUnsummon(1000);
                raptor->CastSpell(player, SPELL_RAPTOR_TURNIN_CREDIT);
            }
        }

        return true;
    }
};

class spell_ride_named_raptor : public SpellScriptLoader
{
public:
    spell_ride_named_raptor() : SpellScriptLoader("spell_ride_named_raptor") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Creature* target = GetTarget()->ToCreature();

            if (!target)
                return;

            if (target->GetDistance(-1307.752f, -5449.578f, 14.669f) > 20.0f)
                target->DespawnOrUnsummon(1000);
            else
            {
                target->GetMotionMaster()->MoveRandom(10.0f);
                target->DespawnOrUnsummon(10000);
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

void AddSC_echo_isles()
{
    new npc_generic_darkspear_novice();
    new npc_tiki_target_troll();
    new npc_darkspear_jailor();
    new npc_captive_spitescale_scout();
    new npc_lost_bloodtalon_hatchling();
    new spell_bloodtalon_whistle();
    new npc_bloodtalon_thrasher();
    //new veh_bloodtalon_thrasher();
    new npc_tortunga();
    new npc_voljin_ancient_enemy();
    new npc_zarjira();
    new npc_vanira_ancient_enemy();
    new npc_zuni_ancient_enemy();
    new npc_fire_of_the_seas();
    new npc_raptor_rope_bunny();
    new at_echo_isles_raptor_end();
    new spell_ride_named_raptor();
    new npc_jornun();
}

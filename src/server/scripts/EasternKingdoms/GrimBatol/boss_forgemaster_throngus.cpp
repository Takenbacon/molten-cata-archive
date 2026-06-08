#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "grim_batol.h"

enum eSpells
{
};

enum eCreatures
{
};

enum eScriptTexts
{
};

enum eEvents
{
    EVENT_MIGHTY_STOMP                   = 1,
    EVENT_PICK_WEAPON                    = 2,
    // Mace
    EVENT_REMOVE_WEAPON                  = 3,
    EVENT_IMPALING_SLAM                  = 4,
    // Shield
    EVENT_PERSONAL_PHALANX               = 5,
    EVENT_FLAMING_SHIELD                 = 6,
    // Swords
    EVENT_DISORIENTING_ROAR              = 7,

    EVENT_CAVE_IN                        = 1,
};

enum eActions
{
    ACTION_SHIELD                        = 1,
    ACTION_SWORDS                        = 2,
    ACTION_MACE                          = 3,
};

const Position ArcherSpawnPos[62]=
{
    {-543.073f, -451.479f, 289.154f, 2.72271f}, {-546.080f, -451.472f, 288.855f, 2.72271f},
    {-523.615f, -452.345f, 285.300f, 2.72271f}, {-525.828f, -452.465f, 285.517f, 2.72271f},
    {-520.891f, -452.274f, 285.272f, 2.72271f}, {-518.703f, -452.250f, 284.729f, 2.72271f},
    {-540.943f, -453.571f, 303.063f, 2.72271f}, {-523.597f, -452.165f, 309.956f, 2.72271f},
    {-543.427f, -453.608f, 302.266f, 2.72271f}, {-525.708f, -452.318f, 310.297f, 2.72271f},
    {-545.891f, -453.646f, 302.612f, 2.72271f}, {-521.302f, -452.200f, 310.278f, 2.72271f},
    {-548.174f, -453.688f, 302.668f, 2.72271f}, {-518.858f, -452.290f, 310.676f, 2.72271f},
    {-547.597f, -452.809f, 318.550f, 2.72271f}, {-524.445f, -451.677f, 329.577f, 2.72271f},
    {-520.017f, -451.661f, 330.058f, 2.72271f}, {-483.160f, -470.828f, 281.769f, 3.61283f},
    {-481.832f, -471.639f, 281.610f, 2.72271f}, {-482.087f, -472.413f, 295.425f, 2.72271f},
    {-479.745f, -474.528f, 281.594f, 2.72271f}, {-480.667f, -471.828f, 310.251f, 2.72271f},
    {-478.004f, -475.998f, 281.434f, 2.72271f}, {-479.245f, -475.066f, 295.590f, 2.72271f},
    {-470.031f, -482.127f, 282.040f, 2.72271f}, {-468.462f, -483.656f, 281.995f, 2.72271f},
    {-469.026f, -482.847f, 301.069f, 2.72271f}, {-466.785f, -485.451f, 282.108f, 2.72271f},
    {-465.012f, -486.996f, 281.928f, 2.72271f}, {-465.833f, -485.896f, 300.918f, 2.72271f},
    {-465.905f, -483.983f, 316.231f, 2.72271f}, {-464.533f, -485.375f, 316.313f, 2.72271f},
    {-547.076f, -610.227f, 310.859f, 2.72271f}, {-544.788f, -610.231f, 309.769f, 2.72271f},
    {-546.920f, -608.479f, 285.117f, 2.72271f}, {-542.323f, -610.231f, 310.871f, 2.72271f},
    {-544.769f, -608.866f, 285.015f, 2.72271f}, {-539.750f, -610.229f, 309.862f, 2.72271f},
    {-542.123f, -608.917f, 285.342f, 2.72271f}, {-540.085f, -608.809f, 285.324f, 2.72271f},
    {-524.939f, -607.733f, 301.925f, 2.72271f}, {-522.521f, -607.620f, 302.141f, 2.72271f},
    {-523.102f, -609.320f, 289.274f, 2.72271f}, {-519.021f, -607.363f, 317.739f, 2.72271f},
    {-520.021f, -607.413f, 302.410f, 2.72271f}, {-519.837f, -609.325f, 289.354f, 2.72271f},
    {-517.830f, -607.542f, 302.904f, 2.72271f}, {-483.504f, -593.167f, 281.818f, 2.72271f},
    {-482.375f, -591.776f, 298.303f, 2.72271f}, {-481.132f, -591.469f, 320.144f, 2.72271f},
    {-480.688f, -590.476f, 298.060f, 2.72271f}, {-481.486f, -591.483f, 282.056f, 2.72271f},
    {-479.712f, -589.507f, 282.164f, 2.72271f}, {-478.045f, -587.844f, 282.410f, 2.72271f},
    {-473.120f, -580.653f, 314.492f, 2.72271f}, {-472.972f, -579.115f, 297.480f, 2.72271f},
    {-471.496f, -577.592f, 297.592f, 2.72271f}, {-470.205f, -577.821f, 313.872f, 2.72271f},
    {-469.936f, -579.016f, 284.030f, 2.72271f}, {-469.509f, -575.542f, 298.008f, 2.72271f},
    {-467.627f, -576.715f, 283.698f, 2.72271f}, {-468.009f, -573.976f, 297.406f, 2.72271f},
};

class boss_forgemaster_throngus: public CreatureScript
{
public:
    boss_forgemaster_throngus() : CreatureScript("boss_forgemaster_throngus") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_forgemaster_throngusAI (creature);
    }

    struct boss_forgemaster_throngusAI : public ScriptedAI
    {
        boss_forgemaster_throngusAI(Creature *creature) : ScriptedAI(creature), summons(me)
        {
            instance = me->GetInstanceScript();
        }

        InstanceScript* instance;
        SummonList summons;
        EventMap events;

        void Reset()
        {
            if (instance)
                instance->SetData(DATA_FORGEMASTER_THRONGUS, NOT_STARTED);

            me->SetReactState(REACT_AGGRESSIVE);
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
            summons.DespawnAll();
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/)
        {
            if (instance)
                instance->SetData(DATA_FORGEMASTER_THRONGUS, IN_PROGRESS);

            for (int i = 0; i < 62; ++i)
                if (Creature* archer = me->SummonCreature(40197, ArcherSpawnPos[i]))
                    archer->SetInCombatWithZone();

            Talk(4);
            events.ScheduleEvent(EVENT_MIGHTY_STOMP, urand(2000, 5000));
            events.ScheduleEvent(EVENT_PICK_WEAPON, 2000);
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
        }

        void JustSummoned(Creature* summoned)
        {
            switch (summoned->GetEntry())
            {
                case 48711:
                    summoned->SetInCombatWithZone();
                    summoned->CastSpell(summoned, 90752, true);
                    break;
                case 40255:
                    me->StopMoving();
                    me->SetFacingTo(me->GetAngle(summoned));
                    me->CastSpell(summoned, 75071, false);
                    break;
            }

            summons.Summon(summoned);
        }

        void DoAction(int32 action)
        {
            switch (action)
            {
                case ACTION_SHIELD:
                    {
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->CastSpell(me, 94588, false);
                        me->CastSpell(me, 74908, false);
                        me->CastSpell(me, 74946, false);
                        events.ScheduleEvent(EVENT_PERSONAL_PHALANX, 1000);
                        events.CancelEvent(EVENT_MIGHTY_STOMP);
                        Talk(0);
                        Talk(7);

                        if (IsHeroic())
                            events.ScheduleEvent(EVENT_FLAMING_SHIELD, 2000);
                    }
                    break;
                case ACTION_SWORDS:
                    {
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 64435);
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 64435);
                        events.ScheduleEvent(EVENT_DISORIENTING_ROAR, urand(3000, 7000));
                        me->CastSpell(me, 74981, false);
                        Talk(1);
                        Talk(8);

                        if (IsHeroic())
                            me->CastSpell(me, 90759, false);
                    }
                    break;
                case ACTION_MACE:
                    Talk(2);
                    Talk(9);
                    me->CastSpell(me, 90729, false);
                    me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 49737);
                    events.ScheduleEvent(EVENT_IMPALING_SLAM, 5000);
                    break;
            }
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(5);
        }

        void JustDied(Unit* /*killer*/)
        {
            if (instance)
                instance->SetData(DATA_FORGEMASTER_THRONGUS, DONE);

            Talk(6);
            summons.DespawnAll();
            events.Reset();
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING) && !me->GetUInt32Value(UNIT_CHANNEL_SPELL))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_PICK_WEAPON:
                        me->CastSpell(me, 75000, false);
                        events.ScheduleEvent(EVENT_REMOVE_WEAPON, 30000);
                        break;
                    case EVENT_REMOVE_WEAPON:
                        me->RemoveAura(90819);
                        me->CastStop();
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
                        events.Reset();
                        events.ScheduleEvent(EVENT_PICK_WEAPON, 3000);
                        events.ScheduleEvent(EVENT_MIGHTY_STOMP, urand(3000, 7000));
                        break;
                    case EVENT_IMPALING_SLAM:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -82864))
                            {
                                me->CastSpell(target, 90756, false);
                                me->AddAura(82864, target);
                                me->getThreatManager().resetAllAggro();
                                AttackStart(target);
                                Talk(3);
                            }

                            events.ScheduleEvent(EVENT_IMPALING_SLAM, urand(10000, 15000));
                        }
                        break;
                    case EVENT_PERSONAL_PHALANX:
                        me->CastSpell((Unit*)NULL, 74914, false);
                        events.ScheduleEvent(EVENT_PERSONAL_PHALANX, 9000);
                        break;
                    case EVENT_FLAMING_SHIELD:
                        me->CastSpell(me, 90819, true);
                        break;
                    case EVENT_DISORIENTING_ROAR:
                        me->CastSpell((Unit*)NULL, 90737, false);
                        events.ScheduleEvent(EVENT_DISORIENTING_ROAR, urand(10000, 20000));
                        break;
                    case EVENT_MIGHTY_STOMP:
                        me->CastSpell(me, 74984, false);
                        events.ScheduleEvent(EVENT_MIGHTY_STOMP, urand(7000, 21000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_mighty_stomp : public CreatureScript
{
public:
    npc_mighty_stomp() : CreatureScript("npc_mighty_stomp") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_mighty_stompAI (creature);
    }

    struct npc_mighty_stompAI : public ScriptedAI
    {
        npc_mighty_stompAI(Creature* creature) : ScriptedAI(creature)
        {
            me->CastSpell(me, 74987, false);
            me->SetInCombatWithZone();
            me->DespawnOrUnsummon(30000);
            events.ScheduleEvent(EVENT_CAVE_IN, 2000);
        }

        EventMap events;

        void UpdateAI(uint32 diff)
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_CAVE_IN)
                me->CastSpell(me, 74990, true);
        }
    };
};

class spell_pick_weapon : public SpellScriptLoader
{
    public:
        spell_pick_weapon() : SpellScriptLoader("spell_pick_weapon") { }

        class spell_pick_weapon_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pick_weapon_SpellScript)

            void SelectWeapon(SpellEffIndex /*effIndex*/)
            {
                if (Creature* throngus = GetCaster()->ToCreature())
                    throngus->AI()->DoAction(urand(ACTION_SHIELD, ACTION_MACE));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_pick_weapon_SpellScript::SelectWeapon, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_pick_weapon_SpellScript();
        }
};

void AddSC_boss_forgemaster_throngus()
{
    new boss_forgemaster_throngus();
    new npc_mighty_stomp();

    new spell_pick_weapon();
}

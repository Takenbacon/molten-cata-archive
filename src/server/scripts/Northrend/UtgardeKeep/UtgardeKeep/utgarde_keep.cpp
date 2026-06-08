/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "ScriptedCreature.h"
#include "utgarde_keep.h"

uint32 ForgeSearch[3] =
{
    GO_GLOWING_ANVIL_1,
    GO_GLOWING_ANVIL_2,
    GO_GLOWING_ANVIL_3
};

class npc_dragonflayer_forge_master : public CreatureScript
{
public:
    npc_dragonflayer_forge_master() : CreatureScript("npc_dragonflayer_forge_master") { }

    struct npc_dragonflayer_forge_masterAI : public ScriptedAI
    {
        npc_dragonflayer_forge_masterAI(Creature* creature) : ScriptedAI(creature)
        {
            _instance = creature->GetInstanceScript();
            _forgeId = 0;

            burningBrandTimer = urand(5000, 7000);
            cauterizeTimer = urand(10000, 15000);
        }

        enum Spells
        {
            SPELL_BURNING_BRAND         = 43757,
            H_SPELL_BURNING_BRAND       = 59601,
            SPELL_CAUTERIZE             = 43930
        };

        void InitializeAI() override
        {
            Reset();
            JustReachedHome();
        }

        void JustReachedHome() override
        {
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_CUSTOM_SPELL_01);
        }

        void Reset() override
        {
            if (!_forgeId)
                _forgeId = GetForgeMasterType();

            if (!me->IsAlive())
                return;

            if (_forgeId)
                _instance->SetData(DATA_FORGE_1 + _forgeId - 1, NOT_STARTED);

            burningBrandTimer = urand(5000, 7000);
            cauterizeTimer = urand(10000, 15000);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (!_forgeId)
                _forgeId = GetForgeMasterType();

            if (_forgeId)
                _instance->SetData(DATA_FORGE_1 + _forgeId - 1, DONE);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            if (!_forgeId)
                _forgeId = GetForgeMasterType();

            if (_forgeId)
                _instance->SetData(DATA_FORGE_1 + _forgeId - 1, IN_PROGRESS);

            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (burningBrandTimer <= diff)
            {
                DoCast(IsHeroic() ? H_SPELL_BURNING_BRAND : SPELL_BURNING_BRAND);
                burningBrandTimer = urand(5000, 12000);
            }
            else
                burningBrandTimer -= diff;

            if (cauterizeTimer <= diff)
            {
                DoCast(SPELL_CAUTERIZE);
                cauterizeTimer = urand(20000, 25000);
            }
            else
                cauterizeTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint8 GetForgeMasterType()
        {
            float diff = 30.0f;
            uint8 id = 0;

            for (uint8 i = 0; i < 3; ++i)
                if (GameObject* go = me->FindNearestGameObject(ForgeSearch[i], 30))
                    if (me->IsWithinDist(go, diff, false))
                    {
                        id = i + 1;
                        diff = me->GetDistance2d(go);
                    }

            return id > 0 && id < 4 ? id : 0;
        }

        InstanceScript* _instance;
        uint8 _forgeId;
        uint32 burningBrandTimer;
        uint32 cauterizeTimer;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetUtgardeKeepAI<npc_dragonflayer_forge_masterAI>(creature);
    }
};

class npc_dark_ranger_marrah : public CreatureScript
{
public:
    npc_dark_ranger_marrah() : CreatureScript("npc_dark_ranger_marrah") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), moved(false)
        {
            me->SetSightDistance(80.0f);
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!moved && who->GetTypeId() == TYPEID_PLAYER)
            {
                moved = true;
                me->GetMotionMaster()->MoveSplinePoint(183.8520f, -76.5011f, 15.8428f, 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, 0), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }
        }

        void DoAction(int32 /*action*/)
        {
            me->RemoveAurasDueToSpell(34189); // Stealth
        }

        bool moved;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class spell_ticking_time_bomb : public SpellScriptLoader
{
public:
    spell_ticking_time_bomb() : SpellScriptLoader("spell_ticking_time_bomb") { }

    class spell_ticking_time_bomb_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_ticking_time_bomb_AuraScript);

        enum TickingTimeBomb
        {
            SPELL_TICKING_TIME_BOMB_EXPLODE = 59687
        };

        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_TICKING_TIME_BOMB_EXPLODE))
                return false;
            return true;
        }

        void HandleOnEffectRemove(AuraEffect const* /* aurEff */, AuraEffectHandleModes /* mode */)
        {
            if (GetCaster() == GetTarget())
                GetTarget()->CastSpell(GetTarget(), SPELL_TICKING_TIME_BOMB_EXPLODE, true);
        }

        void Register() override
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_ticking_time_bomb_AuraScript::HandleOnEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_ticking_time_bomb_AuraScript();
    }
};

enum Fixate
{
    SPELL_FIXATE_TRIGGER = 40415
};

class spell_fixate : public SpellScriptLoader
{
    public:
        spell_fixate() : SpellScriptLoader("spell_fixate") { }

        class spell_fixate_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_fixate_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_FIXATE_TRIGGER))
                    return false;

                return true;
            }

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                GetHitUnit()->CastSpell(GetCaster(), SPELL_FIXATE_TRIGGER, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_fixate_SpellScript::HandleScriptEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_fixate_SpellScript();
        }
};

enum Action
{
    ACTION_DRAKE_MOVE           = 1,
    ACTION_DRAKE_REACHED        = 2
};

class at_utgarde_keep_proto_drake_rider : public AreaTriggerScript
{
public:
    at_utgarde_keep_proto_drake_rider() : AreaTriggerScript("at_utgarde_keep_proto_drake_rider") { }

private:
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
    {
        if (Creature* drake = player->FindNearestCreature(24083, 100.0f))
            drake->AI()->DoAction(ACTION_DRAKE_MOVE);

        return false;
    }
};

class npc_utgarde_keep_proto_drake_rider : public CreatureScript
{
    public:
        npc_utgarde_keep_proto_drake_rider() : CreatureScript("npc_utgarde_keep_proto_drake_rider") { }

        struct npc_enslaved_proto_drakeAI : public ScriptedAI
        {
            npc_enslaved_proto_drakeAI(Creature* creature) : ScriptedAI(creature), moved(false) { }

            enum EnslavedProtoDrake
            {
                EVENT_REND              = 1,
                EVENT_FLAME_BREATH      = 2,
                EVENT_KNOCKAWAY         = 3,

                SPELL_REND              = 43931,
                SPELL_FLAME_BREATH      = 50653,
                SPELL_KNOCK_AWAY        = 49722,

                PATH_FLY_DOWN           = 1
            };

            void Reset() override
            {
                _events.Reset();
                me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _events.ScheduleEvent(EVENT_REND, urand(2000, 3000));
                _events.ScheduleEvent(EVENT_FLAME_BREATH, urand(5500, 7000));
                _events.ScheduleEvent(EVENT_KNOCKAWAY, urand(3500, 6000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DRAKE_MOVE && !moved)
                {
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveSplinePath(PATH_FLY_DOWN, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DRAKE_REACHED), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    moved = true;
                }
                else if (action == ACTION_DRAKE_REACHED)
                {
                    me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->SetHomePosition(me->GetPosition());
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventid = _events.ExecuteEvent())
                {
                    switch (eventid)
                    {
                        case EVENT_REND:
                            DoCast(SPELL_REND);
                            _events.ScheduleEvent(EVENT_REND, urand(15000, 20000));
                            break;
                        case EVENT_FLAME_BREATH:
                            DoCast(SPELL_FLAME_BREATH);
                            _events.ScheduleEvent(EVENT_FLAME_BREATH, urand(11000, 12000));
                            break;
                        case EVENT_KNOCKAWAY:
                            DoCast(SPELL_KNOCK_AWAY);
                            _events.ScheduleEvent(EVENT_KNOCKAWAY, urand(7000, 8500));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            bool moved;
            EventMap _events;

        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_enslaved_proto_drakeAI(creature);
        }
};

void AddSC_utgarde_keep()
{
    new at_utgarde_keep_proto_drake_rider();
    new npc_dragonflayer_forge_master();
    new npc_utgarde_keep_proto_drake_rider();
    new npc_dark_ranger_marrah();
    new spell_ticking_time_bomb();
    new spell_fixate();
}

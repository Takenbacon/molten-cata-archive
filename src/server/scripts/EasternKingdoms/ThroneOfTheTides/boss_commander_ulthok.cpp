/*
 * Copyright (C) 2011-2012 Project SkyFire <http://www.projectskyfire.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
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

#include "throne_of_the_tides.h"
#include "CreatureTextMgr.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "Util.h"
#include "Vehicle.h"

enum eUlthokYells
{
    SAY_AGGRO,
    SAY_AGGRO_WHISP,
    SAY_DEATH,
    SAY_DEATH_WHISP
};

enum eUlthokSpells
{
    SPELL_CURSE_OF_FATIGUE      = 76094,
    // Normal
    SPELL_DARK_FISSURE          = 76047,
    SPELL_ENRAGE                = 76100,
    SPELL_SQUEEZE               = 76026,
    // Heroic
    SPELL_SQUEEZE_H             = 91484,
    SPELL_DARK_FISSURE_H        = 96311,
    // Needs implementation
    SPELL_SQUEEZE_VEHICLE       = 76038,
    SPELL_JUMP_IMPACT           = 76018
};

class boss_commander_ulthok : public CreatureScript
{
    enum
    {
        EVENT_NONE,
        EVENT_CURSE_OF_FATIGUE,
        EVENT_DARK_FISSURE,
        EVENT_ENRAGE,
        EVENT_SQUEEZE,
        EVENT_SQUEEZE_KNOCKBACK
    };

    struct boss_commander_ulthokAI : public BossAI
    {
        boss_commander_ulthokAI(Creature* creature) : BossAI(creature, DATA_COMMANDER_ULTHOK_EVENT)
        {
            creature->SetVisible(false);
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
            creature->SetReactState(REACT_PASSIVE);
            me->SetHomePosition(54.11389f, 802.0451f, 805.761f, 3.18887f);
            init = false;
        }

        void Reset()
        {
            squeezeGUID.Clear();

            _Reset();
        }

        void TalkWhisper(uint32 id)
        {
            sCreatureTextMgr->SendChat(me, id, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_AREA, 0, TEAM_OTHER, false, NULL, false);
        }

        void SpellHitTarget(Unit* victim, const SpellInfo * spell)
        {
            if (spell->Id == DUNGEON_MODE<uint32>(SPELL_SQUEEZE, SPELL_SQUEEZE_H))
                victim->CastSpell(me, SPELL_SQUEEZE_VEHICLE, true);
        }

        void SpellHit(Unit* , const SpellInfo * spell)
        {
            if (spell->Id == SPELL_JUMP_IMPACT)
            {
                if (GameObject * go = me->FindNearestGameObject(GO_ULTHOK_CORAL, 30.0f))
                {
                    go->SetGoState(GO_STATE_ACTIVE);
                    go->Delete();
                }
                me->SetCanFly(false);
                me->SetDisableGravity(false);
            }
        }

        void JustDied(Unit* who)
        {
            me->SetHomePosition(54.11389f, 802.0451f, 805.761f, 3.18887f);
            Talk(SAY_DEATH);
            TalkWhisper(SAY_DEATH_WHISP);
            _JustDied();
        }

        void EnterCombat(Unit* Ent)
        {
            Talk(SAY_AGGRO);
            TalkWhisper(SAY_AGGRO_WHISP);
            events.ScheduleEvent(EVENT_CURSE_OF_FATIGUE, urand(13000, 14000));
            events.ScheduleEvent(EVENT_SQUEEZE, urand(15000, 18000));
            events.ScheduleEvent(EVENT_DARK_FISSURE, urand(7000, 8000));
            events.ScheduleEvent(EVENT_ENRAGE, urand(30000, 33000));
            _EnterCombat();
        }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply)
        {
            // TEMP disabled: knockback makes players stuck in the walls
            return;
            if (passenger && !apply)
            {
                const VehicleSeatEntry * seat = me->GetVehicleKit()->Seats.find(seatId)->second.SeatInfo;
                float x, y, z, o;
                me->GetPosition(x, y, z, o);

                float outX, outY, outZ, outO;

                if (o)
                    outO = Position::NormalizeOrientation(me->GetOrientation() + o);

                outX = me->GetPositionX() + seat->m_attachmentOffsetX * std::cos(o) - 0.8f * std::sin(o);
                outY = me->GetPositionY() + 0.8f * std::cos(o) + seat->m_attachmentOffsetX * std::sin(o);
                outZ = me->GetPositionZ() + seat->m_attachmentOffsetZ;

                passenger->setVehicleEjectPos(outX, outY, outZ, outO);
                passenger->SetDisableGravity(true);
                events.ScheduleEvent(EVENT_SQUEEZE_KNOCKBACK, 100);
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
                    case EVENT_CURSE_OF_FATIGUE:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_CURSE_OF_FATIGUE);
                        events.ScheduleEvent(EVENT_CURSE_OF_FATIGUE, urand(20000, 21000));
                        break;
                    case EVENT_DARK_FISSURE:
                        DoCastVictim(SPELL_DARK_FISSURE);
                        events.ScheduleEvent(EVENT_DARK_FISSURE, urand(20000, 22000));
                        break;
                    case EVENT_ENRAGE:
                        DoCast(SPELL_ENRAGE);
                        events.ScheduleEvent(EVENT_ENRAGE, urand(12000, 18000));
                        break;
                    case EVENT_SQUEEZE:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                        {
                            squeezeGUID = target->GetGUID();
                            DoCast(target, SPELL_SQUEEZE, false);
                            //events.ScheduleEvent(EVENT_SQUEEZE_KNOCKBACK, 6000);
                        }
                        events.ScheduleEvent(EVENT_SQUEEZE, urand(30000, 31000));
                        break;
                    case EVENT_SQUEEZE_KNOCKBACK:
                        if (Unit* target = me->GetUnit(*me, squeezeGUID))
                        {
                            target->SetDisableGravity(true);
                            target->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 15.0f, 15.0f);
                        }
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
        private:
            ObjectGuid squeezeGUID;
            bool init;
    };
public:
    boss_commander_ulthok() : CreatureScript("boss_commander_ulthok") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_commander_ulthokAI (creature);
    }
};

class spell_ulthok_dark_fissure : public SpellScriptLoader
{
    public:
        spell_ulthok_dark_fissure() : SpellScriptLoader("spell_ulthok_dark_fissure") { }

        class spell_ulthok_dark_fissureSpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ulthok_dark_fissureSpellScript)

            void FilterTargets(WorldObjectList &targetList)
            {
                if(Unit* caster = GetCaster())
                {
                    if(Aura * aura = caster->GetAura(91375))
                    {
                        uint8 stacks = aura->GetStackAmount();

                        WorldObjectList::iterator itr = targetList.begin();
                        while (itr != targetList.end())
                        {
                            if (*itr && ((*itr)->GetDistance(caster) > (int(3+ stacks * 0.35))))
                                itr = targetList.erase(itr);
                            else
                                ++itr;
                        }
                    }
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ulthok_dark_fissureSpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_ulthok_dark_fissureSpellScript();
        }
};

void AddSC_boss_ulthok()
{
    new boss_commander_ulthok();
    new spell_ulthok_dark_fissure();
}

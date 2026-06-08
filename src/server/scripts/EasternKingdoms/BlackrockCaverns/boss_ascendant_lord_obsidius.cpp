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

#include "ScriptPCH.h"
#include "blackrock_caverns.h"

enum Yells
{
    SAY_AGGRO,
    SAY_KILL,
    SAY_DEATH,
    SAY_TRANSFORM,
    EMOTE_TRANSFORM
};

enum Spells
{
    SPELL_STONE_BLOW            = 76185,
    SPELL_TWILIGHT_CORRUPTION   = 76188,
    SPELL_THUNDERCLAP           = 76186,
    SPELL_STOP_HEART            = 82393,

    SPELL_TRANSFORMATION_1      = 76200, // Scale
    SPELL_TRANSFORMATION_2      = 76242, // Unattackable
    SPELL_TRANSFORMATION_3      = 76274, // Stun

    SPELL_TRANSFORMATION_TRIG   = 76211
};

enum Events
{
    EVENT_STONE_BLOW        = 1,
    EVENT_TWILIGHT_CORRUPTION,
    EVENT_THUNDERCLAP
};

class boss_ascendant_lord_obsidius: public CreatureScript
{
    struct boss_ascendant_lord_obsidiusAI : public BossAI
    {
        boss_ascendant_lord_obsidiusAI(Creature* creature) : BossAI(creature, DATA_ASCENDANT_LORD_OBSIDIUS) { }

        void Reset()
        {
            stage = 0;

            if (!lShadows.empty())
                for (GuidVector::const_iterator itr = lShadows.begin(); itr != lShadows.end(); ++itr)
                    if (Creature * creature = me->GetCreature(*me, *itr))
                        if (creature->isDead())
                            creature->Respawn();
            _Reset();
        }

        void KilledUnit(Unit* /*victim*/)
        {
            Talk(SAY_KILL);
        }

        void EnterEvadeMode()
        {
            me->SetRegeneratingHealth(true);
            BossAI::EnterEvadeMode();
        }

        void JustDied(Unit* /*Kill*/)
        {
            if (!lShadows.empty())
                for (GuidVector::const_iterator itr = lShadows.begin(); itr != lShadows.end(); ++itr)
                    if (Creature * creature = me->GetCreature(*me, *itr))
                        creature->DisappearAndDie();

            Talk(SAY_DEATH);

            _JustDied();
        }

        void EnterCombat(Unit* who)
        {
            me->SetRegeneratingHealth(false);
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_STONE_BLOW, urand(15000, 25000));
            events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, urand(10000, 20000));
            if (IsHeroic())
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(12000, 18000));

            if (lShadows.empty())
            {
                std::list<Creature *> cList;
                me->GetCreatureListWithEntryInGrid(cList, NPC_SHADOW_OF_OBSIDIUS, 50.0f);
                if (!cList.empty())
                    for (std::list<Creature *>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                    {
                        lShadows.push_back((*itr)->GetGUID());
                        (*itr)->AddThreat(who, 1.0f);
                        (*itr)->Attack(who, true);
                        (*itr)->GetMotionMaster()->MoveChase(who);
                    }
            }
            else
            {
                for (GuidVector::const_iterator itr = lShadows.begin(); itr != lShadows.end(); ++itr)
                {
                    if (Creature* creature = me->GetCreature(*me, *itr))
                    {
                        creature->AddThreat(who, 1.0f);
                        creature->Attack(who, true);
                        creature->GetMotionMaster()->MoveChase(who);
                    }
                }
            }

            _EnterCombat();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (stage < 2 && me->HealthBelowPctDamaged(stage ? 33 : 66, damage))
            {
                ++stage;

                if (lShadows.empty())
                {
                    TC_LOG_ERROR("scripts", "Blackrock Caverns: Ascendant Lord Obsidius - Shadows not present on phase switch.");
                    return;
                }

                ObjectGuid guid = lShadows[urand(0, lShadows.size() - 1)];
                Creature * transformTarget = ObjectAccessor::GetCreature(*me, guid);
                if (!transformTarget)
                    return;

                float x, y, z, o;
                me->GetPosition(x, y, z, o);
                transformTarget->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                me->NearTeleportTo(x, y, z, o);

                me->StopMoving();
                transformTarget->StopMoving();

                me->CastSpell(transformTarget, SPELL_TRANSFORMATION_1, true);
                me->CastSpell(transformTarget, SPELL_TRANSFORMATION_2, true);
                me->CastSpell(transformTarget, SPELL_TRANSFORMATION_3, true);

                if (Unit* victim = me->GetVictim())
                {
                    DoStartMovement(victim);
                    transformTarget->GetMotionMaster()->MoveChase(victim);
                }

                Talk(SAY_TRANSFORM);
                Talk(EMOTE_TRANSFORM);
            }
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
            case EVENT_STONE_BLOW:
                DoCastVictim(SPELL_STONE_BLOW);
                events.ScheduleEvent(EVENT_STONE_BLOW, urand(20000, 25000));
                break;
            case EVENT_TWILIGHT_CORRUPTION:
                DoCast(SELECT_TARGET_RANDOM, SPELL_TWILIGHT_CORRUPTION, false, 0, 60.0f);
                events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, urand(20000, 25000));
                break;
            case EVENT_THUNDERCLAP:
                DoCast(me, SPELL_THUNDERCLAP);
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(20000, 25000));
                break;
            }
        }

        private:
            GuidVector lShadows;
            uint8 stage;
    };

public:
    boss_ascendant_lord_obsidius() : CreatureScript("boss_ascendant_lord_obsidius") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_ascendant_lord_obsidiusAI (creature);
    }
};

void AddSC_boss_ascendant_lord_obsidius()
{
    new boss_ascendant_lord_obsidius();
}

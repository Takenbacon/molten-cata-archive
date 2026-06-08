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
#include "oculus.h"
#include <numeric>

enum Spells
{
    SPELL_ARCANE_SHIELD                           = 53813, //Dummy --> Channeled, shields the caster from damage.
    SPELL_EMPOWERED_ARCANE_EXPLOSION              = 51110,
    H_SPELL_EMPOWERED_ARCANE_EXPLOSION            = 59377,
    SPELL_FROSTBOMB                               = 51103, //Urom throws a bomb, hitting its target with the highest aggro which inflict directly 650 frost damage and drops a frost zone on the ground. This zone deals 650 frost damage per second and reduce the movement speed by 35%. Lasts 1 minute.
    SPELL_SUMMON_MENAGERIE                        = 50476, //Summons an assortment of creatures and teleports the caster to safety.
    SPELL_SUMMON_MENAGERIE_2                      = 50495,
    SPELL_SUMMON_MENAGERIE_3                      = 50496,
    SPELL_TELEPORT                                = 51112, //Teleports to the center of Oculus
    SPELL_TIME_BOMB                               = 51121, //Deals arcane damage to a random player, and after 6 seconds, deals zone damage to nearby equal to the health missing of the target afflicted by the debuff.
    SPELL_TIME_BOMB_2                             = 59376,
    SPELL_EVOCATE                                 = 51602 // He always cast it on reset or after teleportation
};

enum Yells
{
    SAY_SUMMON_1                                  = 0,
    SAY_SUMMON_2                                  = 1,
    SAY_SUMMON_3                                  = 2,
    SAY_AGGRO                                     = 3,
    EMOTE_ARCANE_EXPLOSION                        = 4,
    SAY_ARCANE_EXPLOSION                          = 5,
    SAY_DEATH                                     = 6,
    SAY_PLAYER_KILL                               = 7
};

enum Creatures
{
    NPC_PHANTASMAL_CLOUDSCRAPER                   = 27645,
    NPC_PHANTASMAL_MAMMOTH                        = 27642,
    NPC_PHANTASMAL_WOLF                           = 27644,

    NPC_PHANTASMAL_AIR                            = 27650,
    NPC_PHANTASMAL_FIRE                           = 27651,
    NPC_PHANTASMAL_WATER                          = 27653,

    NPC_PHANTASMAL_MURLOC                         = 27649,
    NPC_PHANTASMAL_NAGAL                          = 27648,
    NPC_PHANTASMAL_OGRE                           = 27647
};

struct Summons
{
    uint32 entry[4];
};

static Summons Group[]=
{
    { {NPC_PHANTASMAL_CLOUDSCRAPER, NPC_PHANTASMAL_CLOUDSCRAPER, NPC_PHANTASMAL_MAMMOTH, NPC_PHANTASMAL_WOLF} },
    { {NPC_PHANTASMAL_AIR, NPC_PHANTASMAL_AIR, NPC_PHANTASMAL_WATER, NPC_PHANTASMAL_FIRE} },
    { {NPC_PHANTASMAL_OGRE, NPC_PHANTASMAL_OGRE, NPC_PHANTASMAL_NAGAL, NPC_PHANTASMAL_MURLOC} }
};

static uint32 TeleportSpells[]=
{
    SPELL_SUMMON_MENAGERIE, SPELL_SUMMON_MENAGERIE_2, SPELL_SUMMON_MENAGERIE_3
};

class DelayEventSummonMenagerie : public BasicEvent
{
public:
    DelayEventSummonMenagerie(Creature* me, uint32 entry, Position pos) : m_me(me), m_entry(entry), m_pos(pos) { }

    bool Execute(uint64, uint32) override
    {
        m_me->SummonCreature(m_entry, m_pos);
        return true;
    }

private:
    Creature* m_me;
    uint32 m_entry;
    Position m_pos;
};

class boss_urom : public CreatureScript
{
public:
    boss_urom() : CreatureScript("boss_urom") { }

    struct boss_uromAI : public BossAI
    {
        boss_uromAI(Creature* creature) : BossAI(creature, DATA_UROM), checkCombatTimer(0)
        {
            platform = 0;

            std::iota(std::begin(group), std::end(group), 0);
            std::random_shuffle(std::begin(group), std::end(group));
        }

        enum
        {
            EVENT_TELEPORT              = 1,
            EVENT_ARCANE_EXPLOSION,
            EVENT_TELEPORT_BACK,
            EVENT_ATTACK,
            EVENT_FROST_BOMB,
            EVENT_TIME_BOMB
        };

        void InitializeAI() override
        {
            Reset();
            JustReachedHome();
        }

        void JustReachedHome() override
        {
            me->CastSpell(me, SPELL_EVOCATE);
        }

        void Reset() override
        {
            me->GetMotionMaster()->MoveIdle();
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            _Reset();

            if (IsHeroic() && sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL) && !me->HasAura(SPELL_WEAR_CHRISTMAS_HAT))
                me->AddAura(SPELL_WEAR_CHRISTMAS_HAT, me);

            platform = 0;
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_DEFENSIVE);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            StartAttack();
        }

        void AttackStart(Unit* who) override
        {
            if (!who)
                return;

            if (me->GetPositionZ() > 518.63f)
                DoStartNoMovement(who);
            else
                BossAI::AttackStart(who);
        }

        void StartAttack()
        {
            me->InterruptNonMeleeSpells(false);

            if (platform > 2)
            {
                events.ScheduleEvent(EVENT_TELEPORT, urand(30000, 35000));
                events.ScheduleEvent(EVENT_FROST_BOMB, urand(5000, 8000));
                events.ScheduleEvent(EVENT_TIME_BOMB, urand(20000, 25000));

                Talk(SAY_AGGRO);
                return;
            }

            // summon guards and jump to next platform
            for (uint8 i = 0; i < 4; ++i)
            {
                Position pos = me->GetNearPosition(6.0f, float(i * M_PI_2));
                me->m_Events.AddEvent(new DelayEventSummonMenagerie(me, Group[group[platform]].entry[i], pos), me->m_Events.CalculateTime(3800), 0, DEFAULT_BASIC_EVENT_ID + i);
            }

            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

            Talk(platform);
            DoCast(TeleportSpells[platform]);

            if (platform == 2)
            {
                me->SetReactState(REACT_DEFENSIVE);
                checkCombatTimer = 0;
            }
            else
                checkCombatTimer = 10000;

            ++platform;
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_PLAYER_KILL);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_TELEPORT:
                    me->AttackStop();
                    me->GetMotionMaster()->MoveIdle();
                    SetCombatMovement(false);
                    lastPos = me->GetPosition();
                    DoCast(SPELL_TELEPORT);
                    me->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);
                    events.DelayEvents(10000);
                    events.ScheduleEvent(EVENT_TELEPORT, urand(30000, 35000));
                    events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 1100);
                    break;
                case EVENT_ARCANE_EXPLOSION:
                    Talk(EMOTE_ARCANE_EXPLOSION);
                    Talk(SAY_ARCANE_EXPLOSION);
                    me->SetDisableGravity(true);
                    me->RemoveAllAurasOnEvade();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    DoCastAOE(IsHeroic() ? H_SPELL_EMPOWERED_ARCANE_EXPLOSION : SPELL_EMPOWERED_ARCANE_EXPLOSION);
                    events.ScheduleEvent(EVENT_TELEPORT_BACK, IsHeroic() ? 6100 : 8100);
                    break;
                case EVENT_TELEPORT_BACK:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->NearTeleportTo(lastPos);
                    me->SetDisableGravity(false);
                    events.ScheduleEvent(EVENT_ATTACK, 500);
                    break;
                case EVENT_ATTACK:
                    me->ClearUnitState(UNIT_STATE_IGNORE_PATHFINDING);
                    SetCombatMovement(true);

                    if (me->GetVictim())
                    {
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                        AttackStart(me->GetVictim());
                    }
                    else if (Unit* target = me->SelectNearestPlayer(20.0f))
                        AttackStart(target);

                    break;
                case EVENT_FROST_BOMB:
                    DoCastVictim(SPELL_FROSTBOMB);
                    events.ScheduleEvent(EVENT_FROST_BOMB, urand(5000, 8000));
                    break;
                case EVENT_TIME_BOMB:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_TIME_BOMB);
                    events.ScheduleEvent(EVENT_TIME_BOMB, urand(20000, 25000));
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (checkCombatTimer)
            {
                if (checkCombatTimer <= diff)
                {
                    for (ObjectGuid guid : summons)
                    {
                        if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                            if (summon->IsAlive() && !summon->IsInCombat())
                            {
                                EnterEvadeMode();
                                return;
                            }
                    }

                    checkCombatTimer = 5000;
                }
                else
                    checkCombatTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            if (platform < 3)
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            Talk(SAY_DEATH);
            DoCast(me, SPELL_DEATH_SPELL, true);
        }

        void LeaveCombat()
        {
            me->RemoveAllAurasOnEvade();
            me->CombatStop(false);
            me->DeleteThreatList();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (platform < 3)
                damage = 1;
        }

        void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
        {
            switch (spellInfo->Id)
            {
                case SPELL_SUMMON_MENAGERIE:
                case SPELL_SUMMON_MENAGERIE_2:
                case SPELL_SUMMON_MENAGERIE_3:
                    LeaveCombat();
                    me->CastSpell(me, SPELL_EVOCATE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    break;
            }
        }

    private:
        uint8 platform;
        uint8 group[3];
        uint32 checkCombatTimer;
        Position lastPos;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetOculusAI<boss_uromAI>(creature);
    }
};

void AddSC_boss_urom()
{
    new boss_urom();
}

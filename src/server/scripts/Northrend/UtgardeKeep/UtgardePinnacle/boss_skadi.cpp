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
#include "utgarde_pinnacle.h"

Position const GraulSP = { 341.7409f, -516.9550f, 104.6690f, 3.000f };

Position const AddSP[2] =
{
    { 486.3839f, -484.9093f, 104.7085f, 3.0885f },
    { 468.1214f, -484.3336f, 104.7079f, 6.2506f }
};

Position const JumpPosition = { 473.4312f, -511.3911f, 104.7234f, 3.2441f };

Position const AddMP[11] =
{
    { 482.6613f, -506.7671f, 104.7230f, 3.2164f },
    { 482.9833f, -516.0330f, 104.7230f, 3.2114f },
    { 479.4263f, -511.2948f, 104.7230f, 3.2114f },
    { 457.8418f, -510.0771f, 104.3639f, 3.1158f },
    { 457.6787f, -516.4030f, 104.6977f, 3.1158f },
    { 434.9944f, -511.0204f, 104.9349f, 3.1157f },
    { 434.8158f, -517.9201f, 104.9185f, 3.1157f },
    { 417.4274f, -509.9611f, 105.0986f, 2.9961f },
    { 415.9166f, -517.6851f, 105.1625f, 2.9961f },
    { 399.4668f, -507.3733f, 104.8477f, 3.0706f },
    { 398.9433f, -514.2484f, 104.7283f, 3.0655f },
};

Position const MovePositions[10] =
{
    { 316.2640f, -507.6315f, 124.0031f, 3.1896f },
    { 293.2990f, -505.9500f, 142.0300f, 0.0000f },
    { 301.6640f, -535.1640f, 146.0970f, 0.0000f },
    { 521.0310f, -544.6678f, 128.8006f, 0.0000f },
    { 477.3119f, -509.2968f, 104.7230f, 0.0000f },
    { 341.7409f, -516.9550f, 104.6690f, 0.0000f },
    { 341.7409f, -516.9550f, 104.6690f, 0.0000f },
    { 341.7409f, -516.9550f, 104.6600f, 0.0000f },
    { 488.1161f, -517.3294f, 128.7078f, 0.0000f },
    { 488.5993f, -506.8406f, 128.7078f, 0.0000f }
};

Position const RightSideTriggers[30] =
{
    { 469.6610f, -484.5460f, 104.7120f, 0.0000f },
    { 483.3150f, -485.0280f, 104.7180f, 0.0000f },
    { 476.8700f, -487.9940f, 104.7350f, 0.0000f },
    { 477.5120f, -497.7720f, 104.7280f, 0.0000f },
    { 486.2870f, -500.7590f, 104.7220f, 0.0000f },
    { 480.1000f, -503.8950f, 104.7220f, 0.0000f },
    { 472.3910f, -505.1030f, 104.7230f, 0.0000f },
    { 478.8850f, -510.8030f, 104.7230f, 0.0000f },
    { 489.5290f, -508.6150f, 104.7230f, 0.0000f },
    { 484.2720f, -508.5890f, 104.7230f, 0.0000f },
    { 465.3280f, -506.4950f, 104.4270f, 0.0000f },
    { 456.8850f, -508.1040f, 104.4470f, 0.0000f },
    { 450.1770f, -507.9890f, 105.2470f, 0.0000f },
    { 442.2730f, -508.0290f, 104.8130f, 0.0000f },
    { 434.2250f, -508.1900f, 104.7870f, 0.0000f },
    { 423.9020f, -508.5250f, 104.2740f, 0.0000f },
    { 414.5510f, -508.6450f, 105.1360f, 0.0000f },
    { 405.7870f, -508.7550f, 104.9880f, 0.0000f },
    { 398.8120f, -507.2240f, 104.8200f, 0.0000f },
    { 389.7020f, -506.8460f, 104.7290f, 0.0000f },
    { 381.8560f, -506.7600f, 104.7560f, 0.0000f },
    { 372.8810f, -507.2540f, 104.7790f, 0.0000f },
    { 364.9780f, -508.1820f, 104.6730f, 0.0000f },
    { 357.6330f, -508.0750f, 104.6470f, 0.0000f },
    { 350.0080f, -506.8260f, 104.5880f, 0.0000f },
    { 341.6900f, -506.7700f, 104.4990f, 0.0000f },
    { 335.3100f, -505.7450f, 105.1800f, 0.0000f },
    { 471.1780f, -510.7400f, 104.7230f, 0.0000f },
    { 461.7590f, -510.3650f, 104.1990f, 0.0000f },
    { 424.0728f, -510.0829f, 104.7110f, 0.0000f }
};

Position const LeftSideTriggers[30] =
{
    { 489.4600f, -513.2970f, 105.4130f, 0.0000f },
    { 485.7060f, -517.1750f, 104.7240f, 0.0000f },
    { 480.9800f, -519.3130f, 104.7240f, 0.0000f },
    { 475.0500f, -520.5200f, 104.7240f, 0.0000f },
    { 482.9700f, -512.0990f, 104.7240f, 0.0000f },
    { 477.0820f, -514.1720f, 104.7240f, 0.0000f },
    { 468.9910f, -516.6910f, 104.7240f, 0.0000f },
    { 461.7220f, -517.0630f, 104.6270f, 0.0000f },
    { 455.8800f, -517.6810f, 104.7070f, 0.0000f },
    { 450.4990f, -519.0990f, 104.7010f, 0.0000f },
    { 444.8890f, -518.9630f, 104.8200f, 0.0000f },
    { 440.1810f, -518.8930f, 104.8610f, 0.0000f },
    { 434.3930f, -518.7580f, 104.8910f, 0.0000f },
    { 429.3280f, -518.5830f, 104.9040f, 0.0000f },
    { 423.8440f, -518.3940f, 105.0040f, 0.0000f },
    { 418.7070f, -518.2660f, 105.1350f, 0.0000f },
    { 413.3770f, -518.0850f, 105.1530f, 0.0000f },
    { 407.2770f, -517.8440f, 104.8930f, 0.0000f },
    { 401.0820f, -517.4430f, 104.7230f, 0.0000f },
    { 394.9330f, -514.6400f, 104.7240f, 0.0000f },
    { 388.9170f, -514.6880f, 104.7340f, 0.0000f },
    { 383.8140f, -515.8340f, 104.7300f, 0.0000f },
    { 377.8870f, -518.6530f, 104.7770f, 0.0000f },
    { 371.3760f, -518.2890f, 104.7810f, 0.0000f },
    { 365.6690f, -517.8220f, 104.7580f, 0.0000f },
    { 359.5720f, -517.3140f, 104.7060f, 0.0000f },
    { 353.6320f, -517.1460f, 104.6470f, 0.0000f },
    { 347.9980f, -517.0380f, 104.5380f, 0.0000f },
    { 341.8030f, -516.9800f, 104.5840f, 0.0000f },
    { 335.8790f, -516.6740f, 104.6280f, 0.0000f }
 };

enum Data
{
    DATA_LOVES_TO_SKADI         = 1
};

class DelayEventAttackStart : public BasicEvent
{
public:
    DelayEventAttackStart(Creature* me, ObjectGuid skadiGUID) : m_me(me), m_skadiGUID(skadiGUID) { }

    bool Execute(uint64, uint32) override
    {
        m_me->SetReactState(REACT_AGGRESSIVE);

        if (Creature* skadi = ObjectAccessor::GetCreature(*m_me, m_skadiGUID))
            if (Unit* target = skadi->AI()->SelectTarget(SELECT_TARGET_RANDOM))
                m_me->AI()->AttackStart(target);

        return true;
    }

private:
    Creature* m_me;
    ObjectGuid m_skadiGUID;
};

class DelayEventMoveTo : public BasicEvent
{
public:
    DelayEventMoveTo(Creature* me, Position pos) : m_me(me), m_pos(pos) { }

    bool Execute(uint64, uint32) override
    {
        m_me->GetMotionMaster()->MoveSplinePoint(m_pos, 0.0f, false, false, (Unit*)0, m_pos.GetOrientation(), false, true);
        return true;
    }

private:
    Creature* m_me;
    Position m_pos;
};

class boss_skadi : public CreatureScript
{
public:
    boss_skadi() : CreatureScript("boss_skadi") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_skadiAI>(creature);
    }

    struct boss_skadiAI : public BossAI
    {
        boss_skadiAI(Creature* creature) : BossAI(creature, DATA_SKADI_THE_RUTHLESS), graufFullHealth(true) { }

        enum
        {
            SAY_AGGRO                   = 0,
            SAY_KILL                    = 1,
            SAY_DEATH                   = 3,
            SAY_DRAKE_DEATH             = 5,
            SAY_DRAKE_BREATH            = 6,

            EMOTE_BREATH                = 0,
            EMOTE_RANGE                 = 1,

            ACHIEV_TIMED_START_EVENT    = 17726,

            NPC_YMIRJAR_WARRIOR         = 26690,
            NPC_YMIRJAR_WITCH_DOCTOR    = 26691,
            NPC_YMIRJAR_HARPOONER       = 26692,
            NPC_GRAUF                   = 26893,
            NPC_TRIGGER                 = 28351,

            SPELL_RIDE_VEHICLE          = 61791,
            SPELL_SKADI_TELEPORT        = 61790,

            SPELL_CRUSH                 = 50234,
            H_SPELL_CRUSH               = 59330,
            SPELL_POISONED_SPEAR        = 50255,
            H_SPELL_POISONED_SPEAR      = 59331,
            SPELL_WHIRLWIND             = 50228,
            H_SPELL_WHIRLWIND           = 59322,

            SPELL_FREEZING_CLOUD        = 47579,
            H_SPELL_FREEZING_CLOUD      = 60020,
            SPELL_FC_PERIODIC_R         = 47592,    // There's absolutely no difference between
            SPELL_FC_PERIODIC_L         = 47590,    // the two, both are cosmetic, currently.

            PATH_GRAUF_1                = 1,
            PATH_FROST_BREATH_RIGHT     = 2,
            PATH_FROST_BREATH_LEFT      = 3,
            PATH_RETURN                 = 4,

            LEFT_SIDE_BREATH            = 0,
            RIGHT_SIDE_BREATH           = 1,

            ACTION_RIDE_GRAUF           = 0,
            ACTION_TAKEOFF,
            ACTION_START_WAYPOINT,

            EVENT_FROST_BREATH          = 1,
            EVENT_EMOTE                 = 2,
            EVENT_WAIT,
            EVENT_CYCLE_BACK,
            EVENT_CHECK_GRAUFS_HEALTH,
            EVENT_SUMMON,

            EVENT_CRUSH,
            EVENT_POISONED_SPEAR,
            EVENT_WHIRLWIND
        };

        void Reset() override
        {
            _Reset();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
            me->SummonCreature(NPC_GRAUF, GraulSP);
            SetCombatMovement(false);
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            graufFullHealth = true;
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);
            instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
            _EnterCombat();
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RIDE_GRAUF), me->m_Events.CalculateTime(4000), 0, DEFAULT_BASIC_EVENT_ID);
        }

        void StartSecondPhase()
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            SetCombatMovement(true);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            Talk(SAY_DRAKE_DEATH);

            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveJump(JumpPosition, 20.0f, 10.0f);

            events.Reset();
            events.ScheduleEvent(EVENT_CRUSH, 8000);
            events.ScheduleEvent(EVENT_POISONED_SPEAR, 10000);
            events.ScheduleEvent(EVENT_WHIRLWIND, 20000);
        }

        void SpawnFirstWave()
        {
            for (uint8 i = 0; i < 11; i++)
            {
                uint32 entry = NPC_YMIRJAR_WARRIOR;

                if (i < 2)
                    entry = NPC_YMIRJAR_HARPOONER;
                else if (i == 2)
                    entry = NPC_YMIRJAR_WITCH_DOCTOR;

                if (Creature* add = me->SummonCreature(entry, AddSP[urand(0, 1)]))
                    add->m_Events.AddEvent(new DelayEventMoveTo(add, AddMP[i]), add->m_Events.CalculateTime(5000), 0, DEFAULT_BASIC_EVENT_ID);
            }
        }

        void SpawnAdds()
        {
            for (uint8 i = 0; i < 2; i++)
            {
                uint32 entry = 0;

                switch (urand(0, 4))
                {
                    case 0:
                    case 1:
                        entry = NPC_YMIRJAR_WARRIOR;
                        break;
                    case 2:
                    case 3:
                        entry = NPC_YMIRJAR_HARPOONER;
                        break;
                    case 4:
                        entry = NPC_YMIRJAR_WITCH_DOCTOR;
                        break;
                }

                if (Creature* add = me->SummonCreature(entry, AddSP[i]))
                    add->m_Events.AddEvent(new DelayEventAttackStart(add, me->GetGUID()), add->m_Events.CalculateTime(6000), 0, DEFAULT_BASIC_EVENT_ID);
            }
        }

        void SpawnTrigger(uint8 side)
        {
            for (uint32 i = 0; i < 30; ++i)
                if (Creature* trigger = me->SummonCreature(NPC_TRIGGER, side == LEFT_SIDE_BREATH ? LeftSideTriggers[i] : RightSideTriggers[i]))
                {
                    uint64 time = trigger->m_Events.CalculateTime(1000 + (i * 100));
                    trigger->m_Events.AddEvent(new DelayEventCastSpell(trigger, IsHeroic() ? H_SPELL_FREEZING_CLOUD : SPELL_FREEZING_CLOUD), time, 0, DEFAULT_BASIC_EVENT_ID);
                    trigger->DespawnOrUnsummon(time + 10000);
                }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_RIDE_GRAUF:
                    if (Creature* grauf = ObjectAccessor::GetCreature(*me, graufGUID))
                        DoCast(grauf, SPELL_RIDE_VEHICLE, true);

                    SpawnFirstWave();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TAKEOFF), me->m_Events.CalculateTime(1000), 0, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_TAKEOFF:
                    if (Creature* grauf = me->GetVehicleCreatureBase())
                        grauf->GetMotionMaster()->MoveTakeoff(0, MovePositions[0], 18.0f);

                    events.ScheduleEvent(EVENT_SUMMON, 20000);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_WAYPOINT), me->m_Events.CalculateTime(FlyDuration()), 0, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_START_WAYPOINT:
                    if (Creature* grauf = me->GetVehicleCreatureBase())
                    {
                        grauf->SetCanFly(true);
                        grauf->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                        grauf->GetMotionMaster()->MoveSplinePath(PATH_GRAUF_1, true, false, 18.0f, false, true, true, false, 2.5f);
                    }

                    events.ScheduleEvent(EVENT_EMOTE, FlyDuration() -1000);
                    break;
            }
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                // Flying
                case EVENT_EMOTE:
                if (Creature* grauf = me->GetVehicleCreatureBase())
                {
                    grauf->AI()->Talk(EMOTE_RANGE, ObjectGuid::Empty, false, 350.f);
                    events.ScheduleEvent(EVENT_FROST_BREATH, 4000);
                }
                break;
                case EVENT_FROST_BREATH:
                    if (Creature* grauf = me->GetVehicleCreatureBase())
                    {
                        nextSide = urand(LEFT_SIDE_BREATH, RIGHT_SIDE_BREATH);
                        grauf->GetMotionMaster()->MoveSplinePoint(nextSide == LEFT_SIDE_BREATH ? MovePositions[8] : MovePositions[9], 14.0f, false, true, (Unit*)0, 3.095f);
                        events.ScheduleEvent(EVENT_WAIT, FlyDuration() + 2000);
                    }
                    break;
                case EVENT_WAIT:
                    if (Creature* grauf = me->GetVehicleCreatureBase())
                    {
                        Talk(SAY_DRAKE_BREATH);
                        SpawnTrigger(nextSide);
                        grauf->m_Events.AddEvent(new DelayEventTalkTo(grauf, EMOTE_BREATH, me->GetVictim() ? me->GetVictim()->GetGUID() : ObjectGuid::Empty, false), grauf->m_Events.CalculateTime(2000), 0, DEFAULT_BASIC_EVENT_ID);
                        grauf->m_Events.AddEvent(new DelayEventCastSpell(grauf, SPELL_FC_PERIODIC_L, grauf->GetGUID()), grauf->m_Events.CalculateTime(1000), 0, DEFAULT_BASIC_EVENT_ID);
                        grauf->GetMotionMaster()->MoveSplinePath(nextSide == LEFT_SIDE_BREATH ? PATH_FROST_BREATH_LEFT : PATH_FROST_BREATH_RIGHT, true, false, 14.0f);
                        events.ScheduleEvent(EVENT_CHECK_GRAUFS_HEALTH, 2000);
                        events.ScheduleEvent(EVENT_CYCLE_BACK, FlyDuration());
                    }
                    break;
                case EVENT_CYCLE_BACK:
                    if (Creature* grauf = me->GetVehicleCreatureBase())
                    {
                        grauf->RemoveAurasDueToSpell(SPELL_FC_PERIODIC_L);
                        grauf->GetMotionMaster()->MoveSplinePath(PATH_RETURN, true, false, 18.0f, false, true, true, false, 2.5f);
                    }

                    events.ScheduleEvent(EVENT_EMOTE, FlyDuration() - 1000);
                    break;
                case EVENT_CHECK_GRAUFS_HEALTH:
                    // If he reaches that points and is neither dead nor at full health, then he's not eligible for achievement
                    if (Creature* grauf = me->GetVehicleCreatureBase())
                        if (grauf->GetHealthPct() < 100)
                            graufFullHealth = false;
                    break;
                case EVENT_SUMMON:
                    SpawnAdds();
                    events.ScheduleEvent(EVENT_SUMMON, IsHeroic() ? 15000 : 20000);
                    break;
                // Ground
                case EVENT_CRUSH:
                    DoCastVictim(IsHeroic() ? H_SPELL_CRUSH : SPELL_CRUSH);
                    events.ScheduleEvent(EVENT_CRUSH, 8000);
                    break;
                case EVENT_POISONED_SPEAR:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), IsHeroic() ? H_SPELL_POISONED_SPEAR : SPELL_POISONED_SPEAR);
                    events.ScheduleEvent(EVENT_POISONED_SPEAR, 10000);
                    break;
                case EVENT_WHIRLWIND:
                    DoCast(IsHeroic() ? H_SPELL_WHIRLWIND : SPELL_WHIRLWIND);
                    events.ScheduleEvent(EVENT_WHIRLWIND, 20000);
                    break;
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_KILL);
        }

        void JustSummoned(Creature* summoned) override
        {
            if (summoned->GetEntry() == NPC_GRAUF)
            {
                graufGUID = summoned->GetGUID();
                summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                summoned->SetRegeneratingHealth(false);
            }

            summons.Summon(summoned);
        }

        void SummonedCreatureDespawn(Creature* summon) override
        {
            if (summon->GetGUID() == graufGUID)
                graufGUID.Clear();

            summons.Despawn(summon);
        }

        void SummonedCreatureDies(Creature* summon, Unit* killer) override
        {
            if (summon->GetGUID() == graufGUID)
            {
                if (me->GetVehicle())
                    me->ExitVehicle();

                StartSecondPhase();
            }

            BossAI::SummonedCreatureDies(summon, killer);
        }

        uint32 FlyDuration()
        {
            if (Creature* grauf = me->GetVehicleCreatureBase())
                return grauf->GetSplineDuration();

            return 0;
        }

        uint32 GetData(uint32 data) const override
        {
            if (data == DATA_LOVES_TO_SKADI)
                return graufFullHealth;

            return 0;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
            {
                if (me->GetVehicle())
                    me->ExitVehicle();

                return;
            }

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE))
                return;

            DoMeleeAttackIfReady();
        }

        bool graufFullHealth;
        ObjectGuid graufGUID;
        uint8 nextSide;
    };
};

class achievement_loves_to_skadi : public AchievementCriteriaScript
{
public:
    achievement_loves_to_skadi() : AchievementCriteriaScript("achievement_loves_to_skadi") { }

    bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
    {
        if (!target)
            return false;

        if (Creature* skadi = target->ToCreature())
            return skadi->AI()->GetData(DATA_LOVES_TO_SKADI);

        return false;
    }
};

class spell_launch_harpoon : public SpellScriptLoader
{
public:
    spell_launch_harpoon() : SpellScriptLoader("spell_launch_harpoon") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Creature* trigger = GetHitCreature())
                GetCaster()->DealDamage(trigger, (trigger->GetMaxHealth() * urand(25, 40) * 0.01f));
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_poisoned_spear : public SpellScriptLoader
{
public:
    spell_poisoned_spear() : SpellScriptLoader("spell_poisoned_spear") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        enum
        {
            SPELL_POISONED_SPEAR                = 50255,
            H_SPELL_POISONED_SPEAR              = 59331,
            SPELL_POISONED_SPEAR_PERIODIC       = 50258,
            H_SPELL_POISONED_SPEAR_PERIODIC     = 50258
        };

        void HandleEffect(SpellEffIndex effIndex)
        {
            GetHitUnit()->CastSpell(GetHitUnit(), GetSpellInfo()->Id == H_SPELL_POISONED_SPEAR ? H_SPELL_POISONED_SPEAR_PERIODIC : SPELL_POISONED_SPEAR_PERIODIC, true);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_skadi()
{
    new boss_skadi();
    new achievement_loves_to_skadi();
    new spell_launch_harpoon();
    new spell_poisoned_spear();
}

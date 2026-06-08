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

#include "ScriptMgr.h"
#include "icecrown_citadel.h"

enum
{
    EVENT_BERSERK               = 1,
    EVENT_INHALE_BLIGHT         = 2,
    EVENT_VILE_GAS              = 3,
    EVENT_GAS_SPORE             = 4,
    EVENT_GASTRIC_BLOAT         = 5,

    // Festergut
    SPELL_INHALE_BLIGHT         = 69165,
    SPELL_PUNGENT_BLIGHT        = 69195,
    SPELL_GASTRIC_BLOAT         = 72219, // 72214 is the proper way (with proc) but atm procs can't have cooldown for creatures
    SPELL_GASTRIC_EXPLOSION     = 72227,
    SPELL_GAS_SPORE             = 69278,
    SPELL_VILE_GAS              = 69240,
    SPELL_INOCULATED            = 69291,

    SAY_STINKY_DEAD             = 0,
    SAY_AGGRO                   = 1,
    EMOTE_GAS_SPORE             = 2,
    EMOTE_WARN_GAS_SPORE        = 3,
    SAY_PUNGENT_BLIGHT          = 4,
    EMOTE_WARN_PUNGENT_BLIGHT   = 5,
    EMOTE_PUNGENT_BLIGHT        = 6,
    SAY_KILL                    = 7,
    SAY_BERSERK                 = 8,
    SAY_DEATH                   = 9,

    DATA_INOCULATED_STACK       = 69291,
};

// Used for HasAura checks
#define PUNGENT_BLIGHT_HELPER RAID_MODE<uint32>(69195, 71219, 73031, 73032)

#define INOCULATED_HELPER     RAID_MODE<uint32>(69291, 72101, 72102, 72103)

uint32 const gaseousBlight[3]        = {69157, 69162, 69164};

uint32 const gaseousBlightVisual[3]  = {69126, 69152, 69154};

class boss_festergut : public CreatureScript
{
    public:
        boss_festergut() : CreatureScript("boss_festergut") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_FESTERGUT) { }

            ObjectGuid gasDummyGUID;
            uint32 maxInoculatedStack;
            uint32 inhaleCounter;

            void Reset() override
            {
                _Reset();
                me->SetReactState(REACT_DEFENSIVE);
                maxInoculatedStack = 0;
                inhaleCounter = 0;

                if (Creature* gasDummy = me->FindNearestCreature(NPC_GAS_DUMMY, 100.0f, true))
                {
                    gasDummyGUID = gasDummy->GetGUID();

                    for (uint8 i = 0; i < 3; ++i)
                    {
                        me->RemoveAurasDueToSpell(gaseousBlight[i]);
                        gasDummy->RemoveAurasDueToSpell(gaseousBlightVisual[i]);
                    }
                }

                instance->DoRemoveAurasDueToSpellOnPlayers(sSpellMgr->GetSpellIdForDifficulty(SPELL_GASTRIC_BLOAT, me));
                instance->DoRemoveAurasDueToSpellOnPlayers(INOCULATED_HELPER);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GAS_SPORE);
            }

            void EnterEvadeMode() override
            {
                BossAI::EnterEvadeMode();

                if (Creature* professor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PROFESSOR_PUTRICIDE)))
                    professor->AI()->EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_PET_DIED)
                    Talk(SAY_STINKY_DEAD);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_INOCULATED_STACK && data > maxInoculatedStack)
                    maxInoculatedStack = data;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_INOCULATED_STACK)
                    return uint32(maxInoculatedStack);

                return 0;
            }

            void RemoveBlight()
            {
                if (Creature* gasDummy = ObjectAccessor::GetCreature(*me, gasDummyGUID))
                {
                    for (uint8 i = 0; i < 3; ++i)
                    {
                        me->RemoveAurasDueToSpell(gaseousBlight[i]);
                        gasDummy->RemoveAurasDueToSpell(gaseousBlightVisual[i]);
                    }
                }
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell) override
            {
                if (spell->Id == PUNGENT_BLIGHT_HELPER)
                    target->RemoveAurasDueToSpell(INOCULATED_HELPER);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);

                if (Creature* gasDummy = me->FindNearestCreature(NPC_GAS_DUMMY, 100.0f, true))
                    gasDummyGUID = gasDummy->GetGUID();

                if (Creature* professor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PROFESSOR_PUTRICIDE)))
                    professor->AI()->DoAction(ACTION_FESTERGUT_COMBAT);

                events.ScheduleEvent(EVENT_BERSERK, 300000);
                events.ScheduleEvent(EVENT_INHALE_BLIGHT, urand(25000, 30000));
                events.ScheduleEvent(EVENT_GAS_SPORE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_GASTRIC_BLOAT, urand(12500, 15000));
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                RemoveBlight();
                instance->DoRemoveAurasDueToSpellOnPlayers(sSpellMgr->GetSpellIdForDifficulty(SPELL_GASTRIC_BLOAT, me));
                instance->DoRemoveAurasDueToSpellOnPlayers(INOCULATED_HELPER);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GAS_SPORE);

                if (Creature* professor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PROFESSOR_PUTRICIDE)))
                    professor->AI()->DoAction(ACTION_FESTERGUT_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INHALE_BLIGHT:
                            {
                                RemoveBlight();

                                if (inhaleCounter == 3)
                                {
                                    Talk(EMOTE_WARN_PUNGENT_BLIGHT);
                                    Talk(SAY_PUNGENT_BLIGHT);
                                    DoCast(me, SPELL_PUNGENT_BLIGHT);
                                    inhaleCounter = 0;

                                    if (Creature* professor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PROFESSOR_PUTRICIDE)))
                                        professor->AI()->DoAction(ACTION_FESTERGUT_GAS);

                                    events.RescheduleEvent(EVENT_GAS_SPORE, urand(20000, 25000));
                                }
                                else
                                {
                                    DoCast(me, SPELL_INHALE_BLIGHT);

                                    // just cast and dont bother with target, conditions will handle it
                                    ++inhaleCounter;

                                    if (inhaleCounter < 3)
                                        me->CastSpell(me, gaseousBlight[inhaleCounter], true, NULL, NULL, me->GetGUID());
                                }

                                events.ScheduleEvent(EVENT_INHALE_BLIGHT, urand(33500, 35000));
                            }
                            break;
                        case EVENT_VILE_GAS:
                            {
                                std::list<Unit*> ranged, melee;
                                uint32 minTargets = RAID_MODE<uint32>(3, 8, 3, 8);
                                SelectTargetList(ranged, 25, SELECT_TARGET_RANDOM, -5.0f, true);
                                SelectTargetList(melee, 25, SELECT_TARGET_RANDOM, 5.0f, true);

                                while (ranged.size() < minTargets)
                                {
                                    if (melee.empty())
                                        break;

                                    Unit* target = Trinity::Containers::SelectRandomContainerElement(melee);
                                    ranged.push_back(target);
                                    melee.remove(target);
                                }

                                if (!ranged.empty())
                                {
                                    Trinity::Containers::RandomResizeList(ranged, RAID_MODE<uint32>(1, 3, 1, 3));

                                    for (std::list<Unit*>::iterator itr = ranged.begin(); itr != ranged.end(); ++itr)
                                        DoCast(*itr, SPELL_VILE_GAS);
                                }

                                events.ScheduleEvent(EVENT_VILE_GAS, urand(28000, 35000));
                            }
                            break;
                        case EVENT_GAS_SPORE:
                            Talk(EMOTE_WARN_GAS_SPORE);
                            Talk(EMOTE_GAS_SPORE);
                            me->CastCustomSpell(SPELL_GAS_SPORE, SPELLVALUE_MAX_TARGETS, RAID_MODE<int32>(2, 3, 2, 3), me);
                            events.ScheduleEvent(EVENT_GAS_SPORE, urand(40000, 45000));
                            events.RescheduleEvent(EVENT_VILE_GAS, urand(28000, 35000));
                            break;
                        case EVENT_GASTRIC_BLOAT:
                            DoCastVictim(SPELL_GASTRIC_BLOAT);
                            events.ScheduleEvent(EVENT_GASTRIC_BLOAT, urand(15000, 17500));
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK2);
                            Talk(SAY_BERSERK);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_festergut_gas_valve : public GameObjectScript
{
    public:
        go_festergut_gas_valve() : GameObjectScript("go_festergut_gas_valve") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                instance->DoAction(ACTION_ACTIVATE_GAS_VALVE);

            return false;
        }
};

class spell_festergut_pungent_blight : public SpellScriptLoader
{
    public:
        spell_festergut_pungent_blight() : SpellScriptLoader("spell_festergut_pungent_blight") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_UNIT;
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                // Get Inhaled Blight id for our difficulty
                uint32 blightId = sSpellMgr->GetSpellIdForDifficulty(uint32(GetEffectValue()), GetCaster());

                // ...and remove it
                GetCaster()->RemoveAurasDueToSpell(blightId);
                GetCaster()->ToCreature()->AI()->Talk(EMOTE_PUNGENT_BLIGHT);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_festergut_gastric_bloat : public SpellScriptLoader
{
    public:
        spell_festergut_gastric_bloat() : SpellScriptLoader("spell_festergut_gastric_bloat") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                Aura const* aura = GetHitUnit()->GetAura(GetSpellInfo()->Id);

                if (!(aura && aura->GetStackAmount() == 10))
                    return;

                GetHitUnit()->RemoveAurasDueToSpell(GetSpellInfo()->Id);
                GetHitUnit()->CastSpell(GetHitUnit(), SPELL_GASTRIC_EXPLOSION, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_festergut_blighted_spores : public SpellScriptLoader
{
    public:
        spell_festergut_blighted_spores() : SpellScriptLoader("spell_festergut_blighted_spores") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                HandleResidue();

                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                {
                    uint32 inoculatedSpellId = sSpellMgr->GetSpellIdForDifficulty(uint32(SPELL_INOCULATED), GetTarget());
                    uint8 inoculatedStack = 1;

                    if (Aura* aura = GetTarget()->GetAura(inoculatedSpellId))
                        inoculatedStack += aura->GetStackAmount();

                    GetTarget()->CastSpell(GetTarget(), SPELL_INOCULATED, true);

                    if (InstanceScript* instance = GetTarget()->GetInstanceScript())
                        if (Creature* festergut = ObjectAccessor::GetCreature(*GetTarget(), instance->GetGuidData(DATA_FESTERGUT)))
                            if (Aura* aura = GetTarget()->GetAura(inoculatedSpellId))
                                festergut->AI()->SetData(DATA_INOCULATED_STACK, inoculatedStack);
                }
            }

            void HandleResidue()
            {
                Player* target = GetUnitOwner()->ToPlayer();

                if (!target)
                    return;

                if (target->HasAura(SPELL_ORANGE_BLIGHT_RESIDUE))
                    return;

                if (target->GetMap() && !target->GetMap()->Is25ManRaid())
                {
                    if (target->GetQuestStatus(QUEST_RESIDUE_RENDEZVOUS_10) != QUEST_STATUS_INCOMPLETE)
                        return;

                    target->CastSpell(target, SPELL_ORANGE_BLIGHT_RESIDUE, TRIGGERED_FULL_MASK);
                }

                if (target->GetMap() && target->GetMap()->Is25ManRaid())
                {
                    if (target->GetQuestStatus(QUEST_RESIDUE_RENDEZVOUS_25) != QUEST_STATUS_INCOMPLETE)
                        return;

                    target->CastSpell(target, SPELL_ORANGE_BLIGHT_RESIDUE, TRIGGERED_FULL_MASK);
                }
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectApplyFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievement_flu_shot_shortage : public AchievementCriteriaScript
{
    public:
        achievement_flu_shot_shortage() : AchievementCriteriaScript("achievement_flu_shot_shortage") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->IsAIEnabled() && (target->GetAI()->GetData(DATA_INOCULATED_STACK) < 3);
        }
};

void AddSC_boss_festergut()
{
    new boss_festergut();

    new go_festergut_gas_valve();

    new spell_festergut_pungent_blight();
    new spell_festergut_gastric_bloat();
    new spell_festergut_blighted_spores();

    new achievement_flu_shot_shortage();
}

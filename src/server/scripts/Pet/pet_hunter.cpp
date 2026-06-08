/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

/*
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "npc_pet_hun_".
 */

#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellScript.h"

class npc_pet_hunter_snake_trap : public CreatureScript
{
    class ai_impl : public ScriptedAI
    {
        enum
        {
            SPELL_HUNTER_CRIPPLING_POISON       = 30981, // Viper
            SPELL_HUNTER_DEADLY_POISON_PASSIVE  = 34657, // Venomous Snake
            SPELL_HUNTER_MIND_NUMBING_POISON    = 25810,  // Viper

            VIPER_ENTRY = 19921
        };

        uint32 _spellTimer;
        bool _isViper;

    public:
        ai_impl(Creature* creature)
            : ScriptedAI(creature)
            , _spellTimer()
            , _isViper(me->GetEntry() == VIPER_ENTRY)
        { }

        void EnterCombat(Unit* /*who*/) override { }

        void Reset() override
        {
            CreatureTemplate const* info = me->GetCreatureTemplate();

            me->SetMaxHealth(uint32(107 * (me->getLevel() - 40) * 0.025f));
            // Add delta to make them not all hit the same time
            uint32 delta = (rand() % 7) * 100;
            me->SetAttackTime(BASE_ATTACK, info->BaseAttackTime + delta);
            //me->SetStatFloatValue(UNIT_FIELD_RANGED_ATTACK_POWER, float(info->attackpower));

            // Start attacking attacker of owner on first ai update after spawn - move in line of sight may choose better target
            if (!me->GetVictim() && me->IsSummon())
                if (Unit* owner = me->ToTempSummon()->GetSummoner())
                    if (owner->getAttackerForHelper())
                        AttackStart(owner->getAttackerForHelper());

            if (!_isViper)
                DoCast(me, SPELL_HUNTER_DEADLY_POISON_PASSIVE, true);
        }

        // Redefined for random target selection:
        void MoveInLineOfSight(Unit* who) override
        {
            if (!me->GetVictim() && me->canCreatureAttack(who))
            {
                if (me->GetDistanceZ(who) > CREATURE_Z_ATTACK_RANGE)
                    return;

                float attackRadius = me->GetAttackDistance(who);
                if (me->IsWithinDistInMap(who, attackRadius) && me->IsWithinLOSInMap(who))
                {
                    if (!(rand() % 5))
                    {
                        me->setAttackTimer(BASE_ATTACK, (rand() % 10) * 100);
                        _spellTimer = (rand() % 10) * 100;
                        AttackStart(who);
                    }
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->GetVictim()->HasBreakableByDamageCrowdControlAura(me))
            {
                me->InterruptNonMeleeSpells(false);
                return;
            }

            // Viper
            if (_isViper)
            {
                if (_spellTimer <= diff)
                {
                    if (urand(0, 2) == 0) // 33% chance to cast
                        DoCastVictim(RAND(SPELL_HUNTER_MIND_NUMBING_POISON, SPELL_HUNTER_CRIPPLING_POISON));

                    _spellTimer = 3000;
                }
                else
                    _spellTimer -= diff;
            }

            DoMeleeAttackIfReady();
        }
    };

public:
    npc_pet_hunter_snake_trap()
        : CreatureScript("npc_pet_hunter_snake_trap")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

class spell_pet_intervene : public SpellScriptLoader
{
public:
    spell_pet_intervene() : SpellScriptLoader("spell_pet_intervene") { }

    class spell_pet_intervene_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_pet_intervene_AuraScript);

        bool Load() override
        {
            if (!GetCaster())
                return false;
            return true;
        }

        void CalculateAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            amount = GetCaster()->CountPctFromMaxHealth(amount);
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_pet_intervene_AuraScript::CalculateAmount, EFFECT_1, SPELL_AURA_SCHOOL_ABSORB);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_pet_intervene_AuraScript();
    }
};

void AddSC_hunter_pet_scripts()
{
    new npc_pet_hunter_snake_trap();
    new spell_pet_intervene();
}

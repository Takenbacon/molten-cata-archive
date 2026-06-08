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

enum eKarshYells
{
    SAY_AGGRO,
    SAY_KILL,
    SAY_DEATH,
    SAY_QUICKSILVER_ARMOR,
    EMOTE_QUICKSILVER_ARMOR
};

enum eKarshSpells
{
    SPELL_CLEAVE                = 15284,
    SPELL_QUICKSILVER_ARMOR     = 75842,
    SPELL_QUICKSILVER_PERIODIC  = 75854,

    SPELL_HEAT_WAVE             = 75851,
    SPELL_BURNING_METAL         = 76002,
    SPELL_TRANSFORM             = 93750, // Used in spell_linked_spell
    SPELL_SUPERHEATED_ARMOR     = 75846,
    SPELL_SUPERHEATED_ARMOR_H   = 93567,

    SPELL_BOUND_FLAMES          = 93499,
    //18852 - aggro sound (?)

    NPC_STALKER = 39842,
    SPELL_LAVA_SPROUT = 76007,
    NPC_BOUND_FLAME = 50417
};

// 75854 Quicksilver Armor
static const Position centerPos = { 237.294998f, 784.776001f, 95.991997f, 0.0f };

class spell_karsh_quicksilver_armor_periodic : public SpellScriptLoader
{
    class spell_karsh_quicksilver_armor_periodic_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_karsh_quicksilver_armor_periodic_AuraScript)

        void HandleEffectPeriodicUpdate(AuraEffect* /*aurEff*/)
        {
            if (Unit* caster = GetCaster())
            {
                // If close to the lava stream, handle armor heaten / removal
                if (caster->GetExactDist2d(&centerPos) < 5.5f || caster->FindNearestCreature(NPC_BOUND_FLAME, 6.0f, false))
                {
                    if (caster->HasAura(SPELL_QUICKSILVER_ARMOR))
                    {
                        caster->RemoveAurasDueToSpell(SPELL_QUICKSILVER_ARMOR);
                        caster->ToCreature()->AI()->Talk(SAY_QUICKSILVER_ARMOR);
                        caster->ToCreature()->AI()->Talk(EMOTE_QUICKSILVER_ARMOR);
                    }
                    caster->CastSpell(caster, SPELL_HEAT_WAVE, true);
                    caster->CastSpell(caster, SPELL_SUPERHEATED_ARMOR, true);
                }
            }
        }

        void Register()
        {
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_karsh_quicksilver_armor_periodic_AuraScript::HandleEffectPeriodicUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_karsh_quicksilver_armor_periodic() : SpellScriptLoader("spell_karsh_quicksilver_armor_periodic") { }


    AuraScript *GetAuraScript() const
    {
        return new spell_karsh_quicksilver_armor_periodic_AuraScript();
    }
};

class spell_karsh_quicksilver_armor : public SpellScriptLoader
{
    class spell_karsh_quicksilver_armor_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_karsh_quicksilver_armor_AuraScript)

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
                return;

            Unit* target = GetTarget();

            target->CastSpell(target, SPELL_QUICKSILVER_ARMOR, true);
            if (target->GetMap()->IsHeroic())
                target->CastSpell(target, SPELL_BOUND_FLAMES, true);

            CreatureList stalkers;
            target->GetCreatureListWithEntryInGrid(stalkers, NPC_STALKER, 200.0f);
            for (CreatureList::const_iterator itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                (*itr)->CastSpell(*itr, SPELL_LAVA_SPROUT, true);
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_karsh_quicksilver_armor_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_karsh_quicksilver_armor() : SpellScriptLoader("spell_karsh_quicksilver_armor") { }


    AuraScript *GetAuraScript() const
    {
        return new spell_karsh_quicksilver_armor_AuraScript();
    }
};


class boss_karsh_steelbender : public CreatureScript
{
    struct boss_karsh_steelbenderAI : public BossAI
    {
        boss_karsh_steelbenderAI(Creature* creature) : BossAI(creature, DATA_KARSH_STEELBENDER) { }

        uint32 cleaveTimer;
        uint32 DarkCommandTimer;

        void Reset()
        {
            cleaveTimer = urand(15000, 25000);
            me->CastSpell(me, SPELL_QUICKSILVER_PERIODIC, true);
            me->CastSpell(me, SPELL_QUICKSILVER_ARMOR, true);
            _Reset();
        }

        void KilledUnit(Unit* /*victim*/)
        {
            Talk(SAY_KILL);
        }

        void JustDied(Unit* /*Kill*/)
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void EnterCombat(Unit* /*Ent*/)
        {
            Talk(SAY_AGGRO);
            _EnterCombat();
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (cleaveTimer <= diff)
            {
                DoCastVictim(SPELL_CLEAVE);
                cleaveTimer = urand(20000, 25000);
            }
            else
                cleaveTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };

public:
    boss_karsh_steelbender() : CreatureScript("boss_karsh_steelbender") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_karsh_steelbenderAI (creature);
    }
};

class spell_superheated_quicksilver_proc : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
        {
            Unit* caster = eventInfo.GetActor();
            Unit* target = eventInfo.GetActionTarget();

            if (!caster || !target)
                return;

            PreventDefaultAction();
            if (AuraEffect * eff = caster->GetAuraEffect(sSpellMgr->GetSpellIdForDifficulty(SPELL_SUPERHEATED_ARMOR, caster), EFFECT_1))
            {
                int32 damage = eff->GetBase()->GetStackAmount();
                damage *= eff->GetSpellInfo()->Effects[EFFECT_0].BasePoints;
                caster->CastCustomSpell(target, SPELL_BURNING_METAL, &damage, NULL, NULL, true);
            }
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(aura_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_superheated_quicksilver_proc() : SpellScriptLoader("spell_superheated_quicksilver_proc") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

void AddSC_boss_karsh_steelbender()
{
    new boss_karsh_steelbender();
    new spell_karsh_quicksilver_armor_periodic();
    new spell_karsh_quicksilver_armor();
    new spell_superheated_quicksilver_proc();
}

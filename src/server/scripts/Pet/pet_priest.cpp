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
 * Scriptnames of files in this file should be prefixed with "npc_pet_pri_".
 */

#include "PassiveAI.h"
#include "PetAI.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"

class npc_pet_pri_lightwell : public CreatureScript
{
    struct ai_impl : public PassiveAI
    {
        enum
        {
            SPELL_PRIEST_LIGHTWELL_CHARGES = 59907
        };

        ai_impl(Creature* creature)
            : PassiveAI(creature)
        {
            DoCast(me, SPELL_PRIEST_LIGHTWELL_CHARGES, false);
            me->SetDisplayId(me->GetNativeDisplayId());
        }

        void EnterEvadeMode() override
        {
            if (!me->IsAlive())
                return;

            me->DeleteThreatList();
            me->CombatStop(true);
            me->ResetPlayerDamageReq();
        }
    };

public:
    npc_pet_pri_lightwell()
        : CreatureScript("npc_pet_pri_lightwell")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

class npc_pet_pri_shadowfiend : public CreatureScript
{
    struct ai_impl : public PetAI
    {
        enum
        {
            GLYPH_OF_SHADOWFIEND_MANA = 58227,
            GLYPH_OF_SHADOWFIEND      = 58228,
            SHADOWCRAWL               = 63619
        };

        ai_impl(Creature* creature)
            : PetAI(creature)
        { }

        void IsSummonedBy(Unit *summoner) override
        {
            PetAI::IsSummonedBy(summoner);

            {
                SpellInfo const * const spInfo = sSpellMgr->GetSpellInfo(SHADOWCRAWL);
                me->GetCharmInfo()->ToggleCreatureAutocast(spInfo, false);
            }

            if (Player * const player = summoner->ToPlayer())
            {
                me->SetReactState(REACT_AGGRESSIVE);
                me->Attack(player->GetSelectedUnit(), true);
            }
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spell*/, uint32* /*logDamage = nullptr*/) override
        {
            // Item - Priest T13 Shadow 4P Bonus
            if (Player * const owner = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                if (AuraEffect const * const eff = owner->GetAuraEffect(105844 , EFFECT_1))
                {
                    // Stack Shadow Orbs
                    for (int i = 0; i < eff->GetAmount(); ++i)
                        owner->CastSpell(owner, 77487 , true);
                }

            // Item - Priest T12 Shadow 2P Bonus
            if (Player * const owner = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                if (AuraEffect const * const eff = owner->GetAuraEffect(99154 , EFFECT_0))
                {
                    int32 const bonusDamage = CalculatePct(damage, 20);
                    me->CastCustomSpell(victim, 99156, &bonusDamage, NULL, NULL, true, NULL, eff, owner->GetGUID());
                }
        }

        void JustDied(Unit* killer) override
        {
            PetAI::JustDied(killer);

            Unit* const owner = me->GetOwner();
            if (owner && owner->HasAura(GLYPH_OF_SHADOWFIEND))
                owner->CastSpell(owner, GLYPH_OF_SHADOWFIEND_MANA, true);
        }
    };

public:
    npc_pet_pri_shadowfiend()
        : CreatureScript("npc_pet_pri_shadowfiend")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

void AddSC_priest_pet_scripts()
{
    new npc_pet_pri_lightwell();
    new npc_pet_pri_shadowfiend();
}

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
#include "the_botanica.h"

enum Spells
{
    SPELL_ARCANE_FORM       = 34204,
    SPELL_FIRE_FORM         = 34203,
    SPELL_FROST_FORM        = 34202,
    SPELL_SHADOW_FORM       = 34205
};

class npc_botanica_frayer : public CreatureScript
{
public: npc_botanica_frayer() : CreatureScript("npc_botanica_frayer") { }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            bool initial;

            void Reset() override
            {
                initial = true;
            }

            void RemoveForm()
            {
                me->RemoveAurasDueToSpell(SPELL_ARCANE_FORM);
                me->RemoveAurasDueToSpell(SPELL_FIRE_FORM);
                me->RemoveAurasDueToSpell(SPELL_FROST_FORM);
                me->RemoveAurasDueToSpell(SPELL_SHADOW_FORM);
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override 
            {
                if ((urand(0, 7) < 1) || initial)
                {
                    switch (spell->GetSchoolMask())
                    {
                    case SPELL_SCHOOL_ARCANE:
                        RemoveForm();
                        DoCast(SPELL_ARCANE_FORM);
                        break;
                    case SPELL_SCHOOL_FIRE:
                        RemoveForm();
                        DoCast(SPELL_FIRE_FORM);
                        break;
                    case SPELL_SCHOOL_FROST:
                        RemoveForm();
                        DoCast(SPELL_FROST_FORM);
                        break;
                    case SPELL_SCHOOL_SHADOW:
                        RemoveForm();
                        DoCast(SPELL_SHADOW_FORM);
                        break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }
};

void AddSC_the_botanica()
{
    new npc_botanica_frayer();
}

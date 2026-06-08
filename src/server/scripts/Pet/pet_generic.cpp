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
 * Scriptnames of files in this file should be prefixed with "npc_pet_gen_".
 */

#include "CombatAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

enum Mojo
{
    SAY_MOJO                = 0,

    SPELL_FEELING_FROGGY    = 43906,
    SPELL_SEDUCTION_VISUAL  = 43919
};

class npc_pet_gen_mojo : public CreatureScript
{
    public:
        npc_pet_gen_mojo() : CreatureScript("npc_pet_gen_mojo") { }

        struct npc_pet_gen_mojoAI : public ScriptedAI
        {
            npc_pet_gen_mojoAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                _victimGUID.Clear();

                if (Unit* owner = me->GetOwner())
                    me->GetMotionMaster()->MoveFollow(owner, 0.0f, 0.0f);
            }

            void EnterCombat(Unit* /*who*/) override { }
            void UpdateAI(uint32 /*diff*/) override { }

            void ReceiveEmote(Player* player, uint32 emote) override
            {
                me->HandleEmoteCommand(emote);
                Unit* owner = me->GetOwner();
                if (emote != TEXT_EMOTE_KISS || !owner || owner->GetTypeId() != TYPEID_PLAYER ||
                    owner->ToPlayer()->GetTeam() != player->GetTeam())
                {
                    return;
                }

                Talk(SAY_MOJO, player->GetGUID());

                if (_victimGUID)
                    if (Player* victim = ObjectAccessor::GetPlayer(*me, _victimGUID))
                        victim->RemoveAura(SPELL_FEELING_FROGGY);

                _victimGUID = player->GetGUID();

                DoCast(player, SPELL_FEELING_FROGGY, true);
                DoCast(me, SPELL_SEDUCTION_VISUAL, true);
                me->GetMotionMaster()->MoveFollow(player, 0.0f, 0.0f);
            }

        private:
            ObjectGuid _victimGUID;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_pet_gen_mojoAI(creature);
        }
};

class npc_gen_guardian_summon : public CreatureScript
{
    struct ai_impl : CasterAI
    {
        ai_impl(Creature* creature)
            : CasterAI(creature)
        { }

        enum castEvents
        {
            EVENT_CAST_1 = 1,
        };

        void Reset() override
        {
            Unit* owner = me->GetOwner();
            if (!owner)
                return;

            if (Player* player = owner->ToPlayer())
                if (Unit* unit = player->GetSelectedUnit())
                    me->AI()->AttackStart(unit);
        }

        void EnterCombat(Unit* who) override
        {
            uint32 spellId = me->GetCreatureTemplate()->spells[0];
            if (!spellId)
                return;
            AISpellInfo const * const aiSpellInfo = GetAISpellInfo(spellId);

            uint32 cooldown = aiSpellInfo->realCooldown;

            DoCast(spells[0]);
            cooldown += me->GetCurrentSpellCastTime(spellId);
            events.ScheduleEvent(EVENT_CAST_1, cooldown);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->GetVictim()->HasBreakableByDamageCrowdControlAura(me))
            {
                me->InterruptNonMeleeSpells(false);
                return;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 id = events.ExecuteEvent())
            {
                uint32 spellId = me->GetCreatureTemplate()->spells[id - 1];
                if (!spellId)
                    return;

                DoCast(spellId);
                uint32 casttime = me->GetCurrentSpellCastTime(spellId);
                events.ScheduleEvent(EVENT_CAST_1, (casttime ? casttime : 500) + GetAISpellInfo(spellId)->realCooldown);
            }
        }
    };

public:
    npc_gen_guardian_summon()
        : CreatureScript("npc_gen_guardian_summon")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

void AddSC_generic_pet_scripts()
{
    new npc_pet_gen_mojo();
    new npc_gen_guardian_summon();
}

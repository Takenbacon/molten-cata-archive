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
    EMOTE_AGGRO,
    SAY_KILL,
    SAY_DEATH,
    SAY_SKULLCRAKER,
    EMOTE_SKULLCRACKER
};

enum Spells
{
    SPELL_CALL_FOR_HELP             = 82137,
    SPELL_CHAINS_OF_WOE             = 75539,
    SPELL_CHAINS_OF_WOE_CHAIN       = 75441,
    SPELL_CHAINS_OF_WOE_TELEPORT    = 75464,
    SPELL_CHAINS_OF_WOE_TELEPORT_H  = 95311,

    SPELL_QUAKE                     = 75272,
    SPELL_QUAKE_TRIGGER             = 75379,
    SPELL_QUAKE_SUMMON              = 75372,
    // Normal
    SPELL_WOUNDING_STRIKE           = 69651,
    SPELL_THE_SKULLCRAKER           = 75543,
    // Heroic
    SPELL_WOUNDING_STRIKE_H         = 93452,
    SPELL_THE_SKULLCRAKER_H         = 93453,
};

class boss_romogg_bonecrusher : public CreatureScript
{
    struct boss_romogg_bonecrusherAI : public BossAI
    {
        boss_romogg_bonecrusherAI(Creature* creature) : BossAI(creature, DATA_ROMOGG_BONECRUSHER) { }

        uint32 WoundingStrikeTimer;
        bool ChainsOfWoeCounter;
        uint32 QuakeTimer;

        void Reset()
        {
            ChainsOfWoeCounter = false;

            QuakeTimer = urand(15000, 25000);
            WoundingStrikeTimer = urand(5000, 15000);
            me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.0f, true, false, false);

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
            Talk(EMOTE_AGGRO);

            me->CastSpell(me, SPELL_CALL_FOR_HELP, false);

            _EnterCombat();
        }

        void JustSummoned(Creature* creature)
        {
            if (creature->GetEntry() == NPC_CHAINS_OF_WOE)
            {
                Map::PlayerList const& players = instance->instance->GetPlayers();

                if (!players.isEmpty())
                {
                    float x, y, z;
                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        if (Player * player = itr->GetSource())
                        {
                            creature->GetRandomPoint(*me, 1.0f, x, y, z);
                            player->NearTeleportTo(x, y, z, player->GetOrientation());
                            creature->CastSpell(player, SPELL_CHAINS_OF_WOE_CHAIN, true);
                        }
                }

                me->CastSpell(me, SPELL_THE_SKULLCRAKER, false);
                Talk(SAY_SKULLCRAKER);
                Talk(EMOTE_SKULLCRACKER);
            }
            else if (creature->GetEntry() == NPC_QUAKE)
            {
                // At quake summon, cast visual and spawn trigger.
                creature->CastSpell(creature, SPELL_QUAKE_TRIGGER, true, NULL, NULL, me->GetGUID());
            }
            else if (creature->GetEntry() == NPC_ANGERED_EARTH)
                DoZoneInCombat(creature);

            BossAI::JustSummoned(creature);
        }

        void SpellHitTarget(Unit* target, const SpellInfo* spell)
        {
            if (spell->Id == SPELL_CALL_FOR_HELP)
                me->CallForHelp(30.0f);
            else if (spell->Id == SPELL_QUAKE)
                target->CastSpell(target, SPELL_QUAKE_SUMMON, true, NULL, NULL, me->GetGUID());
        }

        void UpdateAI(uint32 Diff)
        {
            if (!UpdateVictim())
                return;

            // Chains of Woe on 66% and 33% of health
            if ((me->GetHealthPct() < 66.0f && !ChainsOfWoeCounter && me->GetHealthPct() > 33.0f) || (me->GetHealthPct() < 33.0f && ChainsOfWoeCounter))
            {
                ChainsOfWoeCounter = !ChainsOfWoeCounter;

                me->CastSpell(me, SPELL_CHAINS_OF_WOE, false);
            }

            if (WoundingStrikeTimer <= Diff)
            {
                if (me->IsNonMeleeSpellCasted(false))
                    return;

                DoCastVictim(IsHeroic() ? SPELL_WOUNDING_STRIKE_H : SPELL_WOUNDING_STRIKE);

                WoundingStrikeTimer = urand(15000, 30000);
            }
            else
                WoundingStrikeTimer -= Diff;

            if (QuakeTimer <= Diff)
            {
                if (me->IsNonMeleeSpellCasted(false))
                    return;

                me->CastSpell(me, SPELL_QUAKE, false);

                QuakeTimer = urand(20000, 25000);
            }
            else
                QuakeTimer -= Diff;

            DoMeleeAttackIfReady();
        }
    };

public:
    boss_romogg_bonecrusher() : CreatureScript("boss_romogg_bonecrusher") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_romogg_bonecrusherAI (creature);
    }
};

void AddSC_boss_romogg_bonecrusher()
{
    new boss_romogg_bonecrusher();
}
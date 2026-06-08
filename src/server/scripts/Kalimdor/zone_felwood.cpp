/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

/* ScriptData
SDName: Felwood
SD%Complete: 95
SDComment: Quest support:
SDCategory: Felwood
EndScriptData */

/* ContentData
EndContentData */

#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"

enum Wispnapping
{
    SPELL_CAPTURE_WISP_HORDE            = 90114, // from item
    SPELL_CAPTURE_WISP_ALLY             = 90156,
    SPELL_CAPTURE_WISP_VISUAL           = 90112, // target any
    SPELL_CAPTURE_WISP_VISUAL_2         = 90156, // target pre-def
};

class npc_talonbranch_wisp : public CreatureScript
{
public:
    npc_talonbranch_wisp() : CreatureScript("npc_talonbranch_wisp") { }


    struct npc_talonbranch_wispAI : public ScriptedAI
    {
        npc_talonbranch_wispAI(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid playerGUID;

        void Reset()
        {
            playerGUID.Clear();
        }

        void MovementInform(uint32 uiType, uint32 /*uiPointId*/)
        {
            if (uiType == POINT_MOTION_TYPE)
            {
                if (playerGUID)
                    if (Player * const player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        player->KilledMonsterCredit(me->GetEntry());
                me->ForcedDespawn(1000);
            }
        }

        void SpellHit(Unit* caster, SpellInfo const* spell)
        {
            if (spell->Id == SPELL_CAPTURE_WISP_HORDE || spell->Id == SPELL_CAPTURE_WISP_ALLY)
            {
                caster->CastSpell(me, SPELL_CAPTURE_WISP_VISUAL, true);
                caster->CastSpell(me, SPELL_CAPTURE_WISP_VISUAL_2, true);
                Position pos;
                caster->GetPosition(&pos);
                me->GetMotionMaster()->MovePoint(1, pos);
                playerGUID = caster->GetTypeId() == TYPEID_PLAYER ? caster->GetGUID() : ObjectGuid::Empty;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_talonbranch_wispAI(creature);
    }
};

class npc_felwood_rainbow : public CreatureScript
{
public:
    npc_felwood_rainbow() : CreatureScript("npc_felwood_rainbow") { }


    struct npc_felwood_rainbowAI : public ScriptedAI
    {
        npc_felwood_rainbowAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            if (Creature* imp = GetClosestCreatureWithEntry(me, 47369, 10.f))
                me->CastSpell(imp, 95224, true);

            me->CastSpell(me, 88509, true);
            me->ForcedDespawn(1000);
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spell)
        {
            if (spell->Id == 89620)
                if (target->GetTypeId() == TYPEID_UNIT && target->GetEntry() == 47369)
                {
                    target->ToCreature()->AI()->Talk(0);
                    if (Player * const owner = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                        owner->ToPlayer()->KilledMonsterCredit(48227);
                }
        }

        void AttackStart(Unit* /*who*/) override { }
        void EnterCombat(Unit* /*who*/) override { }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_felwood_rainbowAI(creature);
    }
};

class npc_impsy : public CreatureScript
{
public:
    npc_impsy() : CreatureScript("npc_impsy") { }


    struct npc_impsyAI : public ScriptedAI
    {
        npc_impsyAI(Creature* creature) : ScriptedAI(creature) { }

        void SpellHit(Unit* who, SpellInfo const* spell)
        {
            if (spell->Id == 88354)
            {
                me->CastSpell(who, 88330, true);
                if (Creature* impsy = who->SummonCreature(47360, who->GetPositionX(), who->GetPositionY(), who->GetPositionZ(), 0.f, TEMPSUMMON_TIMED_DESPAWN, 60000))
                    impsy->CastSpell(who, 86319, true);

                if (Player * caster = who->ToPlayer())
                    caster->KilledMonsterCredit(47365);

                me->ForcedDespawn();
            }
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth())
            {
                if (Player * player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                    if (player->GetQuestStatus(28000) == QUEST_STATUS_INCOMPLETE)
                    {
                        me->SetHealth(1);
                        damage = 0;
                    }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_impsyAI(creature);
    }
};

class spell_impsy_captured : public SpellScriptLoader
{
    public:
        spell_impsy_captured() : SpellScriptLoader("spell_impsy_captured_periodic") { }

        class spell_impsy_captured_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_impsy_captured_AuraScript)

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                if (Creature* creature = GetClosestCreatureWithEntry(GetTarget(), 47360, 10.f))
                    creature->AI()->Talk(0);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_impsy_captured_AuraScript::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_impsy_captured_AuraScript();
        }
};

void AddSC_felwood()
{
    new npc_talonbranch_wisp();
    new npc_felwood_rainbow();
    new npc_impsy();
    new spell_impsy_captured();
}

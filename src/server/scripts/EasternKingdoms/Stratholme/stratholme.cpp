/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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
SDName: Stratholme
SD%Complete: 100
SDComment: Misc mobs for instance. go-script to apply aura and start event for quest 8945
SDCategory: Stratholme
EndScriptData */

/* ContentData
go_gauntlet_gate
npc_freed_soul
npc_restless_soul
npc_spectral_ghostly_citizen
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "stratholme.h"
#include "Group.h"
#include "Player.h"
#include "SpellInfo.h"

/*######
## go_gauntlet_gate (this is the _first_ of the gauntlet gates, two exist)
######*/

class go_gauntlet_gate : public GameObjectScript
{
public:
    go_gauntlet_gate() : GameObjectScript("go_gauntlet_gate") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        InstanceScript* instance = go->GetInstanceScript();

        if (!instance)
            return false;

        if (instance->GetData(DATA_BARON_RUN) != NOT_STARTED)
            return false;

        if (Group* group = player->GetGroup())
        {
            for (GroupReference* itr = group->GetFirstMember(); itr != NULL; itr = itr->next())
            {
                Player* pGroupie = itr->GetSource();
                if (!pGroupie)
                    continue;

                if (pGroupie->GetQuestStatus(QUEST_DEAD_MAN_PLEA) == QUEST_STATUS_INCOMPLETE &&
                    !pGroupie->HasAura(SPELL_BARON_ULTIMATUM) &&
                    pGroupie->GetMap() == go->GetMap())
                    pGroupie->CastSpell(pGroupie, SPELL_BARON_ULTIMATUM, true);
            }
        } else if (player->GetQuestStatus(QUEST_DEAD_MAN_PLEA) == QUEST_STATUS_INCOMPLETE &&
                    !player->HasAura(SPELL_BARON_ULTIMATUM) &&
                    player->GetMap() == go->GetMap())
                    player->CastSpell(player, SPELL_BARON_ULTIMATUM, true);

        instance->SetData(DATA_BARON_RUN, IN_PROGRESS);
        return false;
    }

};

/*######
## npc_restless_soul
######*/

enum RestlessSoul
{
    // Spells
    SPELL_EGAN_BLASTER      = 17368,
    SPELL_SOUL_FREED        = 17370,

    // Quest
    QUEST_RESTLESS_SOUL     = 5282,

    // Creatures
    NPC_RESTLESS            = 11122,
    NPC_FREED               = 11136
};

class npc_restless_soul : public CreatureScript
{
public:
    npc_restless_soul() : CreatureScript("npc_restless_soul") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_restless_soulAI(creature);
    }

    struct npc_restless_soulAI : public ScriptedAI
    {
        npc_restless_soulAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            Tagger.Clear();
            Die_Timer = 5000;
            Tagged = false;
        }

        ObjectGuid Tagger;
        uint32 Die_Timer;
        bool Tagged;

        void Reset() override
        {
            Initialize();
        }

        void EnterCombat(Unit* /*who*/) override { }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (Tagged || spell->Id != SPELL_EGAN_BLASTER)
                return;

            Player* player = caster->ToPlayer();
            if (!player || player->GetQuestStatus(QUEST_RESTLESS_SOUL) != QUEST_STATUS_INCOMPLETE)
                return;

            Tagged = true;
            Tagger = caster->GetGUID();
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->CastSpell(summoned, SPELL_SOUL_FREED, false);

            if (Player* player = ObjectAccessor::GetPlayer(*me, Tagger))
                summoned->GetMotionMaster()->MoveFollow(player, 0.0f, 0.0f);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Tagged)
                me->SummonCreature(NPC_FREED, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 300000);
        }

        void UpdateAI(uint32 diff) override
        {
            if (Tagged)
            {
                if (Die_Timer <= diff)
                {
                    if (Unit* temp = ObjectAccessor::GetUnit(*me, Tagger))
                    {
                        if (Player* player = temp->ToPlayer())
                            player->KilledMonsterCredit(NPC_RESTLESS, me->GetGUID());
                        me->Kill(me);
                    }
                }
                else
                    Die_Timer -= diff;
            }
        }
    };

};

/*######
## npc_spectral_ghostly_citizen
######*/

enum GhostlyCitizenSpells
{
    // Ghostly Citizen
    SPELL_DAZED                 = 1604,
    SPELL_VEIL_OF_SHADOW        = 22687,
    // Spectral Citizen
    SPELL_DEBILITATING_TOUCH    = 16333,
    SPELL_HAUNTING_PHANTOMS     = 16336,
    // Etc.
    SPELL_SLAP                  = 6754
};

enum Citizens
{
    NPC_GHOSTLY_CITIZEN         = 10385,
    NPC_SPECTRAL_CITIZEN        = 10384
};

class npc_spectral_ghostly_citizen : public CreatureScript
{
public:
    npc_spectral_ghostly_citizen() : CreatureScript("npc_spectral_ghostly_citizen") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_spectral_ghostly_citizenAI(creature);
    }

    struct npc_spectral_ghostly_citizenAI : public ScriptedAI
    {
        npc_spectral_ghostly_citizenAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            Die_Timer = 5000;
            Dazed_Timer = 4000;
            VeilOfShadow_Timer = 2000;
            HauntingPhantoms_Timer = 10000;
            DebilitatingTouch_Timer = 2000;

            Tagged = false;
        }

        uint32 Die_Timer;
        uint32 Dazed_Timer;
        uint32 VeilOfShadow_Timer;
        uint32 HauntingPhantoms_Timer;
        uint32 DebilitatingTouch_Timer;

        bool Tagged;

        void Reset() override
        {
            Initialize();
        }

        void EnterCombat(Unit* /*who*/) override { }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (!Tagged && spell->Id == SPELL_EGAN_BLASTER)
                Tagged = true;
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Tagged)
            {
                for (uint32 i = 1; i <= 4; ++i)
                {
                     //100%, 50%, 33%, 25% chance to spawn
                     if (urand(1, i) == 1)
                         DoSummon(NPC_RESTLESS, me, 20.0f, 600000);
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (me->GetEntry() == NPC_SPECTRAL_CITIZEN)
            {
                if (Dazed_Timer <= diff)
                {
                    DoCastVictim(SPELL_DAZED);
                    Dazed_Timer = 9000;
                }
                else Dazed_Timer -= diff;

                if (VeilOfShadow_Timer <= diff)
                {
                    DoCastVictim(SPELL_VEIL_OF_SHADOW);
                    VeilOfShadow_Timer = 8000;
                }
                else VeilOfShadow_Timer -= diff;
            }
            else if (me->GetEntry() == NPC_GHOSTLY_CITIZEN)
            {
                if (HauntingPhantoms_Timer <= diff)
                {
                    if (Unit* Victim = me->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0))
                        DoCast(Victim, SPELL_HAUNTING_PHANTOMS);
                    HauntingPhantoms_Timer = 300000;
                }
                else HauntingPhantoms_Timer -= diff;

                if (DebilitatingTouch_Timer <= diff)
                {
                    DoCastVictim(SPELL_DEBILITATING_TOUCH);
                    DebilitatingTouch_Timer = 17000;
                }
                else DebilitatingTouch_Timer -= diff;
            }

            if (Tagged)
            {
                if (Die_Timer <= diff)
                    me->Kill(me);
                else Die_Timer -= diff;
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

        void ReceiveEmote(Player* player, uint32 emote) override
        {
            switch (emote)
            {
                case TEXT_EMOTE_DANCE:
                    EnterEvadeMode();
                    break;
                case TEXT_EMOTE_RUDE:
                    if (me->IsWithinDistInMap(player, 5))
                        DoCast(player, SPELL_SLAP, false);
                    else
                        me->HandleEmoteCommand(EMOTE_ONESHOT_RUDE);
                    break;
                case TEXT_EMOTE_WAVE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_WAVE);
                    break;
                case TEXT_EMOTE_BOW:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                    break;
                case TEXT_EMOTE_KISS:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_FLEX);
                    break;
            }
        }
    };

};

enum MiniBosses
{
    NPC_SOTHOS      = 16102,
    NPC_JARIEN      = 16101
};

class npc_jarien_and_sothos_trigger : public CreatureScript
{
public:
    npc_jarien_and_sothos_trigger() : CreatureScript("npc_jarien_and_sothos_trigger") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_jarien_and_sothos_triggerAI(creature);
    }

    struct npc_jarien_and_sothos_triggerAI : public ScriptedAI
    {
        npc_jarien_and_sothos_triggerAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize() { }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == 1 && data == 1)
            {
                if (Creature* Sothos = me->SummonCreature(NPC_SOTHOS, 3411.1638f, -3065.3559f, 136.5244f, 0.5831f))
                    if (Unit* Victim = me->SelectNearestTarget(10.0f))
                        Sothos->AI()->AttackStart(Victim);
                    
                if (Creature* Sothos = me->SummonCreature(NPC_JARIEN, 3437.9809f, -3046.8906f, 136.5314f, 3.7326f))
                    if (Unit* Victim = me->SelectNearestTarget(10.0f))
                        Sothos->AI()->AttackStart(Victim);
            }
        }

    };
};

// Used by Spectral Citizens

enum Phantoms
{
    SPELL_SUMMON_WRATH_PHANTOM     = 16335,
    SPELL_SUMMON_SPITEFUL_PHANTOM  = 16334
};

class spell_haunting_phantoms : public SpellScriptLoader
{
public:
    spell_haunting_phantoms() : SpellScriptLoader("spell_haunting_phantoms") { }

private:
    class spell_haunting_phantoms_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_haunting_phantoms_AuraScript);

        void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
        {
            isPeriodic = true;
            amplitude = 15 * IN_MILLISECONDS;
        }

        void HandleDummyTick(AuraEffect const* aurEff)
        {
            PreventDefaultAction();

            bool Selector = irand(0, 1);

            if (Unit* Victim = GetTarget())
            {
                if (Selector)
                {
                    Victim->CastSpell(Victim, SPELL_SUMMON_SPITEFUL_PHANTOM, true);
                }
                else
                {
                    Victim->CastSpell(Victim, SPELL_SUMMON_WRATH_PHANTOM, true);
                }
            }
        }

        void HandleUpdatePeriodic(AuraEffect* aurEff)
        {
            aurEff->CalculatePeriodic(GetCaster());
        }

        void Register() override
        {
            DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_haunting_phantoms_AuraScript::CalcPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_haunting_phantoms_AuraScript::HandleDummyTick, EFFECT_0, SPELL_AURA_DUMMY);
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_haunting_phantoms_AuraScript::HandleUpdatePeriodic, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_haunting_phantoms_AuraScript();
    }
};

// Used by item (24287) to make Airius hostile

Position const Positions[5] =
{
    { 3668.67f, -3615.04f, 137.77f, 4.54f },
    { 3664.94f, -3614.78f, 137.49f, 5.08f },
    { 3661.42f, -3616.55f, 137.46f, 5.35f },
    { 3657.86f, -3618.30f, 137.40f, 5.70f },
    { 3657.63f, -3621.24f, 137.74f, 5.97f }
};

uint32 const Entries[5] = { 17913, 17911, 17910, 17914, 17912 };

float Gameobjects[17][9] =
{
    { 182072.0f, 3676.3f, -3637.77f, 150.766f, 2.21834f, 0, 0, 0.895329f, 0.445406f },
    { 182072.0f, 3680.86f, -3644.45f, 150.394f, 0.65147f, 0, 0, 0.320005f, 0.947416f },
    { 182072.0f, 3670.55f, -3629.58f, 164.292f, 3.7813f, 0, 0, 0.949281f, -0.31443f },
    { 182071.0f, 3671.21f, -3628.02f, 139.944f, 0.172363f, 0, 0, 0.086075f, 0.996289f },
    { 182071.0f, 3668.28f, -3628.68f, 139.944f, 2.94089f, 0, 0, 0.994969f, 0.100182f },
    { 182071.0f, 3690.96f, -3644.84f, 150.472f, 4.28791f, 0, 0, 0.840193f, -0.542287f },
    { 182071.0f, 3681.39f, -3623.82f, 146.995f, 3.7774f, 0, 0, 0.949893f, -0.312575f },
    { 182071.0f, 3671.84f, -3631.23f, 169.458f, 2.19481f, 0, 0, 0.890027f, 0.455907f },
    { 182071.0f, 3674.15f, -3635.58f, 162.46f, 2.08485f, 0, 0, 0.86363f, 0.504126f },
    { 182071.0f, 3667.09f, -3624.71f, 148.081f, 5.26573f, 0, 0, 0.487068f, -0.873364f },
    { 182071.0f, 3674.34f, -3635.08f, 154.887f, 2.17519f, 0, 0, 0.885511f, 0.464618f },
    { 182071.0f, 3673.38f, -3645.99f, 150.796f, 0.394683f, 0, 0, 0.196063f, 0.980591f },
    { 182071.0f, 3664.39f, -3638.14f, 140.384f, 0.987666f, 0, 0, 0.474004f, 0.880522f },
    { 182071.0f, 3680.14f, -3652.72f, 140.639f, 4.72695f, 0, 0, 0.70194f, -0.712236f },
    { 182071.0f, 3671.68f, -3643.77f, 139.943f, 4.22822f, 0, 0, 0.855999f, -0.516977f },
    { 182071.0f, 3683.72f, -3648.49f, 140.638f, 5.38276f, 0, 0, 0.435158f, -0.900354f },
    { 182071.0f, 3687.4f, -3644.84f, 140.638f, 0.00278f, 0, 0, 0.00139f, 0.999999f }
};

class spell_douse_eternal_flames : public SpellScriptLoader
{
public:
    spell_douse_eternal_flames() : SpellScriptLoader("spell_douse_eternal_flames") { }

    class spell_douse_eternal_flames_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_douse_eternal_flames_SpellScript);

    public:
        spell_douse_eternal_flames_SpellScript() { }
    private:
        void HandleSendEvent(SpellEffIndex effIndex)
        {
            Unit* caster = GetCaster();

            if (Creature* airius = caster->FindNearestCreature(NPC_AIRIUS, 30.0f))
            {
                if (airius->getFaction() != 14)
                {
                    airius->setFaction(14);
                    airius->AI()->AttackStart(caster);

                    for (uint8 i = 0; i < 5; i++)
                        if (Creature* summoned = airius->SummonCreature(Entries[i], Positions[i], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 3000000))
                            summoned->setFaction(14);

                    for (uint8 j = 0; j < 17; j++)
                        airius->SummonGameObject(uint32(Gameobjects[j][0]), Gameobjects[j][1], Gameobjects[j][2], Gameobjects[j][3], Gameobjects[j][4], Gameobjects[j][5], Gameobjects[j][6], Gameobjects[j][7], Gameobjects[j][8]);
                }
            }
        };

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_douse_eternal_flames_SpellScript::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_douse_eternal_flames_SpellScript();
    }
};

void AddSC_stratholme()
{
    new go_gauntlet_gate();
    new npc_restless_soul();
    new npc_spectral_ghostly_citizen();
    new npc_jarien_and_sothos_trigger();
    new spell_haunting_phantoms();
    new spell_douse_eternal_flames();
}

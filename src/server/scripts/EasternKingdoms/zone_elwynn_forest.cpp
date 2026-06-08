/*
 * Copyright (C) 2005-2011 MaNGOS <http://www.getmangos.com/>
 *
 * Copyright (C) 2008-2011 Trinity <http://www.trinitycore.org/>
 *
 * Copyright (C) 2006-2011 ScriptDev2 <http://www.scriptdev2.com/>
 *
 * Copyright (C) 2010-2011 Project Trinity <http://www.projecttrinity.org/>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/* ScriptData
SDName: Elwynn_Forest
SD%Complete: 50
SDComment: Quest support: 1786
SDCategory: Elwynn Forest
EndScriptData */

/* ContentData
npc_henze_faulk
EndContentData */

#include "ScriptPCH.h"


enum
{
    SPELL_RENEWEDLIFE           = 93097,
    NPC_INJURED_SOLDIER_DUMMY   = 50378
};

class npc_injured_soldier : public CreatureScript
{
public:
    npc_injured_soldier() : CreatureScript("npc_injured_soldier") { }

    struct npc_injured_soldierAI : public ScriptedAI
    {
        npc_injured_soldierAI(Creature* creature) : ScriptedAI(creature) { }

        bool IsHealed;
        uint32 RunTimer;
        uint8 Phase;

        void Reset()
        {
            me->SetCreatorGUID(ObjectGuid::Empty);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_14);
            me->SetFlag(UNIT_FIELD_BYTES_1, 7);
            IsHealed = false;
            RunTimer = 2000;
            Phase = 0;
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell)
        {
            if (spell->Id == SPELL_RENEWEDLIFE)
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_14);
                me->RemoveFlag(UNIT_FIELD_BYTES_1, 7);
                IsHealed = true;
            }
        }
        void UpdateAI(uint32 diff)
        {
            if (!IsHealed)
                return;

            if (Player* pOwner = me->GetPlayer(*me, me->GetCreatorGUID()))
            {
                if (RunTimer <= diff)
                {
                    switch (Phase)
                    {
                        case 0:
                        {
                            switch (urand(0, 3))
                            {
                                //I'm really lazy ;)
                                case 0: me->MonsterSay("Bless you, hero!", 0, ObjectGuid::Empty); break;
                                case 1: me->MonsterSay("I will fear no evil!", 0, ObjectGuid::Empty); break;
                                case 2: me->MonsterSay("Thank the Light!", 0, ObjectGuid::Empty); break;
                                case 3: me->MonsterSay("You're $p! The hero that everyone has been talking about! Thank you!", 0, pOwner->GetGUID()); break;
                                default: break;
                            }
                            me->HandleEmoteCommand(EMOTE_ONESHOT_WAVE);
                            pOwner->KilledMonsterCredit(me->GetEntry());
                            RunTimer = 2000;
                            Phase++;
                            break;
                        }
                        case 1:
                        {
                            if (Creature* Dummy = me->FindNearestCreature(NPC_INJURED_SOLDIER_DUMMY, 300.0f, true))
                            {
                                me->GetMotionMaster()->MovePoint(1, Dummy->GetPositionX(), Dummy->GetPositionY(), Dummy->GetPositionZ());
                                RunTimer = 8000;
                                Phase++;
                            }
                            break;
                        }
                        case 2: me->DespawnOrUnsummon(); break;
                        default: break;
                    }
                } else RunTimer -= diff;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_injured_soldierAI (creature);
    }
};

void AddSC_elwynn_forest()
{
    new npc_injured_soldier();
}

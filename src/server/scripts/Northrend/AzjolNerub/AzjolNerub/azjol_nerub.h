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

#ifndef AZJOL_NERUB_H_
#define AZJOL_NERUB_H_

#define AzjolNerubScriptName "instance_azjol_nerub"
#define DataHeader           "AN"

uint32 const EncounterCount = 3;

static const Position aLineOffset = { 513.422f, 564.5707f, 734.571655f };
static const Position aCrusherWps[2][8] =
{
    {
        { 477.015f, 618.4000f, 771.515015f, 2.35f },
        { 486.140f, 610.5179f, 771.260052f },
        { 489.755f, 607.5633f, 766.518738f },
        { 494.431f, 603.7604f, 760.365601f },
        { 499.425f, 599.7172f, 753.765259f },
        { 507.141f, 593.0521f, 743.404175f },
        { 513.955f, 587.4953f, 736.224609f },
        { 521.072f, 576.4130f, 734.398071f }
    },
    {
        { 583.091f, 617.3709f, 771.551025f, 0.64f },
        { 575.324f, 610.9035f, 771.461731f },
        { 569.941f, 606.5845f, 764.992431f },
        { 564.042f, 601.8233f, 757.257385f },
        { 557.957f, 596.8238f, 749.187561f },
        { 550.301f, 590.2249f, 738.912720f },
        { 543.573f, 584.5316f, 731.680786f },
        { 535.952f, 576.5536f, 732.850525f }
    }
};
static const Position aTopStairsWps[4] =
{
    { 553.030f, 563.1590f, 730.031f },
    { 563.279f, 568.6032f, 727.705f },
    { 578.770f, 574.9810f, 726.622f },
    { 593.057f, 575.0361f, 724.669f },
};

static const Position aBotStairWps[9] =
{
    { 581.447f, 608.841f, 739.405f },
    { 588.712f, 598.123f, 739.115f },
    { 594.292f, 590.939f, 731.241f },
    { 596.917f, 587.417f, 727.414f },
    { 598.917f, 584.917f, 726.414f },
    { 601.917f, 580.667f, 724.914f },
    { 605.417f, 576.167f, 723.164f },
    { 605.917f, 575.167f, 722.664f },
    { 609.043f, 570.895f, 721.084f }
};

static const Position aRegularWps[22] =
{
    { 609.333f, 567.111f, 720.095f },
    { 612.929f, 556.882f, 715.908f },
    { 621.984f, 546.945f, 710.467f },
    { 622.944f, 541.090f, 708.020f },
    { 622.684f, 534.442f, 703.211f },
    { 619.397f, 527.389f, 698.106f },
    { 609.121f, 516.687f, 696.424f },
    { 606.871f, 514.187f, 696.424f },
    { 605.621f, 512.937f, 696.424f },
    { 588.371f, 511.437f, 695.424f },
    { 585.121f, 511.187f, 697.174f },
    { 569.833f, 513.482f, 698.379f },
    { 563.475f, 513.812f, 697.239f },
    { 555.322f, 518.876f, 691.650f },
    { 553.822f, 519.876f, 690.400f },
    { 552.072f, 520.626f, 690.150f },
    { 540.572f, 527.376f, 688.150f },
    { 533.572f, 531.376f, 683.150f },
    { 530.322f, 533.376f, 680.650f },
    { 527.072f, 535.126f, 678.650f },
    { 526.322f, 535.626f, 678.400f },
    { 517.572f, 540.626f, 676.150f }
};

static const Position aLeftSideWpsFull[34] =
{
    { 583.091f, 617.3709f, 771.551025f, 0.64f },
    { 575.324f, 610.9035f, 771.461731f },
    { 569.941f, 606.5845f, 764.992431f },
    { 564.042f, 601.8233f, 757.257385f },
    { 557.957f, 596.8238f, 749.187561f },
    { 550.301f, 590.2249f, 738.912720f },
    { 543.573f, 584.5316f, 731.680786f },
    { 535.952f, 576.5536f, 732.850525f },
    { 553.030f, 563.1590f, 730.031f },
    { 563.279f, 568.6032f, 727.705f },
    { 578.770f, 574.9810f, 726.622f },
    { 593.057f, 575.0361f, 724.669f },
    { 609.333f, 567.111f, 720.095f },
    { 612.929f, 556.882f, 715.908f },
    { 621.984f, 546.945f, 710.467f },
    { 622.944f, 541.090f, 708.020f },
    { 622.684f, 534.442f, 703.211f },
    { 619.397f, 527.389f, 698.106f },
    { 609.121f, 516.687f, 696.424f },
    { 606.871f, 514.187f, 696.424f },
    { 605.621f, 512.937f, 696.424f },
    { 588.371f, 511.437f, 695.424f },
    { 585.121f, 511.187f, 697.174f },
    { 569.833f, 513.482f, 698.379f },
    { 563.475f, 513.812f, 697.239f },
    { 555.322f, 518.876f, 691.650f },
    { 553.822f, 519.876f, 690.400f },
    { 552.072f, 520.626f, 690.150f },
    { 540.572f, 527.376f, 688.150f },
    { 533.572f, 531.376f, 683.150f },
    { 530.322f, 533.376f, 680.650f },
    { 527.072f, 535.126f, 678.650f },
    { 526.322f, 535.626f, 678.400f },
    { 517.572f, 540.626f, 676.150f }
};

static const Position aRightSideWpsFull[34] =
{
    { 477.015f, 618.4000f, 771.515015f, 2.35f },
    { 486.140f, 610.5179f, 771.260052f },
    { 489.755f, 607.5633f, 766.518738f },
    { 494.431f, 603.7604f, 760.365601f },
    { 499.425f, 599.7172f, 753.765259f },
    { 507.141f, 593.0521f, 743.404175f },
    { 513.955f, 587.4953f, 736.224609f },
    { 521.072f, 576.4130f, 734.398071f },
    { 553.030f, 563.1590f, 730.031f },
    { 563.279f, 568.6032f, 727.705f },
    { 578.770f, 574.9810f, 726.622f },
    { 593.057f, 575.0361f, 724.669f },
    { 609.333f, 567.111f, 720.095f },
    { 612.929f, 556.882f, 715.908f },
    { 621.984f, 546.945f, 710.467f },
    { 622.944f, 541.090f, 708.020f },
    { 622.684f, 534.442f, 703.211f },
    { 619.397f, 527.389f, 698.106f },
    { 609.121f, 516.687f, 696.424f },
    { 606.871f, 514.187f, 696.424f },
    { 605.621f, 512.937f, 696.424f },
    { 588.371f, 511.437f, 695.424f },
    { 585.121f, 511.187f, 697.174f },
    { 569.833f, 513.482f, 698.379f },
    { 563.475f, 513.812f, 697.239f },
    { 555.322f, 518.876f, 691.650f },
    { 553.822f, 519.876f, 690.400f },
    { 552.072f, 520.626f, 690.150f },
    { 540.572f, 527.376f, 688.150f },
    { 533.572f, 531.376f, 683.150f },
    { 530.322f, 533.376f, 680.650f },
    { 527.072f, 535.126f, 678.650f },
    { 526.322f, 535.626f, 678.400f },
    { 517.572f, 540.626f, 676.150f }
};

static const Position aBotsideWpsFull[31] =
{
    { 581.447f, 608.841f, 739.405f },
    { 588.712f, 598.123f, 739.115f },
    { 594.292f, 590.939f, 731.241f },
    { 596.917f, 587.417f, 727.414f },
    { 598.917f, 584.917f, 726.414f },
    { 601.917f, 580.667f, 724.914f },
    { 605.417f, 576.167f, 723.164f },
    { 605.917f, 575.167f, 722.664f },
    { 609.043f, 570.895f, 721.084f },
    { 609.333f, 567.111f, 720.095f },
    { 612.929f, 556.882f, 715.908f },
    { 621.984f, 546.945f, 710.467f },
    { 622.944f, 541.090f, 708.020f },
    { 622.684f, 534.442f, 703.211f },
    { 619.397f, 527.389f, 698.106f },
    { 609.121f, 516.687f, 696.424f },
    { 606.871f, 514.187f, 696.424f },
    { 605.621f, 512.937f, 696.424f },
    { 588.371f, 511.437f, 695.424f },
    { 585.121f, 511.187f, 697.174f },
    { 569.833f, 513.482f, 698.379f },
    { 563.475f, 513.812f, 697.239f },
    { 555.322f, 518.876f, 691.650f },
    { 553.822f, 519.876f, 690.400f },
    { 552.072f, 520.626f, 690.150f },
    { 540.572f, 527.376f, 688.150f },
    { 533.572f, 531.376f, 683.150f },
    { 530.322f, 533.376f, 680.650f },
    { 527.072f, 535.126f, 678.650f },
    { 526.322f, 535.626f, 678.400f },
    { 517.572f, 540.626f, 676.150f }
};

static const Position aHadronoxEarlyWps[8] =
{
    { 517.6451f, 540.6312f, 675.8938f },
    { 526.3951f, 535.3812f, 678.6438f },
    { 529.8951f, 533.3812f, 680.6438f },
    { 533.6451f, 531.1312f, 683.1438f },
    { 540.6451f, 527.1312f, 688.3938f },
    { 552.8951f, 519.8812f, 690.3938f },
    { 553.6451f, 519.3812f, 690.6438f },
    { 557.67f, 516.68f, 693.45697f, 5.82f }
};

enum DataTypes
{
    // Encounter States/Boss GUIDs
    DATA_KRIKTHIR_THE_GATEWATCHER   = 0,
    DATA_HADRONOX                   = 1,
    DATA_ANUBARAK                   = 2,

    // Additional Data
    DATA_WATCHER_GASHRA             = 3,
    DATA_WATCHER_SILTHIK            = 4,
    DATA_WATCHER_NARJIL             = 5,

    TYPE_CRUSHERS_DEAD              = 0,
    TYPE_HADRONOX_DENIED            = 1,
    TYPE_CRUSHER_INTRO              = 2,
    TYPE_WATCHERS_DEAD              = 3,

    MAX_DATA
};

enum CreatureIds
{
    NPC_KRIKTHIR                    = 28684,
    NPC_HADRONOX                    = 28921,
    NPC_ANUBARAK                    = 29120,

    NPC_WATCHER_NARJIL              = 28729,
    NPC_WATCHER_GASHRA              = 28730,
    NPC_WATCHER_SILTHIK             = 28731,

    NPC_ANUBAR_CRUSHER              = 28922,
    NPC_INTRO_CHAMPION              = 29117,
    NPC_INTRO_CRYPTFIEND            = 29118,
    NPC_INTRO_NECROMANCER           = 29119,

    NPC_EVENT_CHAMPION              = 29062,
    NPC_EVENT_CRYPTFIEND            = 29063,
    NPC_EVENT_NECROMANCER           = 29064
};

enum GameObjectIds
{
    GO_KRIKTHIR_DOOR                = 192395,
    GO_ANUBARAK_DOOR_1              = 192396,
    GO_ANUBARAK_DOOR_2              = 192397,
    GO_ANUBARAK_DOOR_3              = 192398,

    SPELL_WEB_FRONT_DOORS           = 53177,
};

enum Actions : int32
{
    ACTION_SEND_WAVE      = 1,
    ACTION_SEND_BOSS      = 2,
    ACTION_BOSS_AGGRO     = 3,
};

static const uint32 aMobs[3] =
{
    NPC_INTRO_NECROMANCER,
    NPC_ANUBAR_CRUSHER,
    NPC_INTRO_CHAMPION,
};

class AggroEvent : public BasicEvent
{
public:
    AggroEvent(Creature* creature) : me(creature) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        me->SetReactState(REACT_AGGRESSIVE);

        if (me->AI())
            me->AI()->DoZoneInCombat(me);
        return true;
    }

    Creature* me;
};

template<class AI>
AI* GetAzjolNerubAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, AzjolNerubScriptName);
}

#endif // AZJOL_NERUB_H_

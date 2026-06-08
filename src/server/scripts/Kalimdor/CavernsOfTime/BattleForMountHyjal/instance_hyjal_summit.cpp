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

#include "ScriptMgr.h"
#include "hyjal_summit.h"

const GOPosition AncientGemSP[14] =//spawn points of the ancient gem veins
{
    { 5184.84f, -1982.59f, 1382.66f, 2.58079f, 0, 0, 0.960944f, 0.276742f }, //alliance
    { 5107.66f, -2071.16f, 1368.37f, 2.65148f, 0, 0, 0.970124f, 0.242611f }, //alliance
    { 5040.53f, -2227.65f, 1403.17f, 3.35049f, 0, 0, 0.994550f, -0.10425f }, //alliance
    { 5187.59f, -2453.12f, 1455.51f, 5.87943f, 0, 0, 0.200510f, -0.97969f }, //alliance
    { 5429.43f, -2340.65f, 1465.38f, 4.76810f, 0, 0, 0.687138f, -0.72652f }, //alliance
    { 5463.99f, -2315.95f, 1470.29f, 1.52045f, 0, 0, 0.689084f, 0.724682f }, //alliance
    { 5624.65f, -2495.09f, 1510.11f, 0.01248f, 0, 0, 0.006243f, 0.999981f }, //alliance
    { 5285.41f, -3348.32f, 1663.01f, 1.57152f, 0, 0, 0.707362f, 0.706852f }, //horde
    { 5417.69f, -3372.52f, 1656.31f, 0.36199f, 0, 0, 0.180010f, 0.983665f }, //horde
    { 5315.34f, -3238.32f, 1622.88f, 3.03627f, 0, 0, 0.998614f, 0.052634f }, //horde
    { 5303.40f, -3096.44f, 1596.41f, 1.72073f, 0, 0, 0.758081f, 0.652160f }, //horde
    { 5265.13f, -3177.27f, 1616.22f, 0.81360f, 0, 0, 0.395674f, 0.918391f }, //horde
    { 5374.30f, -3420.59f, 1653.43f, 1.45762f, 0, 0, 0.665981f, 0.745969f }, //horde
    { 5441.54f, -3321.59f, 1651.55f, 0.25830f, 0, 0, 0.128794f, 0.991671f }, //horde
};

const GOPosition AllianceBaseFireSP[92] =//spawn points for the fire visuals (GO) in the alliance base
{
    { 5039.90f, -1796.84f, 1323.88f, 2.59222f, 0, 0, 0.962511f, 0.271243f },
    { 5087.20f, -1795.20f, 1320.68f, 1.03946f, 0, 0, 0.496644f, 0.867954f },
    { 5112.68f, -1806.66f, 1359.93f, 1.37799f, 0, 0, 0.635760f, 0.771887f },
    { 5095.61f, -1793.27f, 1359.78f, 0.58080f, 0, 0, 0.286338f, 0.958129f },
    { 5090.43f, -1784.45f, 1360.44f, 0.79678f, 0, 0, 0.387937f, 0.921686f },
    { 5139.25f, -1783.11f, 1359.39f, 3.30849f, 0, 0, 0.996520f, -0.08335f },
    { 5112.16f, -1763.72f, 1361.35f, 5.10312f, 0, 0, 0.556388f, -0.83092f },
    { 4981.18f, -1793.98f, 1335.70f, 3.23072f, 0, 0, 0.999007f, -0.04454f },
    { 4996.57f, -1766.75f, 1341.62f, 3.53310f, 0, 0, 0.980902f, -0.19450f },
    { 4983.74f, -1769.25f, 1345.75f, 3.79228f, 0, 0, 0.947541f, -0.31963f },
    { 4996.01f, -1774.43f, 1330.71f, 3.07364f, 0, 0, 0.999423f, 0.033969f },
    { 5094.20f, -1726.13f, 1330.55f, 1.56175f, 0, 0, 0.703901f, 0.710298f },
    { 5079.82f, -1721.24f, 1336.26f, 1.18868f, 0, 0, 0.559964f, 0.828517f },
    { 5077.68f, -1717.15f, 1327.78f, 0.01451f, 0, 0, 0.007257f, 0.999974f },
    { 5122.27f, -1738.22f, 1341.67f, 0.83525f, 0, 0, 0.405593f, 0.914054f },
    { 5131.88f, -1741.15f, 1335.25f, 2.15472f, 0, 0, 0.880712f, 0.473653f },
    { 5196.93f, -1772.99f, 1345.20f, 0.12839f, 0, 0, 0.064154f, 0.997940f },
    { 5225.33f, -1756.06f, 1344.17f, 3.04223f, 0, 0, 0.998766f, 0.049659f },
    { 5224.84f, -1767.05f, 1360.06f, 3.19538f, 0, 0, 0.999638f, -0.02689f },
    { 5202.05f, -1763.47f, 1361.68f, 2.59455f, 0, 0, 0.962826f, 0.270122f },
    { 5194.74f, -1766.66f, 1356.94f, 0.07341f, 0, 0, 0.036701f, 0.999326f },
    { 5159.67f, -1832.97f, 1344.50f, 5.17457f, 0, 0, 0.526356f, -0.85024f },
    { 5096.17f, -1858.73f, 1332.46f, 5.30021f, 0, 0, 0.471939f, -0.88163f },
    { 5110.70f, -1856.59f, 1342.84f, 5.97564f, 0, 0, 0.153167f, -0.98820f },
    { 5109.76f, -1855.30f, 1332.38f, 4.89572f, 0, 0, 0.639411f, -0.76886f },
    { 5068.95f, -1837.37f, 1328.81f, 2.61569f, 0, 0, 0.965628f, 0.259930f },
    { 5064.40f, -1824.77f, 1329.02f, 2.16409f, 0, 0, 0.882920f, 0.469524f },
    { 5059.89f, -1848.79f, 1329.59f, 0.07099f, 0, 0, 0.035490f, 0.999370f },
    { 5014.37f, -1851.39f, 1322.56f, 4.66949f, 0, 0, 0.722111f, -0.69177f },
    { 5025.10f, -1848.27f, 1323.39f, 4.44565f, 0, 0, 0.794854f, -0.60680f },
    { 4942.63f, -1890.13f, 1326.59f, 3.28719f, 0, 0, 0.997351f, -0.07273f },
    { 4937.95f, -1888.71f, 1352.41f, 3.41678f, 0, 0, 0.990549f, -0.13716f },
    { 4922.48f, -1881.92f, 1352.41f, 5.03077f, 0, 0, 0.586075f, -0.81025f },
    { 4915.35f, -1894.32f, 1351.24f, 6.22457f, 0, 0, 0.029304f, -0.99957f },
    { 4922.71f, -1904.84f, 1352.56f, 1.37866f, 0, 0, 0.636020f, 0.771672f },
    { 4932.89f, -1905.49f, 1352.56f, 1.89702f, 0, 0, 0.812549f, 0.582893f },
    { 5011.83f, -1861.05f, 1345.86f, 4.43777f, 0, 0, 0.797239f, -0.60366f },
    { 5011.83f, -1861.05f, 1363.26f, 4.74800f, 0, 0, 0.694406f, -0.71958f },
    { 5021.46f, -1858.35f, 1342.17f, 4.86188f, 0, 0, 0.652329f, -0.75793f },
    { 4995.02f, -1698.30f, 1370.38f, 6.15779f, 0, 0, 0.062657f, -0.99803f },
    { 5119.85f, -1728.90f, 1336.04f, 5.87112f, 0, 0, 0.204579f, -0.97885f },
    { 5214.75f, -1751.02f, 1342.50f, 5.08965f, 0, 0, 0.561972f, -0.82715f },
    { 5075.04f, -1822.43f, 1328.87f, 3.99951f, 0, 0, 0.909400f, -0.41592f },
    { 5057.09f, -1823.32f, 1350.35f, 3.88169f, 0, 0, 0.932310f, -0.36165f },
    { 4984.60f, -1816.99f, 1329.21f, 3.05308f, 0, 0, 0.999021f, 0.044241f },
    { 4983.35f, -1811.55f, 1356.82f, 3.33975f, 0, 0, 0.995096f, -0.09891f },
    { 4984.11f, -1825.73f, 1350.76f, 2.26375f, 0, 0, 0.905211f, 0.424962f },
    { 4968.47f, -1786.46f, 1354.09f, 3.07663f, 0, 0, 0.999473f, 0.032473f },
    { 5061.82f, -1751.16f, 1339.07f, 5.94727f, 0, 0, 0.167171f, -0.98592f },
    { 5063.75f, -1763.00f, 1351.91f, 0.75970f, 0, 0, 0.370784f, 0.928719f },
    { 5078.65f, -1708.26f, 1353.90f, 1.27022f, 0, 0, 0.593264f, 0.805008f },
    { 4983.19f, -1755.96f, 1331.13f, 4.28221f, 0, 0, 0.841733f, -0.53989f },
    { 4972.76f, -1755.30f, 1332.50f, 4.21938f, 0, 0, 0.858276f, -0.51318f },
    { 4961.65f, -1760.82f, 1351.69f, 3.56515f, 0, 0, 0.977659f, -0.21019f },
    { 5086.45f, -1779.83f, 1321.62f, 6.23157f, 0, 0, 0.025805f, -0.99966f },
    { 5063.15f, -1756.74f, 1328.56f, 0.88692f, 0, 0, 0.429070f, 0.903271f },
    { 5042.45f, -1800.61f, 1323.88f, 2.50093f, 0, 0, 0.949131f, 0.314880f },
    { 5084.74f, -1725.35f, 1327.89f, 1.65034f, 0, 0, 0.734663f, 0.678432f },
    { 4993.25f, -1758.10f, 1331.07f, 3.49995f, 0, 0, 0.983990f, -0.17822f },
    { 5078.53f, -1867.85f, 1348.91f, 5.85612f, 0, 0, 0.211913f, -0.97728f },
    { 5080.74f, -1869.73f, 1333.18f, 6.18206f, 0, 0, 0.050542f, -0.99872f },
    { 5089.55f, -1894.13f, 1356.08f, 1.52072f, 0, 0, 0.689181f, 0.724589f },
    { 5113.24f, -1899.49f, 1363.77f, 1.50108f, 0, 0, 0.682034f, 0.731321f },
    { 4984.18f, -1907.69f, 1325.62f, 3.82193f, 0, 0, 0.942698f, -0.33364f },
    { 5094.14f, -2432.08f, 1429.38f, 4.70083f, 0, 0, 0.711182f, -0.70300f },
    { 5329.89f, -2113.30f, 1281.06f, 5.60560f, 0, 0, 0.332347f, -0.94315f },
    { 5170.87f, -2148.13f, 1278.32f, 1.63540f, 0, 0, 0.729573f, 0.683903f },
    { 5132.94f, -1960.25f, 1367.80f, 3.69787f, 0, 0, 0.961568f, -0.27456f },
    { 5280.82f, -2351.55f, 1431.57f, 4.46913f, 0, 0, 0.787677f, -0.61608f },
    { 5176.78f, -2121.43f, 1295.27f, 3.24153f, 0, 0, 0.998752f, -0.04995f },
    { 5332.75f, -2101.41f, 1296.37f, 5.50350f, 0, 0, 0.380043f, -0.92496f },
    { 5265.70f, -2050.27f, 1287.57f, 0.50051f, 0, 0, 0.247655f, 0.968848f },
    { 5194.21f, -2129.89f, 1274.04f, 3.08053f, 0, 0, 0.999534f, 0.030527f },
    { 5225.81f, -1985.50f, 1364.15f, 0.37247f, 0, 0, 0.185163f, 0.982708f },
    { 5339.46f, -2204.47f, 1280.45f, 0.99921f, 0, 0, 0.479081f, 0.877771f },
    { 5269.63f, -2020.57f, 1299.62f, 3.00201f, 0, 0, 0.997566f, 0.069733f },
    { 5111.54f, -2445.70f, 1435.31f, 2.70983f, 0, 0, 0.976788f, 0.214207f },
    { 5111.24f, -1901.14f, 1355.33f, 1.61028f, 0, 0, 0.720929f, 0.693009f },
    { 5310.42f, -2207.82f, 1277.46f, 0.50441f, 0, 0, 0.249544f, 0.968363f },
    { 5150.81f, -2042.13f, 1394.30f, 2.21031f, 0, 0, 0.893534f, 0.448995f },
    { 5224.84f, -2376.61f, 1366.33f, 5.06210f, 0, 0, 0.573311f, -0.81933f },
    { 5105.41f, -2454.86f, 1446.16f, 4.64584f, 0, 0, 0.730239f, -0.68319f },
    { 5309.65f, -2188.28f, 1266.84f, 5.56631f, 0, 0, 0.350811f, -0.93644f },
    { 5281.46f, -2047.82f, 1287.67f, 2.44909f, 0, 0, 0.940652f, 0.339373f },
    { 5325.45f, -2189.41f, 1309.60f, 6.23783f, 0, 0, 0.022677f, -0.99974f },
    { 5190.96f, -2142.54f, 1293.03f, 6.25668f, 0, 0, 0.013254f, -0.99991f },
    { 5089.99f, -2467.49f, 1441.80f, 0.77381f, 0, 0, 0.377326f, 0.926080f },
    { 5195.08f, -2129.01f, 1285.36f, 3.55727f, 0, 0, 0.978480f, -0.20634f },
    { 5353.76f, -2116.28f, 1299.27f, 6.17894f, 0, 0, 0.052100f, -0.99864f },
    { 5271.14f, -2037.38f, 1299.24f, 4.07879f, 0, 0, 0.892201f, -0.45163f },
    { 5332.50f, -2181.28f, 1279.95f, 4.69060f, 0, 0, 0.714768f, -0.69936f },
    { 5108.20f, -2429.84f, 1427.73f, 4.51940f, 0, 0, 0.771943f, -0.63569f },
};

const GOPosition HordeBaseFireSP[65] =//spawn points for the fire visuals (GO) in the horde base
{
    { 5524.11f, -2612.73f, 1483.38f, 1.96198f, 0, 0, 0.831047f, 0.556202f },
    { 5514.42f, -2617.19f, 1505.77f, 1.82453f, 0, 0, 0.790892f, 0.611956f },
    { 5510.21f, -2624.77f, 1485.34f, 1.71065f, 0, 0, 0.754783f, 0.655974f },
    { 5570.72f, -2619.04f, 1487.62f, 0.72889f, 0, 0, 0.356435f, 0.934320f },
    { 5570.29f, -2639.37f, 1487.31f, 1.49308f, 0, 0, 0.679104f, 0.734042f },
    { 5583.56f, -2637.20f, 1503.78f, 1.46559f, 0, 0, 0.668951f, 0.743307f },
    { 5571.53f, -2626.81f, 1510.99f, 0.36210f, 0, 0, 0.180066f, 0.983654f },
    { 5545.97f, -2659.62f, 1489.64f, 5.07055f, 0, 0, 0.569845f, -0.82175f },
    { 5557.44f, -2675.91f, 1482.58f, 1.70118f, 0, 0, 0.751671f, 0.659539f },
    { 5594.98f, -2742.31f, 1495.51f, 4.59930f, 0, 0, 0.745940f, -0.66601f },
    { 5599.65f, -2755.60f, 1505.05f, 1.66896f, 0, 0, 0.740947f, 0.671564f },
    { 5565.95f, -2774.75f, 1499.48f, 6.22425f, 0, 0, 0.029461f, -0.99956f },
    { 5567.10f, -2769.70f, 1511.17f, 5.99257f, 0, 0, 0.144799f, -0.98946f },
    { 5572.84f, -2774.16f, 1527.06f, 0.83642f, 0, 0, 0.406120f, 0.913816f },
    { 5538.32f, -2805.94f, 1498.87f, 4.30082f, 0, 0, 0.836674f, -0.54770f },
    { 5515.66f, -2801.74f, 1503.53f, 5.57316f, 0, 0, 0.347602f, -0.93764f },
    { 5516.76f, -2827.14f, 1501.15f, 0.35026f, 0, 0, 0.174236f, 0.984704f },
    { 5536.13f, -2813.51f, 1537.21f, 4.51681f, 0, 0, 0.772765f, -0.63469f },
    { 5525.05f, -2825.16f, 1538.53f, 0.48927f, 0, 0, 0.242205f, 0.970225f },
    { 5534.42f, -2815.45f, 1562.84f, 4.62834f, 0, 0, 0.736191f, -0.67677f },
    { 5519.64f, -2831.12f, 1526.46f, 0.61100f, 0, 0, 0.300774f, 0.953696f },
    { 5551.04f, -2827.55f, 1523.50f, 3.35206f, 0, 0, 0.994468f, -0.10504f },
    { 5469.22f, -2802.87f, 1503.50f, 4.99509f, 0, 0, 0.600436f, -0.79967f },
    { 5427.80f, -2737.26f, 1487.12f, 1.78673f, 0, 0, 0.779186f, 0.626793f },
    { 5454.10f, -2709.10f, 1485.92f, 3.03552f, 0, 0, 0.998594f, 0.053013f },
    { 5436.30f, -2718.20f, 1506.02f, 2.75670f, 0, 0, 0.981539f, 0.191261f },
    { 5412.60f, -2740.55f, 1510.79f, 2.98446f, 0, 0, 0.996915f, 0.078483f },
    { 5406.12f, -2752.48f, 1521.01f, 2.05769f, 0, 0, 0.856705f, 0.515807f },
    { 5445.24f, -2676.35f, 1521.89f, 2.91378f, 0, 0, 0.993520f, 0.113661f },
    { 5481.40f, -2665.08f, 1482.23f, 4.30001f, 0, 0, 0.836895f, -0.54736f },
    { 5443.51f, -2675.44f, 1487.12f, 2.90986f, 0, 0, 0.993295f, 0.115606f },
    { 5391.72f, -2647.30f, 1528.90f, 3.76987f, 0, 0, 0.951063f, -0.30899f },
    { 5421.09f, -2734.12f, 1521.01f, 2.70567f, 0, 0, 0.976340f, 0.216242f },
    { 5405.39f, -2710.33f, 1533.77f, 2.51324f, 0, 0, 0.951052f, 0.309032f },
    { 5423.96f, -2703.76f, 1516.34f, 2.79206f, 0, 0, 0.984767f, 0.173879f },
    { 5444.75f, -2735.23f, 1486.37f, 2.22657f, 0, 0, 0.897155f, 0.441715f },
    { 5570.98f, -2747.91f, 1495.70f, 5.14433f, 0, 0, 0.539150f, -0.84221f },
    { 5567.79f, -2673.90f, 1484.66f, 2.72529f, 0, 0, 0.978415f, 0.206650f },
    { 5600.71f, -2696.80f, 1500.42f, 0.44370f, 0, 0, 0.220036f, 0.975492f },
    { 5600.70f, -2693.04f, 1515.20f, 5.16003f, 0, 0, 0.532522f, -0.84641f },
    { 5627.56f, -2839.66f, 1510.53f, 5.41527f, 0, 0, 0.420463f, -0.90730f },
    { 5622.02f, -2868.71f, 1516.22f, 2.25482f, 0, 0, 0.903303f, 0.429002f },
    { 5586.61f, -2878.97f, 1510.34f, 4.55604f, 0, 0, 0.760170f, -0.64972f },
    { 5583.78f, -2843.71f, 1509.54f, 5.35715f, 0, 0, 0.446650f, -0.89470f },
    { 5580.95f, -2811.30f, 1513.30f, 3.57587f, 0, 0, 0.976518f, -0.21543f },
    { 5542.52f, -2869.31f, 1523.13f, 5.23304f, 0, 0, 0.501275f, -0.86528f },
    { 5557.35f, -2866.36f, 1518.76f, 4.48299f, 0, 0, 0.783388f, -0.62153f },
    { 5380.91f, -2849.36f, 1512.81f, 3.90962f, 0, 0, 0.927168f, -0.37464f },
    { 5395.76f, -2881.41f, 1521.11f, 4.28426f, 0, 0, 0.841180f, -0.54075f },
    { 5374.87f, -2859.63f, 1528.98f, 3.30252f, 0, 0, 0.996765f, -0.08037f },
    { 5356.07f, -2854.66f, 1520.34f, 5.83933f, 0, 0, 0.220108f, -0.97547f },
    { 5363.01f, -2975.72f, 1539.02f, 4.13738f, 0, 0, 0.878590f, -0.47757f },
    { 5336.85f, -2980.74f, 1561.24f, 5.11126f, 0, 0, 0.553001f, -0.83318f },
    { 5335.23f, -2974.62f, 1540.05f, 5.04451f, 0, 0, 0.580496f, -0.81426f },
    { 5422.37f, -2998.87f, 1549.98f, 4.51831f, 0, 0, 0.772288f, -0.63527f },
    { 5405.54f, -3014.60f, 1562.16f, 5.86761f, 0, 0, 0.206298f, -0.97848f },
    { 5427.96f, -3019.40f, 1561.58f, 3.53498f, 0, 0, 0.980718f, -0.19543f },
    { 5348.12f, -2977.84f, 1582.47f, 3.94025f, 0, 0, 0.921323f, -0.38879f },
    { 5331.12f, -2993.71f, 1576.14f, 0.06420f, 0, 0, 0.032131f, 0.999484f },
    { 5321.63f, -2986.55f, 1552.20f, 5.29503f, 0, 0, 0.474219f, -0.88040f },
    { 5292.10f, -2914.36f, 1529.52f, 2.97420f, 0, 0, 0.996499f, 0.083601f },
    { 5281.77f, -2926.50f, 1530.62f, 1.67829f, 0, 0, 0.744071f, 0.668100f },
    { 5287.19f, -2909.94f, 1543.49f, 3.31192f, 0, 0, 0.996376f, -0.08505f },
    { 5534.15f, -2679.35f, 1483.61f, 0.42869f, 0, 0, 0.212705f, 0.977116f },
    { 5545.43f, -2647.82f, 1483.05f, 5.38848f, 0, 0, 0.432578f, -0.90159f },
};

const Position InfernalTargetSP[8] =
{
    { 5497.61f, -2658.47f, 1480.78f, 4.5183f },
    { 5537.62f, -2707.83f, 1480.04f, 4.4672f },
    { 5513.01f, -2774.37f, 1493.96f, 5.0524f },
    { 5573.48f, -2721.55f, 1488.34f, 6.2344f },
    { 5482.94f, -2711.88f, 1482.18f, 0.6237f },
    { 5605.65f, -2816.44f, 1502.03f, 5.4617f },
};

const Position InfernalRelaySP[8] =
{
    { 5511.561f, -2613.274f, 1571.099f, 4.956735f },
    { 5548.276f, -2669.323f, 1566.980f, 1.692969f },
    { 5536.601f, -2813.094f, 1607.188f, 5.201081f },
    { 5659.935f, -2706.528f, 1623.122f, 6.178465f },
    { 5395.460f, -2701.000f, 1591.387f, 1.343904f },
    { 5613.955f, -2864.488f, 1617.047f, 0.488692f },
};

const Position AllianceCampInvadersSP = { 4945.75f, -1508.26f, 1327.01f, 3.7898f };

const Position HordeCampInvadersSP = { 5469.62f, -2345.12f, 1460.08f, 5.1476f };

const Position HordeFlightInvadersSP[2] =
{
    { 5686.81f, -3042.09f, 1598.61f, 2.642f },
    { 5372.64f, -2470.40f, 1535.78f, 5.142f },
};

class instance_hyjal : public InstanceMapScript
{
    public:
        instance_hyjal() : InstanceMapScript("instance_hyjal", 534) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
            }

            enum
            {
                EVENT_SUMMON_WINTERCHILL_WAVE   = 1,
                EVENT_SUMMON_ANETHERON_WAVE     = 2,
                EVENT_SUMMON_KAZROGAL_WAVE      = 3,
                EVENT_SUMMON_AZGALOR_WAVE       = 4,
                EVENT_ALLIANCE_REATREAT         = 5,
                EVENT_ALLIANCE_BASE_IN_FIRE     = 6,
                EVENT_HORDE_REATREAT            = 7,
                EVENT_HORDE_BASE_IN_FIRE        = 8,
                EVENT_CHECK_PLAYERS             = 9,
                EVENT_SUMMON_NEXT_WAVE          = 10,

                EVENT_ID_RAGE_WINTERCHILL       = 0,
                EVENT_ID_ANETHERON              = 1,
                EVENT_ID_KAZROGAL               = 2,
                EVENT_ID_AZGALOR                = 3,
            };

            EventMap events;
            GuidList invaders;
            ObjectGuid infernalRelayGUID[6];
            ObjectGuid infernalTargetGUID[6];
            uint8 eventState[5];
            uint8 invadersCount;
            uint8 currWaveId;
            uint8 currEventId;
            ObjectGuid winterchillGUID;
            ObjectGuid anetheronGUID;
            ObjectGuid kazrogalGUID;
            ObjectGuid azgalorGUID;
            ObjectGuid archimondeGUID;
            ObjectGuid jainaGUID;
            ObjectGuid thrallGUID;
            ObjectGuid tyrandeWhisperwindGUID;
            ObjectGuid hordeGateGUID;
            ObjectGuid elfGateGUID;
            uint8 hordeRetreat;
            uint8 allianceRetreat;

            void Initialize()
            {
                hordeRetreat = NOT_STARTED;
                allianceRetreat = NOT_STARTED;
                currWaveId = 0;
                invadersCount = 0;
                currEventId = 0;
                memset(eventState, NOT_STARTED, sizeof(eventState));
            }

            void InitializeAfterLoad()
            {
                for (uint8 i = 0; i < 6; ++i)
                {
                    if (Creature* relay = instance->SummonCreature(18242, InfernalRelaySP[i]))
                        infernalRelayGUID[i] = relay->GetGUID();

                    if (Creature* target = instance->SummonCreature(21075, InfernalTargetSP[i]))
                    {
                        infernalTargetGUID[i] = target->GetGUID();
                        target->GetMotionMaster()->MoveRandom(20.f);
                    }
                }

                if (GetBossState(BOSS_RAGE_WINTERCHILL) != DONE)
                    SetBossState(BOSS_RAGE_WINTERCHILL, NOT_STARTED);

                if (GetBossState(BOSS_ANETHERON) != DONE)
                    SetBossState(BOSS_ANETHERON, NOT_STARTED);

                if (GetBossState(BOSS_KAZROGAL) != DONE)
                    SetBossState(BOSS_KAZROGAL, NOT_STARTED);

                if (GetBossState(BOSS_AZGALOR) != DONE)
                    SetBossState(BOSS_AZGALOR, NOT_STARTED);
            }

            bool IsEncounterInProgress() const override
            {
                for (uint8 i = 0; i < 5; ++i)
                    if (eventState[i] == IN_PROGRESS)
                        return true;

                return InstanceScript::IsEncounterInProgress();
            }

            void StartWaveEvent(uint8 count, uint8 waveId)
            {
                invadersCount += count;
                DoUpdateWorldState(WORLD_STATE_ENEMY, 1);
                DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, count);
                DoUpdateWorldState(WORLD_STATE_WAVES, waveId);

                ObjectGuid leaderGUID;

                switch (currEventId)
                {
                    case EVENT_ID_RAGE_WINTERCHILL:
                    case EVENT_ID_ANETHERON:
                        leaderGUID = jainaGUID;
                        break;
                    case EVENT_ID_KAZROGAL:
                    case EVENT_ID_AZGALOR:
                        leaderGUID = thrallGUID;
                        break;
                }

                InformLeader(leaderGUID, ACTION_INFORM_INVADERS_INCOME);
            }

            void SummonInvadersDefault(const Position* spawnPosition, uint32 entry, uint8 count, uint32 pathId)
            {
                for (uint8 i = 0; i < count; ++i)
                {
                    Position spawnPos;
                    spawnPos.Relocate(spawnPosition);

                    Position offset = { frand(-5.f, 5.f), frand(-5.f, 5.f) };
                    spawnPos.RelocateOffset(offset);

                    if (TempSummon* invader = instance->SummonCreature(entry, spawnPos, NULL, 120000))
                    {
                        if (invader->IsAIEnabled())
                            invader->AI()->SetData(TYPE_IVADERS_PATH_ID, pathId);

                        invader->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                    }
                }
            }

            void SummonInvadersInfernals()
            {
                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* relay = instance->GetCreature(infernalRelayGUID[i]))
                        relay->m_Events.AddEvent(new DelayEventCastSpell(relay, 32148, infernalTargetGUID[i]), relay->m_Events.CalculateTime(urand(0, 5000)));
            }

            void EventFailed()
            {
                switch (currEventId)
                {
                    case EVENT_ID_RAGE_WINTERCHILL:
                        SetBossState(BOSS_RAGE_WINTERCHILL, NOT_STARTED);
                        DespawnCreature(winterchillGUID);
                        break;
                    case EVENT_ID_ANETHERON:
                        SetBossState(BOSS_ANETHERON, NOT_STARTED);
                        DespawnCreature(anetheronGUID);
                        break;
                    case EVENT_ID_KAZROGAL:
                        SetBossState(BOSS_KAZROGAL, NOT_STARTED);
                        DespawnCreature(kazrogalGUID);
                        break;
                    case EVENT_ID_AZGALOR:
                        SetBossState(BOSS_AZGALOR, NOT_STARTED);
                        DespawnCreature(azgalorGUID);
                        break;
                }

                currWaveId = 0;
                invadersCount = 0;
                eventState[currEventId] = NOT_STARTED;
                DoUpdateWorldState(WORLD_STATE_WAVES, 0);
                DoUpdateWorldState(WORLD_STATE_ENEMY, 0);
                DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 0);
                DespawnCreatureContainer(invaders);
                events.Reset();
            }

            void Update(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_WINTERCHILL_WAVE:
                            {
                                switch (currWaveId)
                                {
                                    case 0:
                                        StartWaveEvent(10, 1);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 10, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 1:
                                        StartWaveEvent(12, 2);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 10, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 2:
                                        StartWaveEvent(12, 3);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 3:
                                        StartWaveEvent(12, 4);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 4:
                                        StartWaveEvent(12, 5);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 5:
                                        StartWaveEvent(12, 6);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 6:
                                        StartWaveEvent(12, 7);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 7:
                                        StartWaveEvent(14, 8);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 8:
                                        DoUpdateWorldState(WORLD_STATE_WAVES, 0);
                                        DoUpdateWorldState(WORLD_STATE_ENEMY, 1);
                                        DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 1);
                                        instance->SummonCreature(RAGE_WINTERCHILL, AllianceCampInvadersSP);
                                        return;
                                }

                                events.ScheduleEvent(EVENT_SUMMON_NEXT_WAVE, 130000);
                            }
                            break;
                        case EVENT_SUMMON_ANETHERON_WAVE:
                            {
                                switch (currWaveId)
                                {
                                    case 0:
                                        StartWaveEvent(10, 1);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 10, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 1:
                                        StartWaveEvent(12, 2);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 8, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 2:
                                        StartWaveEvent(12, 3);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 3:
                                        StartWaveEvent(12, 4);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, BANSHEE, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 4:
                                        StartWaveEvent(12, 5);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, BANSHEE, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 5:
                                        StartWaveEvent(12, 6);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 6:
                                        StartWaveEvent(14, 7);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, BANSHEE, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 7:
                                        StartWaveEvent(14, 8);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, GHOUL, 3, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, BANSHEE, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, CRYPT_FIEND, 3, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        SummonInvadersDefault(&AllianceCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_ALLIANCE_DEFAULT);
                                        break;
                                    case 8:
                                        DoUpdateWorldState(WORLD_STATE_WAVES, 0);
                                        DoUpdateWorldState(WORLD_STATE_ENEMY, 1);
                                        DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 1);
                                        instance->SummonCreature(ANETHERON, AllianceCampInvadersSP);
                                        return;
                                }

                                events.ScheduleEvent(EVENT_SUMMON_NEXT_WAVE, 130000);
                            }
                            break;
                        case EVENT_SUMMON_KAZROGAL_WAVE:
                            {
                                switch (currWaveId)
                                {
                                    case 0:
                                        StartWaveEvent(12, 1);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, BANSHEE, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 1:
                                        StartWaveEvent(14, 2);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[0], GARGOYLE, 10, DATA_IVADERS_PATH_HORDE_GARGOYLE);
                                        break;
                                    case 2:
                                        StartWaveEvent(14, 3);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, CRYPT_FIEND, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 3:
                                        StartWaveEvent(14, 4);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[1], GARGOYLE, 6, DATA_IVADERS_PATH_TWO_HORDE_GARGOYLE);
                                        SummonInvadersDefault(&HordeCampInvadersSP, CRYPT_FIEND, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 4:
                                        StartWaveEvent(14, 5);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 5:
                                        StartWaveEvent(14, 6);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[1], GARGOYLE, 8, DATA_IVADERS_PATH_TWO_HORDE_GARGOYLE);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[0], GARGOYLE, 5, DATA_IVADERS_PATH_HORDE_GARGOYLE);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[0], FROST_WYRM, 1, DATA_IVADERS_PATH_HORDE_FROST_WYRM);
                                        break;
                                    case 6:
                                        StartWaveEvent(11, 7);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[0], FROST_WYRM, 1, DATA_IVADERS_PATH_HORDE_FROST_WYRM);
                                        break;
                                    case 7:
                                        StartWaveEvent(16, 8);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, CRYPT_FIEND, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, BANSHEE, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 8:
                                        DoUpdateWorldState(WORLD_STATE_WAVES, 0);
                                        DoUpdateWorldState(WORLD_STATE_ENEMY, 1);
                                        DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 1);
                                        instance->SummonCreature(KAZROGAL, HordeCampInvadersSP);
                                        return;
                                }

                                events.ScheduleEvent(EVENT_SUMMON_NEXT_WAVE, 130000);
                            }
                            break;
                        case EVENT_SUMMON_AZGALOR_WAVE:
                            {
                                switch (currWaveId)
                                {
                                    case 0:
                                        StartWaveEvent(12, 1);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 1:
                                        StartWaveEvent(14, 2);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[1], GARGOYLE, 8, DATA_IVADERS_PATH_TWO_HORDE_GARGOYLE);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[0], GARGOYLE, 5, DATA_IVADERS_PATH_HORDE_GARGOYLE);
                                        SummonInvadersDefault(&HordeFlightInvadersSP[0], FROST_WYRM, 1, DATA_IVADERS_PATH_HORDE_FROST_WYRM);
                                        break;
                                    case 2:
                                        StartWaveEvent(14, 3);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 8, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersInfernals();
                                        break;
                                    case 3:
                                        StartWaveEvent(14, 4);
                                        SummonInvadersInfernals();
                                        SummonInvadersDefault(&HordeCampInvadersSP, FEL_STALKER, 8, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 4:
                                        StartWaveEvent(14, 5);
                                        SummonInvadersDefault(&HordeCampInvadersSP, FEL_STALKER, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 5:
                                        StartWaveEvent(12, 6);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, BANSHEE, 6, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 6:
                                        StartWaveEvent(14, 7);
                                        SummonInvadersDefault(&HordeCampInvadersSP, GHOUL, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, CRYPT_FIEND, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, FEL_STALKER, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersInfernals();
                                        break;
                                    case 7:
                                        StartWaveEvent(14, 8);
                                        SummonInvadersDefault(&HordeCampInvadersSP, BANSHEE, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, FEL_STALKER, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, CRYPT_FIEND, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, NECROMANCER, 2, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        SummonInvadersDefault(&HordeCampInvadersSP, ABOMINATION, 4, DATA_IVADERS_PATH_HORDE_DEFAULT);
                                        break;
                                    case 8:
                                        DoUpdateWorldState(WORLD_STATE_WAVES, 0);
                                        DoUpdateWorldState(WORLD_STATE_ENEMY, 1);
                                        DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 1);
                                        instance->SummonCreature(AZGALOR, HordeCampInvadersSP);
                                        return;
                                }

                                events.ScheduleEvent(EVENT_SUMMON_NEXT_WAVE, 130000);
                            }
                            break;
                        case EVENT_ALLIANCE_REATREAT:
                            {
                                uint8 index[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29 };
                                std::random_shuffle(index, index + 30);

                                for (uint8 i = 0; i < 30; ++i)
                                {
                                    Position spawnPos;
                                    spawnPos.Relocate(AllianceCampInvadersSP);

                                    Position offset = { frand(-5.f, 5.f), frand(-5.f, 5.f) };
                                    spawnPos.RelocateOffset(offset);

                                    uint32 invaderEntry = GHOUL;

                                    if (!urand(0, 3))
                                        invaderEntry = ABOMINATION;

                                    if (TempSummon* invader = instance->SummonCreature(invaderEntry, spawnPos, NULL, 120000))
                                    {
                                        if (invader->IsAIEnabled())
                                        {
                                            invader->AI()->SetData(TYPE_IVADERS_PATH_ID, DATA_IVADERS_PATH_ALLIANCE_REATREAT);
                                            invader->AI()->SetData(TYPE_IVADERS_ATTACK_POINT, index[i]);
                                        }

                                        invader->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    }
                                }

                                events.ScheduleEvent(EVENT_ALLIANCE_BASE_IN_FIRE, 30000);
                            }
                            break;
                        case EVENT_ALLIANCE_BASE_IN_FIRE:
                            {
                                for (uint8 i = 0; i < 65; ++i)
                                    instance->SummonGameObject(GO_ROARING_FLAME, AllianceBaseFireSP[i], 0);
                            }
                            break;
                        case EVENT_HORDE_REATREAT:
                            {
                                uint8 index[] = { 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49,
                                                  50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69 };

                                std::random_shuffle(index, index + 40);

                                for (uint8 i = 0; i < 40; ++i)
                                {
                                    Position spawnPos;
                                    spawnPos.Relocate(HordeCampInvadersSP);

                                    Position offset = { frand(-5.f, 5.f), frand(-5.f, 5.f) };
                                    spawnPos.RelocateOffset(offset);

                                    uint32 invaderEntry = GHOUL;

                                    if (!urand(0, 3))
                                        invaderEntry = ABOMINATION;

                                    if (TempSummon* invader = instance->SummonCreature(invaderEntry, spawnPos, NULL, 120000))
                                    {
                                        if (invader->IsAIEnabled())
                                        {
                                            invader->AI()->SetData(TYPE_IVADERS_PATH_ID, DATA_IVADERS_PATH_HORDE_REATREAT);
                                            invader->AI()->SetData(TYPE_IVADERS_ATTACK_POINT, index[i]);
                                        }

                                        invader->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    }
                                }

                                events.ScheduleEvent(EVENT_HORDE_BASE_IN_FIRE, 30000);
                            }
                            break;
                        case EVENT_HORDE_BASE_IN_FIRE:
                            {
                                for (uint8 i = 0; i < 65; ++i)
                                    instance->SummonGameObject(GO_ROARING_FLAME, HordeBaseFireSP[i], 0);
                            }
                            break;
                        case EVENT_CHECK_PLAYERS:
                            {
                                Map::PlayerList const &players = instance->GetPlayers();

                                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (!player->IsAlive() || player->IsGameMaster())
                                            continue;

                                        events.ScheduleEvent(EVENT_CHECK_PLAYERS, 1000);
                                        return;
                                    }
                                }

                                EventFailed();

                                ObjectGuid leaderGUID;

                                switch (currEventId)
                                {
                                    case EVENT_ID_RAGE_WINTERCHILL:
                                    case EVENT_ID_ANETHERON:
                                        leaderGUID = jainaGUID;
                                        break;
                                    case EVENT_ID_KAZROGAL:
                                    case EVENT_ID_AZGALOR:
                                        leaderGUID = thrallGUID;
                                        break;
                                }

                                InformLeader(leaderGUID, ACTION_RESPAWN_DEFENDERS);
                            }
                            break;
                        case EVENT_SUMMON_NEXT_WAVE:
                            SummonNextWave();
                            break;
                    }
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case BOSS_RAGE_WINTERCHILL:
                        {
                            if (state == DONE)
                            {
                                events.Reset();
                                DoUpdateWorldState(WORLD_STATE_ENEMY, 0);
                                DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 0);
                                InformLeader(jainaGUID, ACTION_RESPAWN_DEFENDERS);
                                eventState[EVENT_ID_RAGE_WINTERCHILL] = DONE;
                            }
                        }
                        break;
                    case BOSS_ANETHERON:
                        {
                            if (state == DONE)
                            {
                                for (uint8 i = 0; i < 7; ++i)
                                    instance->SummonGameObject(GO_ANCIENT_GEM, AncientGemSP[i], 604800);

                                events.Reset();
                                DoUpdateWorldState(WORLD_STATE_ENEMY, 0);
                                DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 0);
                                InformLeader(jainaGUID, ACTION_INFORM_EVENT_DONE);
                                InformLeader(jainaGUID, ACTION_RESPAWN_DEFENDERS);
                                eventState[EVENT_ID_ANETHERON] = DONE;
                            }
                        }
                        break;
                    case BOSS_KAZROGAL:
                        {
                            if (state == DONE)
                            {
                                events.Reset();
                                DoUpdateWorldState(WORLD_STATE_ENEMY, 0);
                                DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 0);
                                InformLeader(thrallGUID, ACTION_RESPAWN_DEFENDERS);
                                eventState[EVENT_ID_KAZROGAL] = DONE;
                            }
                        }
                        break;
                    case BOSS_AZGALOR:
                        {
                            if (state == DONE)
                            {
                                for (uint8 i = 7; i < 14; ++i)
                                    instance->SummonGameObject(GO_ANCIENT_GEM, AncientGemSP[i], 604800);

                                instance->LoadGrid(5581.49f, -3445.63f);

                                if (Creature* archimonde = instance->GetCreature(archimondeGUID))
                                    archimonde->m_Events.AddEvent(new DelayEventDoAction(archimonde, ACTION_START_INTRO), archimonde->m_Events.CalculateTime(5000));

                                events.Reset();
                                DoUpdateWorldState(WORLD_STATE_ENEMY, 0);
                                DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, 0);
                                InformLeader(thrallGUID, ACTION_INFORM_EVENT_DONE);
                                InformLeader(thrallGUID, ACTION_RESPAWN_DEFENDERS);
                                eventState[EVENT_ID_AZGALOR] = DONE;
                            }
                        }
                        break;
                }

                if (state == DONE)
                    SaveToDB();

                return true;
            }

            void InformLeader(ObjectGuid leaderGUID, int32 action)
            {
                if (Creature* leader = instance->GetCreature(leaderGUID))
                    if (leader->IsAIEnabled())
                        leader->AI()->DoAction(action);
            }

            void SummonNextWave()
            {
                if (currWaveId < 8)
                {
                    ++currWaveId;
                    uint32 eventId = 0;

                    switch (currEventId)
                    {
                        case EVENT_ID_RAGE_WINTERCHILL:
                            eventId = EVENT_SUMMON_WINTERCHILL_WAVE;
                            break;
                        case EVENT_ID_ANETHERON:
                            eventId = EVENT_SUMMON_ANETHERON_WAVE;
                            break;
                        case EVENT_ID_KAZROGAL:
                            eventId = EVENT_SUMMON_KAZROGAL_WAVE;
                            break;
                        case EVENT_ID_AZGALOR:
                            eventId = EVENT_SUMMON_AZGALOR_WAVE;
                            break;
                    }

                    events.CancelEvent(EVENT_SUMMON_NEXT_WAVE);
                    events.ScheduleEvent(eventId, 5000);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INVADER_DIED:
                        {
                            if (invadersCount)
                                --invadersCount;

                            DoUpdateWorldState(WORLD_STATE_ENEMYCOUNT, invadersCount);

                            if (!invadersCount)
                                SummonNextWave();
                        }
                        break;
                    case ACTION_DEFENDERS_LEADER_DIED:
                        EventFailed();
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_RAGE_WINTERCHILL_EVENT:
                        {
                            currWaveId = 0;
                            currEventId = EVENT_ID_RAGE_WINTERCHILL;
                            eventState[EVENT_ID_RAGE_WINTERCHILL] = data;

                            if (data == IN_PROGRESS)
                            {
                                events.ScheduleEvent(EVENT_SUMMON_WINTERCHILL_WAVE, 15000);
                                events.ScheduleEvent(EVENT_CHECK_PLAYERS, 25000);
                            }
                        }
                        break;
                    case TYPE_ANETHERON_EVENT:
                        {
                            currWaveId = 0;
                            currEventId = EVENT_ID_ANETHERON;
                            eventState[EVENT_ID_ANETHERON] = data;

                            if (data == IN_PROGRESS)
                            {
                                events.ScheduleEvent(EVENT_SUMMON_ANETHERON_WAVE, 15000);
                                events.ScheduleEvent(EVENT_CHECK_PLAYERS, 25000);
                            }
                        }
                        break;
                    case TYPE_KAZROGAL_EVENT:
                        {
                            currWaveId = 0;
                            currEventId = EVENT_ID_KAZROGAL;
                            eventState[EVENT_ID_KAZROGAL] = data;

                            if (data == IN_PROGRESS)
                            {
                                events.ScheduleEvent(EVENT_SUMMON_KAZROGAL_WAVE, 15000);
                                events.ScheduleEvent(EVENT_CHECK_PLAYERS, 25000);
                            }
                        }
                        break;
                    case TYPE_AZGALOR_EVENT:
                        {
                            currWaveId = 0;
                            currEventId = EVENT_ID_AZGALOR;
                            eventState[EVENT_ID_AZGALOR] = data;

                            if (data == IN_PROGRESS)
                            {
                                events.ScheduleEvent(EVENT_SUMMON_AZGALOR_WAVE, 15000);
                                events.ScheduleEvent(EVENT_CHECK_PLAYERS, 25000);
                            }
                        }
                        break;
                    case TYPE_ALLIANCE_RETREAT:
                        {
                            allianceRetreat = data;

                            if (data == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(hordeGateGUID))
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);

                                events.ScheduleEvent(EVENT_ALLIANCE_REATREAT, 35000);
                                SaveToDB();
                            }
                        }
                        break;
                    case TYPE_HORDE_RETREAT:
                        {
                            hordeRetreat = data;

                            if (data == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(elfGateGUID))
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);

                                events.ScheduleEvent(EVENT_HORDE_REATREAT, 5000);
                                SaveToDB();
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_RAGE_WINTERCHILL_EVENT:
                        return eventState[EVENT_ID_RAGE_WINTERCHILL];
                    case TYPE_ANETHERON_EVENT:
                        return eventState[EVENT_ID_ANETHERON];
                    case TYPE_KAZROGAL_EVENT:
                        return eventState[EVENT_ID_KAZROGAL];
                    case TYPE_AZGALOR_EVENT:
                        return eventState[EVENT_ID_AZGALOR];
                    case TYPE_ALLIANCE_RETREAT:
                        return allianceRetreat;
                    case TYPE_HORDE_RETREAT:
                        return hordeRetreat;
                }

                return 0;
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_HORDE_ENCAMPMENT_PORTAL:
                        {
                            hordeGateGUID = go->GetGUID();

                            if (allianceRetreat)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                            else
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                        }
                        break;
                    case GO_NIGHT_ELF_VILLAGE_PORTAL:
                        {
                            elfGateGUID = go->GetGUID();

                            if (hordeRetreat)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                            else
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                        }
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case RAGE_WINTERCHILL:
                        winterchillGUID = creature->GetGUID();
                        break;
                    case ANETHERON:
                        anetheronGUID = creature->GetGUID();
                        break;
                    case KAZROGAL:
                        kazrogalGUID = creature->GetGUID();
                        break;
                    case AZGALOR:
                        azgalorGUID = creature->GetGUID();
                        break;
                    case ARCHIMONDE:
                        archimondeGUID = creature->GetGUID();
                        break;
                    case JAINA:
                        jainaGUID = creature->GetGUID();
                        break;
                    case THRALL:
                        thrallGUID = creature->GetGUID();
                        break;
                    case TYRANDE:
                        tyrandeWhisperwindGUID = creature->GetGUID();
                        break;
                    case GIANT_INFERNAL:
                    case NECROMANCER:
                    case ABOMINATION:
                    case GHOUL:
                    case BANSHEE:
                    case CRYPT_FIEND:
                    case GARGOYLE:
                    case FROST_WYRM:
                    case FEL_STALKER:
                        invaders.push_back(creature->GetGUID());
                        break;
                }

                InstanceScript::OnCreatureCreate(creature);
            }

            ObjectGuid GetGuidData(uint32 identifier) const override
            {
                switch (identifier)
                {
                    case DATA_RAGEWINTERCHILL:    return winterchillGUID;
                    case DATA_ANETHERON:          return anetheronGUID;
                    case DATA_KAZROGAL:           return kazrogalGUID;
                    case DATA_AZGALOR:            return azgalorGUID;
                    case DATA_ARCHIMONDE:         return archimondeGUID;
                    case DATA_JAINAPROUDMOORE:    return jainaGUID;
                    case DATA_THRALL:             return thrallGUID;
                    case DATA_TYRANDEWHISPERWIND: return tyrandeWhisperwindGUID;
                }

                return ObjectGuid::Empty;
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << hordeRetreat << " " << allianceRetreat;
                
                for (uint8 i = 0; i < 5; ++i)
                    data << " " << eventState[i];
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> hordeRetreat >> allianceRetreat;

                for (uint8 i = 0; i < 5; ++i)
                    data >> eventState[i];
            }
        };
};

void AddSC_instance_mount_hyjal()
{
    new instance_hyjal();
}

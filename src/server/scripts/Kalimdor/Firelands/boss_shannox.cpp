#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "SpellAuraEffects.h"
#include "firelands.h"

enum eEvents
{
    // Shannox
    EVENT_SHANNOX_CHECK_DOG_DIST                        = 1,
    EVENT_SHANNOX_HURL_SPEAR_TROW                       = 2,
    EVENT_SHANNOX_HURL_SPEAR_REMOVE_MODEL               = 3,
    EVENT_SHANNOX_HURL_SPEAR_INFORM_RIPLIMB             = 4,
    EVENT_SHANNOX_BERSERK                               = 5,
    EVENT_SHANNOX_ARCING_SLASH                          = 6,
    EVENT_SHANNOX_RETURN_SPEAR_START                    = 7,
    EVENT_SHANNOX_RETURN_SPEAR                          = 8,
    EVENT_SHANNOX_RETURN_SPEAR_DONE                     = 9,
    EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP             = 10,
    EVENT_SHANNOX_THROW_IMMOLATION_TRAP                 = 11,
    EVENT_SHANNOX_MAGMA_RUPTURE_PREPARE                 = 12,
    EVENT_SHANNOX_MAGMA_RUPTURE                         = 13,
    EVENT_SHANNOX_MAGMA_RUPTURE_DONE                    = 14,
    EVENT_SHANNOX_THROW_ANIM_RESET                      = 15,
    EVENT_SHANNOX_CHECK_PLAYERS_IN_TRAP                 = 16,
    EVENT_SHANNOX_SPLINE_PATH_UPDATE                    = 17,
    EVENT_SHANNOX_CHECK_PLAYERS_AREA                    = 18,
    EVENT_SHANNOX_REANIMATE_RIPLIMB                     = 19,
    EVENT_SHANNOX_CHECK_AREA_ID                         = 20,
    // Riplimb
    EVENT_RIPLIMB_FETCH_SPEAR_GO                        = 1,
    EVENT_RIPLIMB_FETCH_SPEAR_RETURN                    = 2,
    EVENT_RIPLIMB_FETCH_SPEAR_DONE                      = 3,
    EVENT_RIPLIMB_LIMB_RIP                              = 4,
    EVENT_RIPLIMB_RESET_SPRINT                          = 5,
    // Rageface
    EVENT_RAGEFACE_FACE_RAGE                            = 1,
    EVENT_RAGEFACE_FACE_RAGE_DONE                       = 2,
    EVENT_RAGEFACE_CHANGE_HATED_TARGET                  = 3,
    // Traps
    EVENT_SHANNOX_TRAP_CHECK_TARGET                     = 1,
};

enum eSpells
{
    // Shannox
    SPELL_SHANNOX_HURL_SPEAR_SELECTOR                   = 100031,
    SPELL_SHANNOX_HURL_SPEAR                            = 100002,
    SPELL_SHANNOX_FRENZIED_DEVOTION                     = 100064,
    SPELL_SHANNOX_BERSERK                               = 26662,
    SPELL_SHANNOX_SEPARATION_ANXIETY                    = 99835,
    SPELL_SHANNOX_ARCING_SLASH                          = 99931,
    SPELL_SHANNOX_THROW_IMMOLATION_TRAP                 = 99839,
    SPELL_SHANNOX_THROW_VISUAL                          = 83371,
    SPELL_SHANNOX_THROW_CRYSTAL_PRISON_TRAP             = 99836,
    SPELL_SHANNOX_MAGMA_RUPTURE                         = 99840,
    SPELL_SHANNOX_MAGMA_RUPTURE_DAMAGE                  = 99841,
    SPELL_SHANNOX_CHEATER_BURNING                       = 98950,
    SPELL_SHANNOX_DOGS_DIED_FRENZY                      = 100522,
    SPELL_SHANNOX_DOGS_FEEDING_FRENZY                   = 100655,
    // Riplimb
    SPELL_RIPLIMB_DOGGED_DETERMINATION                  = 101111,
    SPELL_RIPLIMB_FETCH_SPEAR                           = 100026,
    SPELL_RIPLIMB_SPRINT                                = 101139,
    SPELL_RIPLIMB_LIMB_RIP                              = 99832,
    // Rageface
    SPELL_RAGEFACE_FACE_RAGE_JUMP                       = 99945,
    SPELL_RAGEFACE_FACE_RAGE                            = 100129,
    SPELL_RAGEFACE_RAGE                                 = 100415,
    // Spear of Shannox
    SPELL_SPEAR_OF_SHANNOX_SPEAR_TARGET                 = 99988,
    SPELL_SPEAR_OF_SHANNOX_SPEAR_VISUAL                 = 100005,
    SPELL_SPEAR_OF_SHANNOX_MAGMA_FLARE                  = 100495,
    SPELL_SPEAR_OF_SHANNOX_MAGMA_RUPTURE                = 100003,
    // Traps
    SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT      = 99837,
    SPELL_SHANNOX_TRAPS_WARY_N_10                       = 100167,
    SPELL_SHANNOX_TRAPS_WARY_N_25                       = 101215,
    SPELL_SHANNOX_TRAPS_WARY_H_10                       = 101216,
    SPELL_SHANNOX_TRAPS_WARY_H_25                       = 101217,
    SPELL_SHANNOX_TRAPS_IMMOLATION_TRAP                 = 99838,
    SPELL_SHANNOX_TRAPS_MELT                            = 100265,
};

enum eCreatures
{
    NPC_RAGEFACE                                        = 53695,
    NPC_RIPLIMB                                         = 53694,
    NPC_SPEAR_OF_SHANNOX                                = 53752,
    NPC_CRYSTAL_PRISON_TRAP                             = 53713,
    NPC_IMMOLATION_TRAP                                 = 53724,
    NPC_CRYSTAL_PRISON                                  = 53819,
};

enum eTexts
{
    SHANNOX_YELL_AGGRO                                  = 1,
    SHANNOX_YELL_RAGE_FACE                              = 2,
    SHANNOX_YELL_SPEAR_INFORM                           = 3,
    SHANNOX_EMOTE_DOG_DIED                              = 4,
    SHANNOX_YELL_RAGEFACE_DIED                          = 5,
    SHANNOX_YELL_RIPLIMB_DIED                           = 6,
    SHANNOX_YELL_MAGMA_RUPTURE                          = 7,
    SHANNOX_YELL_DIED                                   = 8,
    SHANNOX_YELL_FRENZIED_DEVOTION                      = 9,
    SHANNOX_YELL_PLAYER_KILLED                          = 10,
    SHANNOX_EMOTE_KILL_CHEATER                          = 11,
};

enum eMisc
{
    ACTION_HURL_SPEAR_HIT                               = 1,
    ACTION_HURL_SPEAR_INFORM_RIPLIMB                    = 2,
    ACTION_HURL_SPEAR_RETURN                            = 3,
    ACTION_TRAP                                         = 4,
    ACTION_FREE                                         = 5,
    ACTION_UPDATE_TRAP                                  = 6,
    ACTION_SHANNOX_TRAP_DISARMED                        = 7,
    ACTION_CHECK_PLAYERS_IN_TRAP                        = 8,

    TYPE_SPEAR_GUID                                     = 1,
    TYPE_RIPLIMB_GUID                                   = 2,
    TYPE_RAGEFACE_GUID                                  = 3,
    TYPE_PLAYER_IN_TRAP_GUID                            = 4,
    TYPE_BUCKET_LIST_CRITERIA                           = 5,

    ITEM_MODEL_SHANNOX_SPEAR_DEFAULT                    = 70693,
    ITEM_MODEL_SHANNOX_SPEAR_THROW                      = 71089,

    PHASE_SPEAR                                         = 1,
    PHASE_NOT_SPEAR                                     = 2,

    AREA_ID_BETHTILACS_LAIR                             = 5764,
    AREA_ID_FLAMEBREACH                                 = 5765,
    AREA_ID_PATH_OF_CORRUPTION                          = 5821,
    AREA_ID_THE_RIDGE_OF_ANCIENT_FLAME                  = 5791,
    AREA_ID_SHATTERSTONE                                = 5766,

    CRITERIA_INDEX_BETHTILACS_LAIR                      = 0,
    CRITERIA_INDEX_FLAMEBREACH                          = 1,
    CRITERIA_INDEX_PATH_OF_CORRUPTION                   = 2,
    CRITERIA_INDEX_THE_RIDGE_OF_ANCIENT_FLAME           = 3,
    CRITERIA_INDEX_SHATTERSTONE                         = 4,
};

const float ShannoxPath[144][3] =
{
    { -56.2464f, -39.5802f, 57.4923f }, { -53.6091f, -30.0328f, 56.9709f }, { -51.2296f, -19.806f, 57.1583f },
    { -48.8701f, -9.57453f, 56.4555f }, { -47.1154f, -1.00229f, 55.8263f }, { -45.3459f, 9.31159f, 56.8515f },
    { -43.5379f, 17.2634f, 56.9658f }, { -41.2616f, 26.9024f, 56.7585f }, { -40.1641f, 37.3322f, 55.7142f },
    { -40.4330f, 44.327f, 55.4201f }, { -39.4925f, 53.6078f, 56.1791f }, { -35.6224f, 61.4483f, 56.531f },
    { -30.2947f, 69.7591f, 56.6617f }, { -24.9111f, 78.073f, 56.7069f }, { -18.6862f, 86.5287f, 56.7857f },
    { -14.1620f, 94.0526f, 56.734f }, { -9.08342f, 102.556f, 56.2668f }, { -4.10139f, 109.012f, 54.0973f },
    { 0.777665f, 115.503f, 53.2854f }, { 4.41072f, 122.126f, 52.7912f }, { 7.35285f, 132.204f, 50.3039f },
    { 10.18870f, 139.25f, 47.9487f }, { 13.2202f, 148.715f, 46.1678f }, { 14.6822f, 156.131f, 45.3631f },
    { 14.09920f, 169.511f, 46.1529f }, { 12.1281f, 178.016f, 46.2631f }, { 8.19983f, 184.48f, 46.6227f },
    { 3.779000f, 190.643f, 47.0046f }, { -4.82941f, 195.468f, 47.4139f }, { -14.5367f, 197.034f, 47.6911f },
    { -22.6143f, 195.946f, 47.5885f }, { -29.4208f, 194.47f, 47.3674f }, { -36.0896f, 192.344f, 47.0926f },
    { -43.6790f, 187.923f, 46.6439f }, { -53.212f, 181.159f, 46.0356f }, { -61.2746f, 176.434f, 45.3714f },
    { -67.7089f, 173.772f, 45.0731f }, { -72.9575f, 173.153f, 44.8709f }, { -78.7494f, 173.938f, 44.5959f },
    { -88.4256f, 176.213f, 44.5955f }, { -98.251f, 179.914f, 45.1101f }, { -104.781f, 183.722f, 45.5673f },
    { -113.795f, 189.076f, 46.1445f }, { -122.373f, 192.772f, 46.1562f }, { -127.061f, 192.615f, 46.1562f },
    { -135.831f, 192.105f, 46.1562f }, { -143.37f, 191.554f, 46.1562f }, { -148.694f, 189.228f, 46.1562f },
    { -153.789f, 185.347f, 46.1562f }, { -159.994f, 180.972f, 46.1594f }, { -169.497f, 178.057f, 46.2514f },
    { -178.004f, 174.193f, 46.4496f }, { -188.073f, 171.237f, 46.6635f }, { -195.442f, 167.792f, 46.7943f },
    { -205.090f, 161.192f, 47.0645f }, { -213.692f, 155.233f, 47.5865f }, { -220.061f, 149.29f, 48.2479f },
    { -228.008f, 143.379f, 48.8207f }, { -234.189f, 138.066f, 49.126f }, { -238.062f, 130.954f, 49.2479f },
    { -240.150f, 123.729f, 49.125f }, { -240.391f, 112.076f, 48.4432f }, { -241.389f, 103.973f, 47.878f },
    { -245.886f, 96.4675f, 47.2463f }, { -252.99f, 91.3012f, 46.7208f }, { -258.372f, 87.8277f, 46.4085f },
    { -262.098f, 86.2162f, 46.3061f }, { -269.766f, 82.0036f, 46.1933f }, { -278.915f, 76.8511f, 46.1588f },
    { -286.679f, 71.7179f, 46.1588f }, { -293.854f, 69.1578f, 46.1588f }, { -293.854f, 69.1578f, 46.1588f },
    { -315.248f, 66.8704f, 46.1588f }, { -321.639f, 66.6201f, 46.1588f }, { -321.784f, 61.3721f, 46.1588f },
    { -319.576f, 54.3387f, 46.1588f }, { -317.259f, 45.9768f, 46.1588f }, { -316.958f, 38.9833f, 46.1588f },
    { -312.896f, 31.2599f, 46.1588f }, { -306.366f, 25.3848f, 46.1588f }, { -302.231f, 18.3883f, 46.1588f },
    { -303.200f, 10.8558f, 46.1588f }, { -304.595f, 1.61643f, 46.1588f }, { -308.229f, -7.59696f, 46.1588f },
    { -312.670f, -14.3893f, 46.1588f }, { -316.804f, -19.2811f, 46.1588f }, { -318.334f, -27.3269f, 46.1588f },
    { -319.125f, -35.4384f, 46.1588f }, { -320.863f, -44.0135f, 46.1588f }, { -320.44f, -50.3089f, 46.1588f },
    { -316.053f, -57.8797f, 46.1588f }, { -310.238f, -63.642f, 46.1588f }, { -306.542f, -68.1247f, 46.1588f },
    { -303.354f, -72.9824f, 46.1588f }, { -300.544f, -79.3928f, 46.1588f }, { -300.731f, -84.6379f, 46.1588f },
    { -300.611f, -91.0417f, 46.1588f }, { -299.647f, -97.3715f, 46.1588f }, { -294.994f, -104.782f, 46.1229f },
    { -290.036f, -111.991f, 45.6991f }, { -286.04f, -119.141f, 45.2316f }, { -282.08f, -126.269f, 45.2513f },
    { -279.791f, -130.323f, 45.8071f }, { -273.177f, -139.186f, 47.1962f }, { -268.938f, -145.488f, 49.1601f },
    { -264.433f, -152.411f, 51.6181f }, { -257.556f, -161.086f, 53.7249f }, { -249.453f, -169.512f, 54.3548f },
    { -241.016f, -177.583f, 53.8711f }, { -235.481f, -182.681f, 54.0043f }, { -227.365f, -190.195f, 54.4089f },
    { -220.650f, -196.687f, 54.4089f }, { -215.206f, -203.537f, 54.4089f }, { -211.315f, -210.743f, 54.4089f },
    { -205.677f, -219.587f, 54.4152f }, { -199.286f, -226.404f, 54.6999f }, { -193.015f, -232.456f, 55.4855f },
    { -184.989f, -235.845f, 55.6894f }, { -176.914f, -236.482f, 55.7415f }, { -159.674f, -234.999f, 55.7806f },
    { -152.536f, -230.287f, 56.2493f }, { -145.967f, -224.506f, 57.1219f }, { -138.699f, -219.636f, 57.1196f },
    { -132.683f, -215.059f, 57.1182f }, { -126.421f, -210.771f, 57.1182f }, { -122.039f, -207.881f, 57.1182f },
    { -117.524f, -202.533f, 57.1182f }, { -116.993f, -197.31f, 57.1162f }, { -116.973f, -192.62f, 57.1148f },
    { -116.550f, -184.476f, 57.1039f }, { -114.964f, -174.665f, 56.9631f }, { -114.981f, -168.295f, 57.0323f },
    { -114.211f, -160.757f, 57.0872f }, { -108.498f, -150.913f, 57.1199f }, { -101.55f, -143.047f, 55.6747f },
    { -97.6477f, -139.537f, 55.6441f }, { -91.7511f, -134.757f, 56.8524f }, { -85.8139f, -129.12f, 56.842f },
    { -80.3055f, -123.059f, 56.9298f }, { -75.1921f, -113.255f, 56.9169f }, { -72.4997f, -103.744f, 56.7859f },
    { -70.9717f, -94.5265f, 56.7745f }, { -68.2265f, -85.6304f, 57.0648f }, { -65.2422f, -77.4266f, 57.2134f },
};

#define POSITION_GOUND_Z    125.f

class boss_shannox : public CreatureScript
{
    public:
        boss_shannox() : CreatureScript("boss_shannox") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_shannoxAI (creature);
        }

        struct boss_shannoxAI : public BossAI
        {
            boss_shannoxAI(Creature* creature) : BossAI(creature, DATA_SHANNOX) { }

            EventMap commonEvents;
            bool bucketListCriteriaId[5];
            std::map<ObjectGuid, uint8> exploiters;
            ObjectGuid ragefaceGUID;
            ObjectGuid riplimbGUID;
            ObjectGuid spearGUID;
            int currentWaypointId;
            bool haveSpear;
            bool throwAnim;
            bool frenzy;
            bool isMoving;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                Reset();
                JustReachedHome();
                me->setActive(true);
            }

            void Reset()
            {
                if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, rageface);

                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, riplimb);

                _Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT);
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, ITEM_MODEL_SHANNOX_SPEAR_DEFAULT);
                me->SetReactState(REACT_AGGRESSIVE);
                commonEvents.Reset();
                exploiters.clear();
                ragefaceGUID.Clear();
                riplimbGUID.Clear();
                spearGUID.Clear();
                haveSpear = true;
                throwAnim = false;
                isMoving = false;
                frenzy = IsHeroic();
                memset(&bucketListCriteriaId, false, sizeof(bucketListCriteriaId));
            }

            void JustReachedHome()
            {
                if (instance->GetData(TYPE_FIRELANDS_TRASH_DIED) >= 25)
                {
                    if (isMoving)
                        return;

                    isMoving = true;
                    me->SetVisible(true);
                    me->SetReactState(REACT_AGGRESSIVE);

                    if (me->IsAlive())
                    {
                        if (Creature* rageface = me->SummonCreature(NPC_RAGEFACE, *me))
                        {
                            rageface->SetWalk(true);
                            rageface->setActive(true);
                            ragefaceGUID = rageface->GetGUID();
                        }

                        if (Creature* riplimb = me->SummonCreature(NPC_RIPLIMB, *me))
                        {
                            riplimb->SetWalk(true);
                            riplimb->setActive(true);
                            riplimbGUID = riplimb->GetGUID();
                        }

                        Movement::MoveSplineInit init(me);

                        for (int j = 0; j < 144; ++j)
                        {
                            G3D::Vector3 vertice(ShannoxPath[j][0], ShannoxPath[j][1], ShannoxPath[j][2]);
                            init.Path().push_back(vertice);
                        }

                        init.SetSmooth();
                        init.SetCyclic();
                        init.SetUncompressed();
                        init.SetWalk(true);
                        init.Launch();
                        currentWaypointId = -1;
                        commonEvents.ScheduleEvent(EVENT_SHANNOX_SPLINE_PATH_UPDATE, 100);
                    }
                }
                else
                {
                    me->SetVisible(false);
                    me->SetReactState(REACT_PASSIVE);
                }
            }

            void EnterEvadeMode()
            {
                Map::PlayerList const &players = me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        if (player->IsAlive() && player->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                            player->Kill(player);

                BossAI::EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_SPEAR_OF_SHANNOX:
                        spearGUID = summoned->GetGUID();
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, ITEM_MODEL_SHANNOX_SPEAR_THROW);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->SetFacingTo(me->GetAngle(summoned));
                        summoned->SetFacingTo(summoned->GetAngle(me));
                        summoned->CastSpell(summoned, SPELL_SPEAR_OF_SHANNOX_SPEAR_TARGET, false);
                        me->CastSpell(summoned, SPELL_SHANNOX_HURL_SPEAR, false);
                        events.ScheduleEvent(EVENT_SHANNOX_HURL_SPEAR_REMOVE_MODEL, 2500);
                        break;
                    case NPC_CRYSTAL_PRISON_TRAP:
                    case NPC_IMMOLATION_TRAP:
                        {
                            if (summoned->IsAIEnabled())
                            {
                                summoned->GetAI()->SetGUID(riplimbGUID, TYPE_RIPLIMB_GUID);
                                summoned->GetAI()->SetGUID(ragefaceGUID, TYPE_RAGEFACE_GUID);
                            }
                        }
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                if (IsHeroic())
                {
                    switch (summoned->GetEntry())
                    {
                        case NPC_RIPLIMB:
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summoned);
                            events.ScheduleEvent(EVENT_SHANNOX_REANIMATE_RIPLIMB, 30000);
                            break;
                        case NPC_RAGEFACE:
                            Talk(SHANNOX_EMOTE_DOG_DIED);
                            Talk(SHANNOX_YELL_RAGEFACE_DIED);
                            ragefaceGUID.Clear();
                            summoned->CastSpell(me, SPELL_SHANNOX_DOGS_DIED_FRENZY, false);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summoned);
                            break;
                    }

                    return;
                }

                switch (summoned->GetEntry())
                {
                    case NPC_RIPLIMB:
                        {
                            if (haveSpear)
                            {
                                events.CancelEvent(EVENT_SHANNOX_HURL_SPEAR_TROW);
                                events.ScheduleEvent(EVENT_SHANNOX_MAGMA_RUPTURE_PREPARE, urand(7000, 14000));
                            }
                            else
                                events.ScheduleEvent(EVENT_SHANNOX_RETURN_SPEAR_START, 3500);

                            Talk(SHANNOX_EMOTE_DOG_DIED);
                            Talk(SHANNOX_YELL_RIPLIMB_DIED);
                            riplimbGUID.Clear();
                            summoned->CastSpell(me, SPELL_SHANNOX_DOGS_DIED_FRENZY, false);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summoned);
                        }
                        break;
                    case NPC_RAGEFACE:
                        Talk(SHANNOX_EMOTE_DOG_DIED);
                        Talk(SHANNOX_YELL_RAGEFACE_DIED);
                        ragefaceGUID.Clear();
                        summoned->CastSpell(me, SPELL_SHANNOX_DOGS_DIED_FRENZY, false);
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summoned);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_HURL_SPEAR_HIT:
                        {
                            if (Creature* spear = ObjectAccessor::GetCreature(*me, spearGUID))
                            {
                                spear->RemoveAura(SPELL_SPEAR_OF_SHANNOX_SPEAR_TARGET);
                                spear->CastSpell(spear, SPELL_SPEAR_OF_SHANNOX_SPEAR_VISUAL, false);
                                spear->CastSpell(spear, SPELL_SPEAR_OF_SHANNOX_MAGMA_FLARE, false);
                                spear->CastSpell(spear, SPELL_SPEAR_OF_SHANNOX_MAGMA_RUPTURE, false, NULL, NULL, me->GetGUID());
                                events.ScheduleEvent(EVENT_SHANNOX_HURL_SPEAR_INFORM_RIPLIMB, 4000);
                            }
                        }
                        break;
                    case ACTION_HURL_SPEAR_RETURN:
                        haveSpear = true;
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, ITEM_MODEL_SHANNOX_SPEAR_DEFAULT);
                        events.SetPhase(PHASE_SPEAR);
                        events.RescheduleEvent(EVENT_SHANNOX_HURL_SPEAR_TROW, urand(25000, 50000), 0, PHASE_SPEAR);
                        events.RescheduleEvent(EVENT_SHANNOX_ARCING_SLASH, urand(3500, 7000), 0, PHASE_SPEAR);
                        events.RescheduleEvent(EVENT_SHANNOX_THROW_IMMOLATION_TRAP, urand(3500, 7000), 0, PHASE_SPEAR);
                        events.RescheduleEvent(EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP, urand(3000, 21000), 0, PHASE_SPEAR);
                        break;
                    case ACTION_UPDATE_TRAP:
                        {
                            for (SummonList::iterator itr = summons.begin(); itr != summons.end(); ++itr)
                            {
                                if (Creature* summon = ObjectAccessor::GetCreature(*me, *itr))
                                    if (summon->GetEntry() == NPC_CRYSTAL_PRISON_TRAP || summon->GetEntry() == NPC_IMMOLATION_TRAP)
                                        summon->ForceValuesUpdateAtIndex(UNIT_NPC_FLAGS);
                            }
                        }
                        break;
                    case ACTION_CHECK_PLAYERS_IN_TRAP:
                        {
                            ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                            for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                    if (target->GetTypeId() == TYPEID_PLAYER && !target->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                        return;

                            EnterEvadeMode();
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_BUCKET_LIST_CRITERIA + CRITERIA_INDEX_BETHTILACS_LAIR:
                    case TYPE_BUCKET_LIST_CRITERIA + CRITERIA_INDEX_FLAMEBREACH:
                    case TYPE_BUCKET_LIST_CRITERIA + CRITERIA_INDEX_PATH_OF_CORRUPTION:
                    case TYPE_BUCKET_LIST_CRITERIA + CRITERIA_INDEX_THE_RIDGE_OF_ANCIENT_FLAME:
                    case TYPE_BUCKET_LIST_CRITERIA + CRITERIA_INDEX_SHATTERSTONE:
                        {
                            uint8 criteriaIndex = type - TYPE_BUCKET_LIST_CRITERIA;
                            return uint8(bucketListCriteriaId[criteriaIndex]);
                        }
                }

                return 0;
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SHANNOX_YELL_PLAYER_KILLED);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!frenzy && me->GetHealthPct() <= 30.0f)
                {
                    frenzy = true;

                    if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                        rageface->CastSpell(rageface, SPELL_SHANNOX_FRENZIED_DEVOTION, false);

                    if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                        riplimb->CastSpell(riplimb, SPELL_SHANNOX_FRENZIED_DEVOTION, false);

                    if (ragefaceGUID || riplimbGUID)
                        Talk(SHANNOX_YELL_FRENZIED_DEVOTION);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(SHANNOX_YELL_AGGRO);
                commonEvents.Reset();
                events.SetPhase(PHASE_SPEAR);
                events.ScheduleEvent(EVENT_SHANNOX_ARCING_SLASH, 3500, 0, PHASE_SPEAR);
                events.ScheduleEvent(EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP, 5000, 0, PHASE_SPEAR);
                events.ScheduleEvent(EVENT_SHANNOX_THROW_IMMOLATION_TRAP, 8000, 0, PHASE_SPEAR);
                events.ScheduleEvent(EVENT_SHANNOX_HURL_SPEAR_TROW, urand(20000, 40000), 0, PHASE_SPEAR);
                events.ScheduleEvent(EVENT_SHANNOX_BERSERK, 480000);
                events.ScheduleEvent(EVENT_SHANNOX_CHECK_DOG_DIST, 1000);
                events.ScheduleEvent(EVENT_SHANNOX_CHECK_PLAYERS_IN_TRAP, 1000);
                events.ScheduleEvent(EVENT_SHANNOX_CHECK_PLAYERS_AREA, 1000);
                events.ScheduleEvent(EVENT_SHANNOX_CHECK_AREA_ID, 1000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

                if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                {
                    if (me->GetExactDistSq(rageface) > 2500.f)
                    {
                        float x, y, z, o;
                        me->GetPosition(x, y, z, o);
                        rageface->NearTeleportTo(x, y, z, o);
                    }

                    rageface->SetInCombatWithZone();
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, rageface);
                }

                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                {
                    if (me->GetExactDistSq(riplimb) > 2500.f)
                    {
                        float x, y, z, o;
                        me->GetPosition(x, y, z, o);
                        riplimb->NearTeleportTo(x, y, z, o);
                    }

                    riplimb->SetInCombatWithZone();
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, riplimb);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(SHANNOX_YELL_DIED);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT);
                commonEvents.Reset();
                exploiters.clear();

                if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, rageface);

                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, riplimb);
            }

            void LeaderMoveToPoint(float x, float y, float z, float dist, float angle, ObjectGuid minionGUID)
            {
                Creature* minion = ObjectAccessor::GetCreature(*me, minionGUID);

                if (!minion)
                    return;

                float pathangle = atan2(me->GetPositionY() - y, me->GetPositionX() - x);
                float dx = x + std::cos(angle + pathangle) * dist;
                float dy = y + std::sin(angle + pathangle) * dist;
                float dz = z;

                Trinity::NormalizeMapCoord(dx);
                Trinity::NormalizeMapCoord(dy);

                minion->UpdateGroundPositionZ(dx, dy, dz);
                minion->SetHomePosition(dx, dy, dz, pathangle);
                minion->GetMotionMaster()->MovePoint(0, dx, dy, dz);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                {
                    commonEvents.Update(diff);

                    if (commonEvents.ExecuteEvent() == EVENT_SHANNOX_SPLINE_PATH_UPDATE)
                    {
                        if (!me->movespline || me->movespline->Finalized())
                            return;

                        if (currentWaypointId != me->movespline->currentPathIdx())
                        {
                            if (me->movespline->currentPathIdx() == 143)
                                currentWaypointId = -1;
                            else currentWaypointId = me->movespline->currentPathIdx();

                            LeaderMoveToPoint
                                (
                                    ShannoxPath[currentWaypointId + 1][0],
                                    ShannoxPath[currentWaypointId + 1][1],
                                    ShannoxPath[currentWaypointId + 1][2],
                                    10.f, 5 * M_PI / 4, ragefaceGUID
                                );
                            LeaderMoveToPoint
                                (
                                    ShannoxPath[currentWaypointId + 1][0],
                                    ShannoxPath[currentWaypointId + 1][1],
                                    ShannoxPath[currentWaypointId + 1][2],
                                    10.f, 3 * M_PI / 4, riplimbGUID
                                );
                        }

                        commonEvents.ScheduleEvent(EVENT_SHANNOX_SPLINE_PATH_UPDATE, 250);
                    }

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHANNOX_BERSERK:
                            {
                                me->CastSpell(me, SPELL_SHANNOX_BERSERK, false);

                                if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                                    rageface->CastSpell(rageface, SPELL_SHANNOX_BERSERK, false);

                                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                                    riplimb->CastSpell(riplimb, SPELL_SHANNOX_BERSERK, false);
                            }
                            break;
                        case EVENT_SHANNOX_CHECK_DOG_DIST:
                            {
                                if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                                {
                                    if (me->GetDistance2d(rageface) > 60.0f)
                                    {
                                        me->CastSpell(me, SPELL_SHANNOX_SEPARATION_ANXIETY, false);

                                        if (!rageface->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                            rageface->CastSpell(rageface, SPELL_SHANNOX_SEPARATION_ANXIETY, false);
                                    }
                                }

                                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                                {
                                    if (me->GetDistance2d(riplimb) > 60.0f)
                                    {
                                        me->CastSpell(me, SPELL_SHANNOX_SEPARATION_ANXIETY, false);

                                        if (!riplimb->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                            riplimb->CastSpell(riplimb, SPELL_SHANNOX_SEPARATION_ANXIETY, false);
                                    }
                                }

                                events.ScheduleEvent(EVENT_SHANNOX_CHECK_DOG_DIST, 2000);
                            }
                            break;
                        case EVENT_SHANNOX_CHECK_PLAYERS_IN_TRAP:
                            {
                                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        if (target->GetTypeId() == TYPEID_PLAYER && !target->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                            return;

                                EnterEvadeMode();
                            }
                            break;
                        case EVENT_SHANNOX_HURL_SPEAR_TROW:
                            {
                                if (!throwAnim)
                                {
                                    if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                                    {
                                        if (!riplimb->IsAlive())
                                        {
                                            events.ScheduleEvent(EVENT_SHANNOX_HURL_SPEAR_TROW, 30000);
                                            return;
                                        }
                                    }

                                    events.SetPhase(PHASE_NOT_SPEAR);
                                    haveSpear = false;
                                    me->CastSpell((Unit*)NULL, SPELL_SHANNOX_HURL_SPEAR_SELECTOR, false);
                                }
                                else
                                    events.ScheduleEvent(EVENT_SHANNOX_HURL_SPEAR_TROW, 2500);
                            }
                            break;
                        case EVENT_SHANNOX_HURL_SPEAR_REMOVE_MODEL:
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                            break;
                        case EVENT_SHANNOX_HURL_SPEAR_INFORM_RIPLIMB:
                            {
                                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                                {
                                    Talk(SHANNOX_YELL_SPEAR_INFORM);

                                    if (riplimb->IsAIEnabled())
                                    {
                                        riplimb->GetAI()->SetGUID(spearGUID, TYPE_SPEAR_GUID);
                                        riplimb->GetAI()->DoAction(ACTION_HURL_SPEAR_INFORM_RIPLIMB);
                                    }
                                }
                            }
                            break;
                        case EVENT_SHANNOX_ARCING_SLASH:
                            me->CastSpell(me->GetVictim(), SPELL_SHANNOX_ARCING_SLASH, false);
                            events.ScheduleEvent(EVENT_SHANNOX_ARCING_SLASH, urand(7000, 14000), 0, PHASE_SPEAR);
                            break;
                        case EVENT_SHANNOX_RETURN_SPEAR_START:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            throwAnim = false;
                            events.ScheduleEvent(EVENT_SHANNOX_RETURN_SPEAR, 100);
                            break;
                        case EVENT_SHANNOX_RETURN_SPEAR:
                            {
                                if (Creature* spear = ObjectAccessor::GetCreature(*me, spearGUID))
                                {
                                    if (me->GetExactDist(spear) <= 4.5f)
                                    {
                                        spear->RemoveAllAuras();
                                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, ITEM_MODEL_SHANNOX_SPEAR_DEFAULT);
                                        events.ScheduleEvent(EVENT_SHANNOX_RETURN_SPEAR_DONE, 250);
                                    }
                                    else
                                    {
                                        float x, y, z;
                                        float angle = spear->GetAngle(me);
                                        x = spear->GetPositionX() + 3.5f * std::cos(angle);
                                        y = spear->GetPositionY() + 3.5f * std::sin(angle);
                                        z = spear->GetMap()->GetHeight(x, y, spear->GetPositionZ() + 10.f);

                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z);
                                        init.SetFacing(spear);
                                        init.Launch();

                                        events.ScheduleEvent(EVENT_SHANNOX_RETURN_SPEAR, 250);
                                    }
                                }
                            }
                            break;
                        case EVENT_SHANNOX_RETURN_SPEAR_DONE:
                            haveSpear = true;
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.SetPhase(PHASE_SPEAR);
                            events.RescheduleEvent(EVENT_SHANNOX_MAGMA_RUPTURE_PREPARE, urand(7000, 14000), 0, PHASE_SPEAR);
                            events.RescheduleEvent(EVENT_SHANNOX_ARCING_SLASH, urand(3500, 7000), 0, PHASE_SPEAR);
                            events.RescheduleEvent(EVENT_SHANNOX_THROW_IMMOLATION_TRAP, urand(3000, 7000), 0, PHASE_SPEAR);
                            events.RescheduleEvent(EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP, urand(10000, 20000), 0, PHASE_SPEAR);
                            break;
                        case EVENT_SHANNOX_THROW_IMMOLATION_TRAP:
                            {
                                if (haveSpear)
                                {
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                    {
                                        throwAnim = true;
                                        me->CastSpell(target, SPELL_SHANNOX_THROW_IMMOLATION_TRAP, false);
                                        me->CastSpell(me, SPELL_SHANNOX_THROW_VISUAL, false);
                                        events.RescheduleEvent(EVENT_SHANNOX_THROW_ANIM_RESET, 2500, 0, PHASE_SPEAR);
                                    }

                                    events.ScheduleEvent(EVENT_SHANNOX_THROW_IMMOLATION_TRAP, 8000, 0, PHASE_SPEAR);
                                }
                                else
                                    events.ScheduleEvent(EVENT_SHANNOX_THROW_IMMOLATION_TRAP, 3000, 0, PHASE_SPEAR);
                            }
                            break;
                        case EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP:
                            {
                                if (haveSpear)
                                {
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                    {
                                        throwAnim = true;
                                        me->CastSpell(target, SPELL_SHANNOX_THROW_CRYSTAL_PRISON_TRAP, false);
                                        me->CastSpell(me, SPELL_SHANNOX_THROW_VISUAL, false);
                                        events.RescheduleEvent(EVENT_SHANNOX_THROW_ANIM_RESET, 2500, 0, PHASE_SPEAR);
                                    }

                                    events.ScheduleEvent(EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP, 25000, 0, PHASE_SPEAR);
                                }
                                else
                                    events.ScheduleEvent(EVENT_SHANNOX_THROW_CRYSTAL_PRISON_TRAP, 3000, 0, PHASE_SPEAR);
                            }
                            break;
                        case EVENT_SHANNOX_THROW_ANIM_RESET:
                            throwAnim = false;
                            break;
                        case EVENT_SHANNOX_MAGMA_RUPTURE_PREPARE:
                            {
                                if (!throwAnim)
                                {
                                    Talk(SHANNOX_YELL_MAGMA_RUPTURE);
                                    haveSpear = false;
                                    me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, ITEM_MODEL_SHANNOX_SPEAR_THROW);
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                    events.ScheduleEvent(EVENT_SHANNOX_MAGMA_RUPTURE, 500, 0, PHASE_SPEAR);
                                }
                                else
                                    events.ScheduleEvent(EVENT_SHANNOX_MAGMA_RUPTURE_PREPARE, 2500, 0, PHASE_SPEAR);
                            }
                            break;
                        case EVENT_SHANNOX_MAGMA_RUPTURE:
                            me->CastSpell((Unit*)NULL, SPELL_SHANNOX_MAGMA_RUPTURE, false);
                            events.ScheduleEvent(EVENT_SHANNOX_MAGMA_RUPTURE_DONE, 2000, 0, PHASE_SPEAR);
                            break;
                        case EVENT_SHANNOX_MAGMA_RUPTURE_DONE:
                            haveSpear = true;
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, ITEM_MODEL_SHANNOX_SPEAR_DEFAULT);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_SHANNOX_MAGMA_RUPTURE_PREPARE, urand(15000, 30000), 0, PHASE_SPEAR);
                            break;
                        case EVENT_SHANNOX_REANIMATE_RIPLIMB:
                            {
                                if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                                {
                                    riplimb->Respawn(true);

                                    if (riplimb->IsAIEnabled())
                                        riplimb->AI()->Reset();

                                    riplimb->SetInCombatWithZone();
                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, riplimb);

                                    if (!haveSpear)
                                        events.ScheduleEvent(EVENT_SHANNOX_HURL_SPEAR_INFORM_RIPLIMB, 250);
                                }
                            }
                            break;
                        case EVENT_SHANNOX_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer(*me, itr->first))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), POSITION_GOUND_Z, true, 500.f);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(SHANNOX_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_SHANNOX_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_SHANNOX_CHEATER_BURNING))
                                                aura->SetDuration(5000);
                                        }
                                    }

                                    itr = exploiters.erase(itr);
                                }

                                ThreatContainer::StorageType const & threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), POSITION_GOUND_Z, true, 500.f);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                exploiters.insert(std::make_pair(target->GetGUID(), 1));
                                    }
                                }

                                events.ScheduleEvent(EVENT_SHANNOX_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                        case EVENT_SHANNOX_CHECK_AREA_ID:
                            {
                                switch (me->GetAreaId())
                                {
                                    case AREA_ID_BETHTILACS_LAIR:
                                        {
                                            if (!bucketListCriteriaId[0])
                                                bucketListCriteriaId[0] = true;
                                        }
                                        break;
                                    case AREA_ID_FLAMEBREACH:
                                        {
                                            if (!bucketListCriteriaId[1])
                                                bucketListCriteriaId[1] = true;
                                        }
                                        break;
                                    case AREA_ID_PATH_OF_CORRUPTION:
                                        {
                                            if (!bucketListCriteriaId[2])
                                                bucketListCriteriaId[2] = true;
                                        }
                                        break;
                                    case AREA_ID_THE_RIDGE_OF_ANCIENT_FLAME:
                                        {
                                            if (!bucketListCriteriaId[3])
                                                bucketListCriteriaId[3] = true;
                                        }
                                        break;
                                    case AREA_ID_SHATTERSTONE:
                                        {
                                            if (!bucketListCriteriaId[4])
                                                bucketListCriteriaId[4] = true;
                                        }
                                        break;
                                }

                                events.ScheduleEvent(EVENT_SHANNOX_CHECK_AREA_ID, 5000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_shannox_riplimb : public CreatureScript
{
    public:
        npc_shannox_riplimb() : CreatureScript("npc_shannox_riplimb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_shannox_riplimbAI (creature);
        }

        struct npc_shannox_riplimbAI : public ScriptedAI
        {
            npc_shannox_riplimbAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            ObjectGuid spearGUID;
            bool inTrap;
            bool withSpear;
            bool sprint;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                spearGUID.Clear();
                inTrap = false;
                withSpear = false;
                sprint = false;
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_SPEAR_GUID)
                    spearGUID = guid;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_HURL_SPEAR_INFORM_RIPLIMB:
                        me->CastSpell(me, SPELL_RIPLIMB_DOGGED_DETERMINATION, false);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        sprint = false;
                        events.Reset();
                        events.ScheduleEvent(EVENT_RIPLIMB_FETCH_SPEAR_GO, 50);
                        break;
                    case ACTION_TRAP:
                        inTrap = true;
                        break;
                    case ACTION_FREE:
                        inTrap = false;
                        break;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    if (withSpear)
                    {
                        damage = 0;
                        me->SetHealth(1);
                        return;
                    }

                    if (IsHeroic() && attacker != me)
                    {
                        damage = 0;
                        me->CastSpell(me, 51744, false);
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_RIPLIMB_LIMB_RIP, urand(3000, 7000));

                if (IsHeroic())
                    me->CastSpell(me, SPELL_SHANNOX_DOGS_FEEDING_FRENZY, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (inTrap)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RIPLIMB_FETCH_SPEAR_GO:
                            {
                                if (Creature* spear = ObjectAccessor::GetCreature(*me, spearGUID))
                                {
                                    if (me->GetExactDist2d(spear) <= 2.0f)
                                    {
                                        withSpear = true;
                                        spear->RemoveAllAuras();
                                        me->CastSpell(me, SPELL_SHANNOX_THROW_VISUAL, false);
                                        me->CastSpell(me, SPELL_RIPLIMB_FETCH_SPEAR, false);
                                        events.ScheduleEvent(EVENT_RIPLIMB_FETCH_SPEAR_RETURN, 250);
                                    }
                                    else
                                    {
                                        float x, y, z;
                                        float angle = spear->GetAngle(me);
                                        x = spear->GetPositionX() + 1.5f * std::cos(angle);
                                        y = spear->GetPositionY() + 1.5f * std::sin(angle);
                                        z = spear->GetMap()->GetHeight(x, y, spear->GetPositionZ() + 10.f);

                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z);
                                        init.SetFacing(spear);
                                        init.Launch();

                                        events.ScheduleEvent(EVENT_RIPLIMB_FETCH_SPEAR_GO, 250);
                                    }
                                }
                            }
                            break;
                        case EVENT_RIPLIMB_FETCH_SPEAR_RETURN:
                            {
                                if (Creature* shannox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_SHANNOX)))
                                {
                                    float x, y, z;
                                    shannox->GetNearPoint(shannox, x, y, z, shannox->GetObjectSize(), 1.0f, shannox->GetOrientation());

                                    if (me->GetDistance(shannox) <= 5.0f && !sprint)
                                    {
                                        sprint = true;
                                        me->CastSpell(me, SPELL_RIPLIMB_SPRINT, false);
                                        events.ScheduleEvent(EVENT_RIPLIMB_RESET_SPRINT, 10000);
                                    }

                                    if (me->GetExactDist2d(x, y) <= 1.5f)
                                    {
                                        withSpear = false;
                                        me->RemoveAura(SPELL_RIPLIMB_SPRINT);
                                        me->RemoveAura(SPELL_RIPLIMB_DOGGED_DETERMINATION);
                                        me->RemoveAura(SPELL_RIPLIMB_FETCH_SPEAR);
                                        events.ScheduleEvent(EVENT_RIPLIMB_FETCH_SPEAR_DONE, 250);

                                        if (shannox->IsAIEnabled())
                                            shannox->AI()->DoAction(ACTION_HURL_SPEAR_RETURN);
                                    }
                                    else
                                    {
                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z);
                                        init.SetFacing(shannox);
                                        init.Launch();
                                        events.ScheduleEvent(EVENT_RIPLIMB_FETCH_SPEAR_RETURN, 250);
                                    }
                                }
                            }
                            break;
                        case EVENT_RIPLIMB_RESET_SPRINT:
                            sprint = false;
                            break;
                        case EVENT_RIPLIMB_FETCH_SPEAR_DONE:
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_RIPLIMB_LIMB_RIP, urand(3000, 7000));
                            break;
                        case EVENT_RIPLIMB_LIMB_RIP:
                            me->CastSpell(me->GetVictim(), SPELL_RIPLIMB_LIMB_RIP, false);
                            events.ScheduleEvent(EVENT_RIPLIMB_LIMB_RIP, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_shannox_rageface : public CreatureScript
{
    public:
        npc_shannox_rageface() : CreatureScript("npc_shannox_rageface") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_shannox_ragefaceAI (creature);
        }

        struct npc_shannox_ragefaceAI : public ScriptedAI
        {
            npc_shannox_ragefaceAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            ObjectGuid hatedTargetGUID;
            bool inTrap;
            bool faceRage;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                hatedTargetGUID.Clear();
                inTrap = false;
                faceRage = false;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TRAP:
                        inTrap = true;
                        break;
                    case ACTION_FREE:
                        inTrap = false;
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_PLAYER_IN_TRAP_GUID && guid == hatedTargetGUID)
                {
                    me->CastStop();
                    AttackStop();
                    hatedTargetGUID.Clear();
                }
            }

            Unit* GetTarget()
            {
                if (Unit* target = ObjectAccessor::GetUnit(*me, hatedTargetGUID))
                    if (!target->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT) && target->IsAlive())
                        return target;

                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true, -SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                {
                    hatedTargetGUID = target->GetGUID();
                    return target;
                }

                return NULL;
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= 30000)
                {
                    me->CastStop();
                    me->RemoveAura(SPELL_RAGEFACE_FACE_RAGE);
                    me->CastSpell(attacker, SPELL_RAGEFACE_RAGE, false);
                    hatedTargetGUID = attacker->GetGUID();
                    events.RescheduleEvent(EVENT_RAGEFACE_CHANGE_HATED_TARGET, 15000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_RAGEFACE_FACE_RAGE, 3000);

                if (IsHeroic())
                    me->CastSpell(me, SPELL_SHANNOX_DOGS_FEEDING_FRENZY, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!me->IsInCombat())
                    return;
                else
                {
                    if (Unit* target = GetTarget())
                    {
                        if (!faceRage)
                            AttackStart(target);
                    }
                    else
                        return;
                }

                events.Update(diff);

                if (inTrap || me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RAGEFACE_FACE_RAGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true, -SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                                {
                                    if (Creature* shannox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_SHANNOX)))
                                        if (shannox->IsAIEnabled())
                                            shannox->AI()->Talk(SHANNOX_YELL_RAGE_FACE);

                                    faceRage = true;
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                    me->CastSpell(target, SPELL_RAGEFACE_FACE_RAGE_JUMP, false);
                                }

                                events.ScheduleEvent(EVENT_RAGEFACE_FACE_RAGE_DONE, 2500);
                            }
                            break;
                        case EVENT_RAGEFACE_FACE_RAGE_DONE:
                            faceRage = false;
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_RAGEFACE_FACE_RAGE, urand(17500, 35000));
                            break;
                        case EVENT_RAGEFACE_CHANGE_HATED_TARGET:
                            hatedTargetGUID.Clear();
                            events.ScheduleEvent(EVENT_RAGEFACE_CHANGE_HATED_TARGET, urand(15000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct npc_shannox_trapAI : public ScriptedAI
{
    npc_shannox_trapAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    InstanceScript* instance;
    EventMap events;
    ObjectGuid ragefaceGUID;
    ObjectGuid riplimbGUID;

    void InitializeAI()
    {
        ASSERT(instance);
        Reset();
    }

    void Reset()
    {
        me->SetReactState(REACT_PASSIVE);
    }

    virtual void TargetFinded(Unit* target) = 0;

    void DoAction(int32 action)
    {
        if (action == ACTION_SHANNOX_TRAP_DISARMED)
            me->DespawnOrUnsummon();
    }

    void EnterCombat(Unit* /*who*/)
    {
        events.ScheduleEvent(EVENT_SHANNOX_TRAP_CHECK_TARGET, 2000);
    }

    void SetGUID(ObjectGuid guid, int32 type)
    {
        switch (type)
        {
            case TYPE_RIPLIMB_GUID:
                riplimbGUID = guid;
                break;
            case TYPE_RAGEFACE_GUID:
                ragefaceGUID = guid;
                break;
        }
    }

    Unit* GetTarget()
    {
        if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
            if (me->GetExactDist2dSq(riplimb) <= 4.0f &&
                !riplimb->HasAura(RAID_MODE(SPELL_SHANNOX_TRAPS_WARY_N_10, SPELL_SHANNOX_TRAPS_WARY_N_25, SPELL_SHANNOX_TRAPS_WARY_H_10, SPELL_SHANNOX_TRAPS_WARY_H_25)) &&
                !riplimb->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT) &&
                riplimb->IsAlive())
                return riplimb;

        if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
            if (me->GetExactDist2dSq(rageface) <= 4.0f &&
                !rageface->HasAura(RAID_MODE(SPELL_SHANNOX_TRAPS_WARY_N_10, SPELL_SHANNOX_TRAPS_WARY_N_25, SPELL_SHANNOX_TRAPS_WARY_H_10, SPELL_SHANNOX_TRAPS_WARY_H_25)) &&
                !rageface->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT) &&
                rageface->IsAlive())
                return rageface;

        ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

        for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
            if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                if (target->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(target) < 4 &&
                    !target->HasAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT))
                    return target;

        return NULL;
    }

    void UpdateAI(uint32 diff)
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_SHANNOX_TRAP_CHECK_TARGET)
        {
            if (Unit* target = GetTarget())
            {
                TargetFinded(target);
                me->DespawnOrUnsummon();
            }
            else
                events.ScheduleEvent(EVENT_SHANNOX_TRAP_CHECK_TARGET, 100);
        }
    }
};

class npc_shannox_crystal_prison_trap : public CreatureScript
{
    public:
        npc_shannox_crystal_prison_trap() : CreatureScript("npc_shannox_crystal_prison_trap") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_shannox_crystal_prison_trapAI (creature);
        }

        struct npc_shannox_crystal_prison_trapAI : public npc_shannox_trapAI
        {
            npc_shannox_crystal_prison_trapAI(Creature* creature) : npc_shannox_trapAI(creature) { }

            class TombEvent : public BasicEvent
            {
                public:
                    TombEvent(Unit* target)
                        : m_target(target)
                    { }

                private:
                    bool Execute(uint64 /*time*/, uint32 /*diff*/)
                    {
                        float x, y, z, o;
                        m_target->GetPosition(x, y, z, o);
                        m_target->SummonCreature(NPC_CRYSTAL_PRISON, x, y, z, o);
                        return true;
                    }

                    Unit* m_target;
            };

            void PutInCrystal(Unit* target)
            {
                me->CastSpell(target, SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT, false);
                target->m_Events.AddEvent(new TombEvent(target), target->m_Events.CalculateTime(50));
            }

            void TargetFinded(Unit* target)
            {
                if (target->GetTypeId() == TYPEID_UNIT)
                {
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_TRAP);

                    PutInCrystal(target);
                }
                else
                {
                    PutInCrystal(target);

                    if (Creature* rageface = ObjectAccessor::GetCreature(*me, ragefaceGUID))
                        if (rageface->IsAIEnabled())
                            rageface->AI()->SetGUID(target->GetGUID(), TYPE_PLAYER_IN_TRAP_GUID);

                    if (Creature* riplimb = ObjectAccessor::GetCreature(*me, riplimbGUID))
                    {
                        riplimb->getThreatManager().modifyThreatPercent(target, -100);

                        if (riplimb->GetVictim() == target)
                            riplimb->AttackStop();
                    }

                    if (Creature* shannox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_SHANNOX)))
                    {
                        if (shannox->IsAIEnabled())
                            shannox->AI()->DoAction(ACTION_CHECK_PLAYERS_IN_TRAP);

                        shannox->getThreatManager().modifyThreatPercent(target, -100);

                        if (shannox->GetVictim() == target)
                            shannox->AttackStop();
                    }
                }
            }
        };
};

class npc_shannox_immolation_trap : public CreatureScript
{
    public:
        npc_shannox_immolation_trap() : CreatureScript("npc_shannox_immolation_trap") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_shannox_immolation_trapAI (creature);
        }

        struct npc_shannox_immolation_trapAI : public npc_shannox_trapAI
        {
            npc_shannox_immolation_trapAI(Creature* creature) : npc_shannox_trapAI(creature) { }

            void TargetFinded(Unit* target)
            {
                if (target->GetTypeId() == TYPEID_UNIT)
                    target->CastSpell(target, SPELL_SHANNOX_TRAPS_WARY_N_10, false);

                me->CastSpell(target, SPELL_SHANNOX_TRAPS_IMMOLATION_TRAP, false);
            }
        };
};

class npc_shannox_crystal_prison : public CreatureScript
{
    public:
        npc_shannox_crystal_prison() : CreatureScript("npc_shannox_crystal_prison") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_shannox_crystal_prisonAI (creature);
        }

        struct npc_shannox_crystal_prisonAI : public ScriptedAI
        {
            npc_shannox_crystal_prisonAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (summoner->GetTypeId() == TYPEID_UNIT)
                    me->CastSpell(me, SPELL_SHANNOX_TRAPS_MELT, false);

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* shannox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_SHANNOX)))
                        if (shannox->IsAIEnabled())
                            shannox->AI()->JustSummoned(me);
            }

            void JustDied(Unit* /*killer*/)
            {
                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        summoner->RemoveAura(SPELL_SHANNOX_TRAPS_CRYSTAL_PRISON_TRAP_EFFECT);

                        if (summoner->GetTypeId() == TYPEID_UNIT)
                        {
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->DoAction(ACTION_FREE);

                            summoner->CastSpell(summoner, SPELL_SHANNOX_TRAPS_WARY_N_10, false);
                        }
                    }
            }
        };
};

class spell_shannox_hurl_spear : public SpellScriptLoader
{
    public:
        spell_shannox_hurl_spear() : SpellScriptLoader("spell_shannox_hurl_spear") { }

    private:
        class spell_shannox_hurl_spear_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shannox_hurl_spear_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_shannox_hurl_spear_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_shannox_hurl_spear_SpellScript();
        }
};

class spell_shannox_hurl_spear_inform_hit : public SpellScriptLoader
{
    public:
        spell_shannox_hurl_spear_inform_hit() : SpellScriptLoader("spell_shannox_hurl_spear_inform_hit") { }

    private:
        class spell_shannox_hurl_spear_inform_hit_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shannox_hurl_spear_inform_hit_SpellScript)

            void Script(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_HURL_SPEAR_HIT);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_shannox_hurl_spear_inform_hit_SpellScript::Script, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_shannox_hurl_spear_inform_hit_SpellScript();
        }
};

class spell_shannox_magma_rupture : public SpellScriptLoader
{
    public:
        spell_shannox_magma_rupture() : SpellScriptLoader("spell_shannox_magma_rupture") { }

    private:
        class spell_shannox_magma_rupture_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shannox_magma_rupture_SpellScript)

            void Script(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    float step = 10.0f;
                    float _x, _y, _z, x, y, z;
                    float angle = caster->GetOrientation();
                    caster->GetPosition(_x, _y, _z);

                    for (int i = 10; i <= 90; ++i)
                    {
                        x = cos(angle) * step / M_PI / 2;
                        y = sin(angle) * step / M_PI / 2;
                        x += _x;
                        y += _y;
                        z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, _z);
                        caster->CastSpell(x, y, z, SPELL_SHANNOX_MAGMA_RUPTURE_DAMAGE, true);
                        step += 2.0f;
                        angle -= 3 * M_PI / i;

                        if (angle > M_PI)
                            angle += M_PI * 2;
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_shannox_magma_rupture_SpellScript::Script, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_shannox_magma_rupture_SpellScript();
        }
};

class spell_shannox_face_rage_jump: public SpellScriptLoader
{
    class FaceRageJumpEvent : public BasicEvent
    {
        public:
            FaceRageJumpEvent(Unit* caster, Unit* target, uint32 spellId) : _caster(caster), _target(target), _spellId(spellId) { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
            {
                _caster->CastSpell(_target, _spellId, false);
                return true;
            }

        private:
            Unit* _caster;
            Unit* _target;
            uint32 _spellId;
    };

    public:
        spell_shannox_face_rage_jump() : SpellScriptLoader("spell_shannox_face_rage_jump") { }

    private:
        class spell_shannox_face_rage_jump_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shannox_face_rage_jump_SpellScript)

            void Jump(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                float x, y, z, angle = target->GetAngle(caster);
                x = target->GetPositionX() + 1.5f * std::cos(angle);
                y = target->GetPositionY() + 1.5f * std::sin(angle);
                z = target->GetMap()->GetHeight(target->GetPhaseMask(), x, y, target->GetPositionZ());
                float speedXY, speedZ;
                float dist = caster->GetExactDist2d(x, y);
                speedZ = 10.0f;
                speedXY = dist;
                caster->GetMotionMaster()->MoveJump(x, y, z, speedXY, speedZ);
                caster->m_Events.AddEvent(new FaceRageJumpEvent(caster, target, GetSpellInfo()->Effects[effIndex].TriggerSpell), caster->m_Events.CalculateTime(caster->GetSplineDuration() - 100.0f));
            }

            void Register()
            {
                OnEffectLaunchTarget += SpellEffectFn(spell_shannox_face_rage_jump_SpellScript::Jump, EFFECT_0, SPELL_EFFECT_JUMP);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_shannox_face_rage_jump_SpellScript();
        }
};

class spell_shannox_face_rage_damage : public SpellScriptLoader
{
    public:
        spell_shannox_face_rage_damage() : SpellScriptLoader("spell_shannox_face_rage_damage") { }

    private:
        class spell_shannox_face_rage_damage_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_shannox_face_rage_damage_AuraScript)

            void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
            {
                aurEff->SetAmount(aurEff->GetAmount() + 4000);
            }

            void Register()
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_shannox_face_rage_damage_AuraScript::HandleEffectPeriodicUpdate, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_shannox_face_rage_damage_AuraScript();
        }
};

class spell_shannox_trap_disarm : public SpellScriptLoader
{
    public:
        spell_shannox_trap_disarm() : SpellScriptLoader("spell_shannox_trap_disarm") { }

    private:
        class spell_shannox_trap_disarm_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shannox_trap_disarm_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_SHANNOX_TRAP_DISARMED);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_shannox_trap_disarm_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_shannox_trap_disarm_SpellScript();
        }
};

class spell_shannox_trap_jittery : public SpellScriptLoader
{
    public:
        spell_shannox_trap_jittery() : SpellScriptLoader("spell_shannox_trap_jittery") { }

    private:
        class spell_shannox_trap_jitteryAuraScript : public AuraScript
        {
            PrepareAuraScript(spell_shannox_trap_jitteryAuraScript)

            void InformShannox(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* shannox = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_SHANNOX)))
                            if (shannox->IsAIEnabled())
                                shannox->GetAI()->DoAction(ACTION_UPDATE_TRAP);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_shannox_trap_jitteryAuraScript::InformShannox, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(spell_shannox_trap_jitteryAuraScript::InformShannox, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_shannox_trap_jitteryAuraScript();
        }
};

class achievement_shannox_bucket_list : public AchievementCriteriaScript
{
    public:
        achievement_shannox_bucket_list() : AchievementCriteriaScript("achievement_shannox_bucket_list") { }

        enum
        {
            CRITERIA_ID_BETHTILACS_LAIR             = 17775,
            CRITERIA_ID_FLAMEBREACH                 = 17776,
            CRITERIA_ID_PATH_OF_CORRUPTION          = 17777,
            CRITERIA_ID_THE_RIDGE_OF_ANCIENT_FLAME  = 17778,
            CRITERIA_ID_SHATTERSTONE                = 17779,
        };

        bool OnCheck(uint32 criteriaId, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
            {
                uint8 criteriaIndex;

                switch (criteriaId)
                {
                    case CRITERIA_ID_BETHTILACS_LAIR:
                        criteriaIndex = CRITERIA_INDEX_BETHTILACS_LAIR;
                        break;
                    case CRITERIA_ID_FLAMEBREACH:
                        criteriaIndex = CRITERIA_INDEX_FLAMEBREACH;
                        break;
                    case CRITERIA_ID_PATH_OF_CORRUPTION:
                        criteriaIndex = CRITERIA_INDEX_PATH_OF_CORRUPTION;
                        break;
                    case CRITERIA_ID_THE_RIDGE_OF_ANCIENT_FLAME:
                        criteriaIndex = CRITERIA_INDEX_THE_RIDGE_OF_ANCIENT_FLAME;
                        break;
                    case CRITERIA_ID_SHATTERSTONE:
                        criteriaIndex = CRITERIA_INDEX_SHATTERSTONE;
                        break;
                    default:
                        return false;
                }

                return bool(target->GetAI()->GetData(TYPE_BUCKET_LIST_CRITERIA + criteriaIndex));
            }

            return false;
        }
};

void AddSC_boss_shannox()
{
    new boss_shannox();
    new npc_shannox_riplimb();
    new npc_shannox_rageface();
    new npc_shannox_immolation_trap();
    new npc_shannox_crystal_prison_trap();
    new npc_shannox_crystal_prison();

    new spell_shannox_hurl_spear();
    new spell_shannox_hurl_spear_inform_hit();
    new spell_shannox_magma_rupture();
    new spell_shannox_face_rage_jump();
    new spell_shannox_face_rage_damage();
    new spell_shannox_trap_disarm();
    new spell_shannox_trap_jittery();

    new achievement_shannox_bucket_list();
}

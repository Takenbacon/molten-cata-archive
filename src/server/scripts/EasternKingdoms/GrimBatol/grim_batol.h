#ifndef DEF_GRIM_BATOL_H
#define DEF_GRIM_BATOL_H

enum Data
{
    DATA_GENERAL_UMBRISS_EVENT,
    DATA_FORGEMASTER_THRONGUS_EVENT,
    DATA_DRAHGA_SHADOWBURNER_EVENT,
    DATA_ERUDAX_EVENT,
    DATA_DRAKE_EVENT,
    DATA_DRAKE_FREE,
    DATA_TEAM_IN_INSTANCE,
    DATA_MALIGNANT_TROGG,
    DATA_OMELET,
};

enum DrakeEvent
{
    FRONT       = 7,
    REAR        = 8,
};

enum Data64
{
    DATA_GENERAL_UMBRISS,
    DATA_FORGEMASTER_THRONGUS,
    DATA_DRAHGA_SHADOWBURNER,
    DATA_ERUDAX,
};

enum CreatureIds
{
    BOSS_GENERAL_UMBRISS        = 39625,
    BOSS_FORGEMASTER_THRONGUS   = 40177,
    BOSS_DRAHGA_SHADOWBURNER    = 40319,
    BOSS_ERUDAX                 = 40484,
};

struct grim_batol_trashAI : public ScriptedAI
{
    grim_batol_trashAI(Creature* creature);

    virtual void JustDied(Unit* killer);

    virtual void EnterEvadeMode();

    virtual void SpellHit(Unit* /*caster*/, const SpellInfo* spell);

    public:
        uint32 uiCurrentHP;
        EventMap events;
};

#endif
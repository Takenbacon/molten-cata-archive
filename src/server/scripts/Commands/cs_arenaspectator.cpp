#include "Chat.h"
#include "ScriptMgr.h"
#include "Battleground.h"
#include "BattlegroundMgr.h"
#include "Map.h"
#include "Group.h"
#include "Player.h"
#include "WorldSession.h"
#include "ObjectAccessor.h"

#define ARENASPEC_VERSION 26

class ArenaSpectatorCommandScript : public CommandScript
{
public:
    ArenaSpectatorCommandScript() : CommandScript("ArenaSpectatorCommandScript") {}

    std::vector<ChatCommand> GetCommands() const
    {
        static std::vector<ChatCommand> arenaspecCommandTable =
        {
            { "reset", rbac::RBAC_PERM_ARENA_SPECTATOR_RIGHTS, false, HandleArenaSpecResetCommand, "" },
            { "watch", rbac::RBAC_PERM_ARENA_SPECTATOR_RIGHTS, false, HandleArenaSpecWatchCommand, "" },
            { "spectate", rbac::RBAC_PERM_ARENA_SPECTATOR_RIGHTS, false, HandleArenaSpecSpectateCommand, "" },
            { "version", rbac::RBAC_PERM_ARENA_SPECTATOR_RIGHTS, false, HandleArenaSpecVersionCommand, "" },
        };

        static std::vector<ChatCommand> CommandTable =
        {
            { "spectator", rbac::RBAC_PERM_ARENA_SPECTATOR_RIGHTS, false, NULL, "", arenaspecCommandTable },
        };

        return CommandTable;
    }

    static bool HandleArenaSpecResetCommand(ChatHandler *handler, const char* /*args*/)
    {
        Player *p = handler->GetSession()->GetPlayer();
        if (!p || !p->InArena())
        {
            handler->PSendSysMessage("Need to be in arena");
            handler->SetSentErrorMessage(true);
            return false;
        }

        Map::PlayerList const &PlList = p->GetMap()->GetPlayers();

        if (PlList.isEmpty())
            return true;

        for (Map::PlayerList::const_iterator i = PlList.begin(); i != PlList.end(); ++i)
        {
            if (Player* pPlayer = i->GetSource())
            {
                if (pPlayer->IsGameMaster())
                    continue;

                pPlayer->m_arenaSpectatorFlags = 0xFFFF;
                pPlayer->ResendAllSpectatorAuras(p);
            }
        }

        return true;
    }

    static bool HandleArenaSpecWatchCommand(ChatHandler *handler, const char* args)
    {
        Player *p = handler->GetSession()->GetPlayer();
        if (!p || !p->InArena() || !p->IsAlive())
        {
            handler->PSendSysMessage("Need to be alive and in arena");
            handler->SetSentErrorMessage(true);
            return false;
        }

        Player *t = sObjectAccessor->FindPlayerByName(args);
        if (!t || !t->InBattleground() || !t->IsAlive() || t->GetBattleground()->GetInstanceID() != p->GetBattleground()->GetInstanceID())
            return false;

        bool resetToSelf = p->GetViewpoint() == t;

        // Remove old viewpoint
        if (WorldObject* viewpoint = p->GetViewpoint())
            p->SetViewpoint(viewpoint, false);

        if (!resetToSelf)
            p->SetViewpoint(t, true);

        return true;
    }

    static bool HandleArenaSpecSpectateCommand(ChatHandler *handler, const char* args)
    {
        Player *p = handler->GetSession()->GetPlayer();
        if (!p)
            return true;

        if (p->InBattlegroundQueue())
            return handler->PSendSysMessage("Please leave all battleground queues."), true;

        if (p->InBattleground())
            return handler->PSendSysMessage("Please leave current battleground."), true;

        Player *t;
        if (!handler->extractPlayerTarget((char*)args, &t))
            return handler->PSendSysMessage("Target not found."), true;

        if (t->InArena())
        {
            Battleground *bg = sBattlegroundMgr->GetBattleground(t->GetBattlegroundId(), t->GetBattlegroundTypeId());
            if (!bg)
                return handler->PSendSysMessage("Internal error."), true;

            switch (bg->GetStatus())
            {
            case STATUS_WAIT_LEAVE:
                return handler->PSendSysMessage("This game has already ended."), true;
            case STATUS_WAIT_JOIN:
            case STATUS_IN_PROGRESS:
                p->SetBattlegroundId(t->GetBattlegroundId(), t->GetBattlegroundTypeId());
                p->SetBattlegroundEntryPoint();
                p->RemovePet(PET_REMOVE_DISMISS, PET_REMOVE_FLAG_RETURN_REAGENT);
                if (p->GetGroup())
                    p->RemoveFromGroup();
                else
                    p->UninviteFromGroup();
                p->SetSpectator(true);
                float x, y, z, o;
                bg->GetTeamStartLoc(p->GetBGTeam(), x, y, z, o);
                p->TeleportTo(bg->GetMapId(), x, y, z, o);
                return true;
            }
        }
        else
            return handler->PSendSysMessage("Target is not currently in arena."), true;

        return true;
    }

    static bool HandleArenaSpecVersionCommand(ChatHandler *handler, const char* args)
    {
        if (!args || !strcmp(args, "0"))
            return true;

        int32 a = atoi(args);
        int32 b = ARENASPEC_VERSION;

        if (a && b && a < b)
            if (Player *p = handler->GetSession()->GetPlayer())
            {
            std::string msg = "OUTDATED";
            p->SendAddonMessage(msg, (char*)"ARENASPEC", p);
            }

        return true;
    }
};

void AddSC_ArenaSpectator()
{
    new ArenaSpectatorCommandScript();
}
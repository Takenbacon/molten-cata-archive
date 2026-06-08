#include "RealmAcceptor.h"
#include "AuthSocket.h"
#include "Log.h"

RealmAcceptor::~RealmAcceptor()
{
    if (reactor())
        reactor()->cancel_timer(this, 1);
}

int RealmAcceptor::make_svc_handler(RealmSocket* &sh)
{
    if (!sh)
        sh = new RealmSocket;

    sh->reactor(reactor());
    sh->set_session(new AuthSocket(*sh));
    return 0;
}

int RealmAcceptor::handle_timeout(const ACE_Time_Value& /*current_time*/, const void* /*act = 0*/)
{
    TC_LOG_DEBUG("server.authserver", "Resuming acceptor");
    reactor()->cancel_timer(this, 1);
    return reactor()->register_handler(this, ACE_Event_Handler::ACCEPT_MASK);
}

int RealmAcceptor::handle_accept_error()
{
#if defined(ENFILE) && defined(EMFILE)
    if (errno == ENFILE || errno == EMFILE)
    {
        TC_LOG_ERROR("server.authserver", "Out of file descriptors, suspending incoming connections for 10 seconds");
        reactor()->remove_handler(this, ACE_Event_Handler::ACCEPT_MASK | ACE_Event_Handler::DONT_CALL);
        reactor()->schedule_timer(this, NULL, ACE_Time_Value(10));
    }
#endif
    return 0;
}

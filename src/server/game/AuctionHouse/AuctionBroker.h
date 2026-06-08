#ifndef AUCTIONBROKER_H
#define AUCTIONBROKER_H

class AuctionBroker
{
public:
    AuctionBroker(void *context);
    ~AuctionBroker();

    int bind(char const *endpoint);
    void stop();

    void update();

private:
    void *m_context;
    void *m_responder;
    bool stopped_;
};

#endif // AUCTIONBROKER_H

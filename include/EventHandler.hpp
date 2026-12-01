#ifndef EVENTHANDLER_HPP
#define EVENTHANDLER_HPP

#include <cstddef>
#include "PollfdManager.hpp"
#include "ClientService.hpp"
#include "ConnectionService.hpp"
#include "BufferingService.hpp"
#include "ChannelService.hpp"

class EventHandler
{
    private:
        PollfdManager&      pollfdManager;
        ClientService&      clientService;
        ConnectionService&  connectionService;
        BufferingService&   bufferingService;
        ChannelService&   channelService;
        EventHandler(const EventHandler&);
        EventHandler& operator=(EventHandler&);
    public:
        EventHandler(PollfdManager&, ClientService&, ConnectionService&, BufferingService&, ChannelService&);
        ~EventHandler();
        void eventListenerLoop(std::size_t sfd);
        void connectHandler(std::size_t sfd);
        void disconnectHandler(std::size_t cfd);
        void readHandler(std::size_t cfd);
        void writeHandler(std::size_t cfd);
};

#endif // EVENTHANDLER_HPP


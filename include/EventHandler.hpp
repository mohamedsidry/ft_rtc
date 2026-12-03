#ifndef EVENTHANDLER_HPP
#define EVENTHANDLER_HPP

#include <cstddef>
#include "PollfdManager.hpp"
#include "ClientService.hpp"
#include "ConnectionService.hpp"
#include "BufferingService.hpp"
#include "ChannelService.hpp"
#include "ConnectionController.hpp"
#include "MessagingService.hpp"

class EventHandler
{
    private:
        const std::string&     serverPass;
        std::size_t            serverFD;
        PollfdManager          pollfdManager;
        ClientService          clientService;
        ConnectionService      connectionService;
        BufferingService       bufferingService;
        ChannelService         channelService;
        ConnectionController   connectionController;
        EventHandler(const EventHandler&);
        EventHandler& operator=(EventHandler&);
    public:
        EventHandler(const std::string& serverPass);
        ~EventHandler();
        void eventListenerLoop(std::size_t sfd);
        void connectHandler(std::size_t sfd);
        void disconnectHandler(std::size_t cfd);
        void readHandler(std::size_t cfd);
        void writeHandler(std::size_t cfd);
};

#endif // EVENTHANDLER_HPP


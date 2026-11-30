#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <cstddef>

#include "PollfdManager.hpp"
#include "ConnectionService.hpp"
#include "ClientService.hpp"
#include "BufferingService.hpp"
#include "EventHandler.hpp"

class Socket; // forward declaration

enum Status
{
    LISTENING,
    IDLE
};

class Server
{
    private:
        Status                      status;
        std::string                 password;
        std::size_t                 port;
        Socket *                    serverSocket;
        PollfdManager               pollfdManager;
        ConnectionService           connectionService;
        ClientService               clientService;
        BufferingService            bufferingService;
        EventHandler                eventHandler;
        //ChannelService              ChannelService;
        //MembershipService              membershipService;
        Server(const Server&);
        Server& operator=(const Server&);
        void    initServer(void);

    public:
        Server(const std::string& pass);
        ~Server();
        void listen(const std::string& port);
        void listen(int port);

};

#endif // SERVER_HPP


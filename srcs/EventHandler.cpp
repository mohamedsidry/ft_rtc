#include <sys/socket.h>
#include <poll.h>
#include <cerrno>
#include <cstring>
#include "EventHandler.hpp"
#include "SignalHandler.hpp"
#include "Connection.hpp"
#include "Logger.hpp"
#include "Exception.hpp"
#include "Pollfd.hpp"
#include "Config.hpp"


EventHandler::EventHandler(PollfdManager& pfdm, ClientService& cls, ConnectionService& cos, BufferingService& bus, ChannelService& cas):
pollfdManager(pfdm),
clientService(cls),
connectionService(cos),
bufferingService(bus),
channelService(cas)
{}



EventHandler::~EventHandler()
{}




void EventHandler::eventListenerLoop(std::size_t sfd)
{
    while(!SignalHandler::isSignaled)
    {
        std::size_t size = pollfdManager.pollSize();
        struct pollfd * pollfds = pollfdManager.pollToWatch();

        if (poll(pollfds, size, -1) < 0)
        {
            if (errno == EINTR)
                continue;
            else
                throw Exception(std::string("poll: ") + strerror(errno));
        }
        for (size_t i = 0; i < size; i++)
        {
            Pollfd pfd((pollfds + i)->fd, (pollfds + i)->events, (pollfds + i)->revents);
            if (pfd.hasEvent() == false)
                continue;
            if ((std::size_t)pfd.getPollFD() == sfd)
            {
                if (pfd.events_triggered(POLLIN))
                {
                    Logger::getInstance().debug("{event} : new connection.");
                    connectHandler(sfd);
                }
                else
                    Logger::getInstance().warn("{event} : non valid event.");
                continue;
            }
            if (pfd.events_triggered(POLLERR | POLLNVAL | POLLHUP))
            {
                Logger::getInstance().debug("{event} : hard disconnection.");
                disconnectHandler(pfd.getPollFD());
                continue;
            }
            if (pfd.events_triggered(POLLIN))
            {
                Logger::getInstance().debug("{event} : stream has data be processed.");
                readHandler(pfd.getPollFD());
            }
            if (pfd.events_triggered(POLLOUT))
            {
                Logger::getInstance().debug("{event} : stream has data to be sent.");
                writeHandler(pfd.getPollFD());
            }
        }
        pollfdManager.syncPoll();
    }
}


void EventHandler::connectHandler(std::size_t sfd)
{
    while (true)
    {
        Connection connection(sfd);

        if(connection.acceptConnection() == false)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                Logger::getInstance().debug("{connection} : all clients to connection established .");
            else
                Logger::getInstance().warn("{connection} : Failed to establish new connection :" + std::string(strerror(errno)));
            break;
        }
        if (connectionService.addConnection(connection.getCFD()) == false)
        {
            Logger::getInstance().warn("{connection} : Failed to add new connection.");
            connection.destroyConnection();
            return;
    
        }
        if (clientService.addClient(connection.getCFD(), connection.getClientHostName()) == false)
        {
            Logger::getInstance().warn("{connection} : Failed to add new client.");
            connectionService.removeConnection(connection.getCFD());
            return;
        }
        pollfdManager.addToWaitingList(connection.getCFD());
        Logger::getInstance().info("{connection} : New connection has been established.");
    }
}


void EventHandler::disconnectHandler(std::size_t cfd)
{
    // TODO : notify all channels that client it leaving before remove client and connection .
    // Remove : client from all channels .
    if (clientService.removeClient(cfd))
    {
        Logger::getInstance().debug("{disconnection} : client has been removed.");
        if (connectionService.removeConnection(cfd))
        {
            Logger::getInstance().debug("{disconnection} : connection has been closed.");
            if (bufferingService.destroyBuffering(cfd))
            {        
                Logger::getInstance().debug("{disconnection} : buffer memory has been destroyed.");        
                if (pollfdManager.ignore(cfd))
                    Logger::getInstance().info("{disconnection} : connection has been closed.");
            }
        }
    }
    else
        Logger::getInstance().warn("{disconnection} : Faild to remove client.");
}



void EventHandler::readHandler(std::size_t cfd)
{
    char buffer[Config::BUFFER_DEFAULT_SIZE];
    ssize_t bytes = recv(cfd, buffer, sizeof(buffer) - 1, 0);

    if (bytes == 0)
    {
        Logger::getInstance().debug("{event} : soft disconnection.");
        //TODO: notify channels before remove ;
        return disconnectHandler(cfd);
    }
    if (bytes < 0)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
            return;
        Logger::getInstance().warn("{event} : Failed to read data.");
        //TODO: notify channels before remove ;
        return disconnectHandler(cfd);
    }
    buffer[bytes] = '\0';
    bufferingService.pull(cfd, buffer);
    if (bufferingService.hasFrame(cfd))
    {
        Logger::getInstance().echo("IT HAS A F#CKING FRAME");
        Logger::getInstance().echo(bufferingService.getNextRFrame(cfd));
    }
    else
        Logger::getInstance().echo("NO F#CKING FRAME");
        
}


void EventHandler::writeHandler(std::size_t cfd)
{
    (void) cfd;
    //std::cout << "HANDLE WRITE" << std::endl;
    //std::cout << "Client FD : " << pollptr->fd << std::endl;
}


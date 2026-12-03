#include <sys/socket.h>
#include <cerrno>
#include <cstring>
#include "MessagingService.hpp"
#include "Exception.hpp"
#include "Logger.hpp"


MessagingService::MessagingService(){}
MessagingService::~MessagingService(){}



MessagingService& MessagingService::getInstance(void)
{
    static MessagingService instance;
    return instance;
}


std::size_t MessagingService::sendMessage(std::size_t fd, const std::string& message) const
{
    int result = send(fd, message.c_str(), message.length(), 0);
    if (result < 0)
        throw Exception("{message} : Faild to send message : " + std::string(strerror(errno)));
    return (std::size_t)result;
}



void    MessagingService::broadcast(std::size_t senderID, const std::string& message, const std::vector<std::size_t>& subscribers)
{

    std::vector<std::size_t>::const_iterator it;
    for (it =  subscribers.begin(); it != subscribers.end(); it++)
    {
        if (*it == senderID)
            continue;
        try
        {
            std::size_t succ = sendMessage(*it, message);
            if (succ != message.length())
                Logger::getInstance().warn("{message} : unable to broadcast full message");
        }
        catch(const Exception& e) {Logger::getInstance().warn(e.whats());}
    }
}


void MessagingService::broadcastAll(const std::string& message, const std::vector<std::size_t>& subscribers)
{

    std::vector<std::size_t>::const_iterator it;
    for (it =  subscribers.begin(); it != subscribers.end(); it++)
    {
        try
        {
            std::size_t succ = sendMessage(*it, message);
            if (succ != message.length())
                Logger::getInstance().warn("{message} : unable to broadcast full message");
        }
        catch(const Exception& e) {Logger::getInstance().warn(e.whats());}
    }
}


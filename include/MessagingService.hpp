#ifndef MESSAGINGSERVICE_HPP
#define MESSAGINGSERVICE_HPP

#include <string>
#include <cstddef>
#include <vector>

class MessagingService
{
    MessagingService();
    MessagingService(const MessagingService&);
    MessagingService& operator=(const MessagingService&);
    ~MessagingService();
    public:
        static MessagingService& getInstance(void);
        std::size_t sendMessage(std::size_t receiverID, const std::string& message) const;
        void broadcast(std::size_t senderID, const std::string& message, const std::vector<std::size_t>& subscribers);
        void broadcastAll(const std::string& message, const std::vector<std::size_t>& subscribers); 
};


#endif // MESSAGINGSERVICE_HPP


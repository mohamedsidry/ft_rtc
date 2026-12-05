#ifndef MESSAGEPARSER_HPP
#define MESSAGEPARSER_HPP

#include <string>
#include "Message.hpp"

class MessageParser
{
    private:
        MessageParser();
        MessageParser(const MessageParser&);
        MessageParser& operator=(const MessageParser&);
    
    public:
        static Message parse(const std::string& message);
};


#endif // MESSAGEPARSER_HPP


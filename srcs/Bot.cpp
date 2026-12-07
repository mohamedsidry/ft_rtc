#include <cctype>
#include "Bot.hpp"
#include "Logger.hpp"
#include "MessagingService.hpp"
#include "Config.hpp"
#include "Exception.hpp"
#include "Messenger.hpp"

Bot::Bot(){}

static void skipSpaces(const std::string& str, std::size_t& pos)
{
    while (pos < str.size() && std::isspace(static_cast<unsigned char>(str[pos])))
        ++pos;
}

static std::string toUpper(const std::string& str)
{
    std::string result = str;

    for (std::size_t i = 0; i < result.size(); ++i)
        result[i] = std::toupper(static_cast<unsigned char>(result[i]));

    return result;
}

static bool parsePrivmsg(const std::string& frame, std::string& target, std::string& message)
{
    std::size_t pos = 0;
    std::size_t end;

    if (!frame.empty() && frame[0] == ':') //check for the prefix
    {
        pos = frame.find(' ');
        if (pos == std::string::npos)
            return false;
    }

    skipSpaces(frame, pos);
    end = frame.find(' ', pos);
    if (end == std::string::npos)
        return false;
    
    if (frame.substr(pos, end - pos) != "PRIVMSG") //extract the command
        return false;
    
    pos = end;
    skipSpaces(frame, pos);
    end = frame.find(' ', pos);
    if (end == std::string::npos)
        return false;
    
    target = frame.substr(pos, end - pos);
    pos = end;
    skipSpaces(frame, pos);

    if (pos < frame.size() && frame[pos] == ':')
        pos++;
    message = frame.substr(pos); //extract the message after:
    if (message.empty()) //mini check for empty message
        return false; 
    return true;
}

std::string Bot::respond(const std::string& frame, const std::string& nick)
{
    std::string target;
    std::string message;

    if (!parsePrivmsg(frame, target, message))
        return "";

    if (toUpper(target) != toUpper(Config::BOT_NAME))
        return "";

    if (message == "!hello")
    {
        std::string response;

        response = ":" + Config::getServerName()
            + " PRIVMSG " + nick
            + " :Hello, " + nick + "! How can I assist you today?"
            + Config::CRLF;

        return response;
    }
    //to do: add more commands and responses here

    return "";
}

Bot::~Bot(){}

Bot& Bot::getInstance(void)
{
    static Bot instance;
    return instance;
}



void Bot::welcome(std::size_t clientID)
{
    try
    {
        Messenger::getInstance().sendMessage(clientID, Config::BOT_NAME + " : " + Config::WELCOME_MESSAGE);
        Logger::getInstance().debug("{bot} : sent a welcome message");
    }
    catch(const Exception& e)
    {
        Logger::getInstance().warn("{bot} : could not send a welcome message : " + e.whats());
    }
}

void Bot::goodbye(std::size_t clientID)
{
    try
    {
        Messenger::getInstance().sendMessage(clientID, Config::BOT_NAME + " : " + Config::GOODBYE_MESSAGE);
        Logger::getInstance().debug("{bot} : has sent a goodbye message");
    }
    catch(const Exception& e)
    {
        Logger::getInstance().warn("{bot} : could not send a goodbye message : " + e.whats());
    }
}



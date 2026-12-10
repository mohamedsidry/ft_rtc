#include <cctype>
#include <ctime>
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
    
    if (toUpper(frame.substr(pos, end - pos)) != "PRIVMSG") // incase the command is not PRIVMSG, we ignore it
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

static std::string buildResponse(const std::string& nick, const std::string& message)
{
    return ":" + Config::getServerName()
        + " PRIVMSG " + nick
        + " :" + message
        + Config::CRLF;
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

        response = buildResponse(nick, "Hello, " + nick + "! How can I assist you today?");

        return response;
    }
    else if (message == "!help")
        return buildResponse(nick, "Available commands: !hello, !help, !time, !joke");
    else if (message == "!time")
    {
        std::time_t now = std::time(NULL); //gets the current timestamp
        std::string timeStr = std::ctime(&now); //converts it into a readable local date and time
        if (!timeStr.empty())
            timeStr.erase(timeStr.size() - 1); //removes the newline added by ctime()
        std::string response;
        response = buildResponse(nick, "Current server time is: " + timeStr);
        return response;
    }
    else if (message == "!joke")
    {
        std::string joke = "Why do we prefer dark mode? because light attracts bugs!";
        return (buildResponse(nick, joke));
    }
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



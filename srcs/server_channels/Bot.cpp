
#include <ctime>
#include "Bot.hpp"
#include "Logger.hpp"
#include "MessagingService.hpp"
#include "Config.hpp"
#include "Exception.hpp"
#include "Messenger.hpp"

Bot::Bot()
{}

static std::string buildResponse(const std::string& nick, const std::string& message)
{
    return ":" + Config::BOT_NAME + "!bot@" + Config::getServerName()
        + " PRIVMSG " + nick
        + " :" + message
        + Config::CRLF;
}

std::string Bot::respond(const std::string& command, const std::string& nick)
{
    if (command == "!hello")
        return buildResponse(nick, "Hello, " + nick + "! How can I assist you today?");

    else if (command == "!help")
        return buildResponse(nick, "Available commands: !hello, !help, !time, !joke");

    else if (command == "!time")
    {
        std::time_t now = std::time(NULL);
        std::string timeStr = std::ctime(&now);

        if (!timeStr.empty())
            timeStr.erase(timeStr.size() - 1);

        return buildResponse(nick, "Current server time is: " + timeStr);
    }

    else if (command == "!joke")
        return buildResponse(nick, "Why do we prefer dark mode? because light attracts bugs!");

    return buildResponse(nick, "Unknown command, type !help for a list of available commands.");
}

Bot::~Bot()
{}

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

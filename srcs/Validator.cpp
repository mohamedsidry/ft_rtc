#include <algorithm>
#include "Validator.hpp"
#include "Utils.hpp"
#include "Exception.hpp"
#include "Config.hpp"

void Validator::validatePassword(const std::string& password)
{
    if (password.empty())
        throw Exception("argument: Invalid empty password.");  
}



int  Validator::validatePort(const std::string& port)
{
    if (port.empty())
        throw Exception("argument: Invalid empty port.");
    if (Utils::isAllWhitespace(port))
        throw Exception("argument: Invalid port.");
    if (!Utils::isAllDigits(port))
        throw Exception("argument: Invalid port.");
    return validatePort(Utils::atoi(port));
}


int Validator::validatePort(int port)
{
    if (port < 0 || (std::size_t)port > Config::MAX_PORT_RANGE)
        throw Exception("argument: Invalid port.");
    return port;
}



void Validator::validateChannelName(const std::string& name)
{
    if (name.empty() || Utils::isAllWhitespace(name))
        throw Exception("Empty channel name");
    if (name.size() > Config::CHANNEL_NAME_LIMIT)
        throw Exception("Too Long channel name : " + name);
    if (name.at(0) != '#' && name.at(0) != '&')
        throw Exception("Channel name `" + name + "` should start with # or &");
    if (name.find('\a') != std::string::npos)
        throw Exception("Channel name `" + name + "` should not contain Ctr+G (ascii 7)");
    if (name.find(',') != std::string::npos)
        throw Exception("Channel name `" + name + "` should not contain comma (,)");
    if (Utils::hasWhiteSpace(name))
        throw Exception("Channel name `" + name + "` should not contain space (' ')");
}

void Validator::validateChannelTopic(const std::string& topic)
{
    if (topic.empty() || Utils::isAllWhitespace(topic))
        throw Exception("Empty channel topic");
    if (topic.size() > Config::CHANNEL_TOPIC_LIMIT)
        throw Exception("Too Long channel topic : " + topic);
}


void Validator::validateClientNickName(const std::string& nickname)
{
    if (nickname.empty())
        throw Exception("{client} : nickname cannot be empty");

    if (nickname.size() > Config::CLIENT_NICKNAME_LIMIT)
        throw Exception("{client} : nickname exceeds 9 characters");

    // First character: letter or special character
    unsigned char first = static_cast<unsigned char>(nickname[0]);

    if (!std::isalpha(first) && !Utils::isNickSpecial(nickname[0]))
        throw Exception("{client} : invalid first character in nickname");

    // Remaining characters: letters, digits, special characters or '-'
    for (std::size_t i = 1; i < nickname.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(nickname[i]);

        if (!std::isalnum(c) && !Utils::isNickSpecial(nickname[i]) && nickname[i] != '-')
            throw Exception("{client} : invalid character in nickname");
    }
}


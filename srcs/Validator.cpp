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


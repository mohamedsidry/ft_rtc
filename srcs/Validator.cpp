#include "Validator.hpp"
#include "Utils.hpp"
#include "ServerException.hpp"

void Validator::validatePassword(const std::string& password)
{
    if (password.empty())
        throw ServerException("argument: Invalid empty password.");  
}



int  Validator::validatePort(const std::string& port)
{
    if (port.empty())
        throw ServerException("argument: Invalid empty port.");
    if (Utils::isAllWhitespace(port))
        throw ServerException("argument: Invalid port.");
    if (!Utils::isAllDigits(port))
        throw ServerException("argument: Invalid port.");
    return validatePort(Utils::atoi(port));
}


int Validator::validatePort(int port)
{
    if (port < 0 || port > 65535)
        throw ServerException("argument: Invalid port.");
    return port;
}


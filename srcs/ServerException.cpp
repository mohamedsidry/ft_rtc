#include "ServerException.hpp"


ServerException::ServerException(const std::string& emsg):
emsg(emsg)
{}

ServerException::~ServerException() throw() {}

const std::string& ServerException::whats(void) const throw() 
{
    return emsg;
}

const char * ServerException::what(void) const throw() 
{
    return emsg.c_str();
}


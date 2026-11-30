#ifndef SERVEREXCEPTION_HPP
#define SERVEREXCEPTION_HPP

#include <stdexcept>
#include <string>

class ServerException : public std::exception
{
    private:
        std::string emsg;
    public:
        ServerException(const std::string& emsg);
        virtual ~ServerException() throw();
        const std::string& whats(void) const throw();
        const char * what(void) const throw();
};

#endif // SERVEREXCEPTION_HPP


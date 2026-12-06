#include "Feedback.hpp"
#include "Config.hpp"
#include <sstream>

Feedback::Feedback(std::size_t code, const std::string& nick, const std::string& msg):
code(code),
nick(nick),
message(msg)
{}



Feedback::Feedback(std::size_t code, const std::string& msg):
code(code),
nick("*"),
message(msg)
{}



Feedback::Feedback(const Feedback& copy):
code(copy.code),
nick(copy.nick),
message(copy.message)
{}





Feedback& Feedback::operator=(const Feedback& other)
{
    if (this != &other)
    {
        this->code = other.code;
        this->nick = other.nick;
        this->message = other.message;
    }
    return (*this);
}




Feedback::~Feedback(){}





std::string Feedback::serialize(void)
{
    std::ostringstream ss;
    ss << ":" << Config::getServerName();
    if (code < 10)
        ss << " 00";
    else if (code < 100)
        ss << " 0";
    else
        ss << " ";
    ss << code << " " << nick << " :" << message << Config::CRLF;
    return ss.str();
}
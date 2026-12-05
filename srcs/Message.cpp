#include "Message.hpp"

Message::Message():
prefix(""),
command("")
{}


Message::Message(const Message& copy):
prefix(copy.prefix),
command(copy.command),
params(copy.params)
{}




Message& Message::operator=(const Message& other)
{
    if (this != &other)
    {
        this->prefix = other.prefix;
        this->command = other.command;
        this->params = other.params;
    }
    return (*this);
}


Message::~Message(){}

const std::string& Message::getPrefix(void) const {return prefix;}
const std::string& Message::getCommand(void) const {return command;}
const std::vector<std::string>& Message::getParams(void) const {return params;}



void Message::setPrefix(const std::string& value){prefix = value;}
void Message::setCommand(const std::string& value){command = value;}
void Message::addParam(const std::string& value){params.push_back(value);}


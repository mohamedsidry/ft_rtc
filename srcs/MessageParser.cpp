#include "MessageParser.hpp"






Message MessageParser::parse(const std::string& message)
{
    (void)message;
    //TODO: remove delimiter \r\n or \n from message depends on value of delemeter in config .
    //TODO: extract prefix (optional) .
    //TODO: extract command .
    //TODO: extract params .
    Message rfc_msg;
    return (rfc_msg);
}


#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <vector>

class Message
{
    private:
        std::string prefix;
        std::string command;
        std::vector<std::string> params;
    public:
        Message& operator=(const Message&);
        Message(const Message&);
        Message();
        ~Message();
        const std::string& getPrefix(void) const;
        const std::string& getCommand(void) const;
        const std::vector<std::string>& getParams(void) const;

        void setPrefix(const std::string&);
        void setCommand(const std::string&);
        void addParam(const std::string&);
};

#endif // MESSAGE_HPP




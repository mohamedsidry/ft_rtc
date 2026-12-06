#ifndef FEEDBACK_HPP
#define FEEDBACK_HPP

#include <string>
#include <cstddef>

class Feedback
{
    private:
        std::size_t code;
        std::string nick;
        std::string message;
    
    public:
        Feedback(std::size_t code, const std::string& nick, const std::string& msg);
        Feedback(std::size_t code, const std::string& msg);
        Feedback(const Feedback&);
        Feedback& operator=(const Feedback&);
        ~Feedback();
        std::string serialize(void) const;

};



#endif // FEEDBACK_HPP


#ifndef CONFIH_HPP
#define CONFIH_HPP

#include <string>
#include <cstddef>

// values are in .cpp

enum Level
{
    DEBUG,
    INFO,
    WARN,
    ERROR
};

class Config
{
    private:
        Config();
        Config(const Config&);
        Config& operator=(Config&);
        ~Config();
    public:
        static const std::string    C_BLACK;
        static const std::string    C_RED;
        static const std::string    C_GREEN;
        static const std::string    C_YELLOW;
        static const std::string    C_BLUE;
        static const std::string    C_WHITE;
        static const std::string    C_RESET;
        static const enum Level     LOG_LEVEL;
        static const std::string    FRAME_DELIMITER;
};


#endif // CONFIH_HPP


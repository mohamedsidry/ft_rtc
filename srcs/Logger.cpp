#include "Logger.hpp"
#include <iostream>



Logger::Logger(){}
Logger::~Logger(){}

Logger& Logger::getInstance(void)
{
    static Logger instance;
    return instance;
}




std::string Logger::mapper(Level lvl) const
{
    switch (lvl)
    {
        case DEBUG:
            return "\033[1;37mDEBUG\033[0m";
        case INFO:
            return "\033[1;34mINFO\033[0m";
        case WARN:
            return "\033[1;33mWARN\033[0m";
        case ERROR:
            return "\033[1;31mERROR\033[0m";
        default:
            return "\033[1;30mUNKNOWN\033[0m";
    }
}



void Logger::log(Level lvl, const std::string& message) const
{

    std::ostream& os = lvl >= WARN ? std::cerr : std::cout;
    if (lvl < LOG_LEVEL)
        return;
    os << "[" << mapper(lvl) << "] : " << message << std::endl;
}


void Logger::debug(const std::string& message) const
{
    log(DEBUG, message);
}


void Logger::info(const std::string& message) const
{
    log(INFO, message);
}


void Logger::warn(const std::string& message) const
{
    log(WARN, message);
}

void Logger::error(const std::string& message) const
{
    log(ERROR, message);
}



void Logger::echo(const std::string& feedback) const
{
    std::cout << "\033[1;32m[ECHO] : " << feedback << "\033[0m" << std::endl;
}


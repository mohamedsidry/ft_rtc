#include "Utils.hpp"
#include <cctype>


bool Utils::isAllWhitespace(const std::string& str)
{
    for (size_t i = 0; i < str.size(); i++)
        if (!std::isspace(static_cast<unsigned char>(str[i])))
            return false;
    return true;
}


bool Utils::isAllDigits(const std::string& str)
{
    for (size_t i = 0; i < str.size(); i++)
        if (!std::isdigit(static_cast<unsigned char>(str[i])))
            return false;
    return true;
}


bool Utils::isWithinPortRange(const std::string& str, std::size_t  max)
{
    std::size_t value = 0;
    for (std::size_t  i = 0; i < str.size(); i++)
    {
        value = value * 10 + str[i] - 48;
        if (value > max)
            return false;
    }
    return true;
}



int Utils::atoi(const std::string& number)
{
    unsigned long value = 0;
    std::size_t idx;
    if (number.empty())
        return 0;
    idx = 0;
    int sign = 1;
    while (isspace(static_cast<unsigned char>(number[idx])))
        idx++;
    
    if (static_cast<unsigned char>(number[idx]) == '+')
        idx++;
    else if (static_cast<unsigned char>(number[idx]) == '-')
    {
        sign = -1;
        idx++;
    }
    for (std::size_t  i = idx; i < number.size(); i++)
    {
        value = value * 10 + number[i] - 48;
        if (value > 2147483648 && sign == -1)
            return -2147483648;
        else if (value > 2147483647)
            return 2147483647;
    }
    return value * sign ;
}


std::string Utils::itoa(int n)
{
    std::string s_num;
    bool        sign = n < 0;
    if (n == 0)
        return "0";
    while (n > 0)
    {
        s_num.insert(0, 1, static_cast<unsigned char>( n % 10 + 48));
        n /= 10;
    }
    return sign ? s_num.insert(0, 1, '-') : s_num;
}


bool Utils::hasWhiteSpace(const std::string& str)
{
    for (size_t i = 0; i < str.size(); i++)
        if (std::isspace(static_cast<unsigned char>(str[i])))
            return true;
    return false;
}


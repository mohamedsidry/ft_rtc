#include "TestUnits.hpp"
#include "Config.hpp"

int TestUnits::passed = 0;
int TestUnits::failed = 0;

void TestUnits::begin(const std::string& title)
{
    passed = 0;
    failed = 0;
    std::cout << std::endl << Config::C_YELLOW <<  "=== "  << title << " ===" <<  Config::C_RESET << std::endl;
}

void TestUnits::check(bool condition, const std::string& description)
{
    if (condition)
    {
        ++passed;
        std::cout << Config::C_GREEN << "[PASS] : " << Config::C_RESET;
    }
    else
    {
        ++failed;
        std::cout << Config::C_RED << "[FAIL] : " << Config::C_RESET;
    }

    std::cout << description << std::endl;
}

void TestUnits::end()
{
    std::cout << "\nResults: " << Config::C_GREEN  << passed << " passed" << Config::C_RESET << " , " << Config::C_RED << failed << " failed" << Config::C_RESET << std::endl;
}


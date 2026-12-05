#ifndef TESTUNITS_HPP
#define TESTUNITS_HPP

#include <iostream>
#include <string>

class TestUnits
{
    private:
        static int passed;
        static int failed;

    public:
        static void begin(const std::string& title);
        static void check(bool condition, const std::string& description);
        static void end();
};

#define TEST_CHECK(condition, description) \
    TestUnits::check((condition), (description))

#define TEST_THROWS(expression, exceptionType, description) \
    do { \
        bool thrown = false; \
        try { \
            expression; \
        } \
        catch (const exceptionType&) { \
            thrown = true; \
        } \
        catch (...) { \
        } \
        TEST_CHECK(thrown, description); \
    } while (0)


#define TEST_NO_THROWS(expression, exceptionType, description) \
    do { \
        bool nthrown = true; \
        try { \
            expression; \
        } \
        catch (const exceptionType&) { \
            nthrown = false; \
        } \
        catch (...) { \
        } \
        TEST_CHECK(nthrown, description); \
    } while (0)

#endif // TESTUNITS_HPP


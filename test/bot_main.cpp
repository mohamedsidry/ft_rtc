#include <iostream>
#include "Bot.hpp"

/* to compile: c++ -std=c++98 -Wall -Werror -Wextra -pedantic -Iinclude \
test/bot_main.cpp \
srcs/Bot.cpp srcs/Config.cpp srcs/Utils.cpp \
srcs/Logger.cpp srcs/Messenger.cpp srcs/Exception.cpp \
-o bot_test*/

int main()
{
    Bot& bot = Bot::getInstance();
    std::string response;

    response = bot.respond("PRIVMSG BOT-3334 :!hello", "anass");
    std::cout << "Test 1:\n" << response << std::endl;

    response = bot.respond("privmsg BOT-3334 :!hello", "anass");
    std::cout << "Test 2:\n" << response << std::endl;

    response = bot.respond(
        ":Anass!user@localhost PRIVMSG BOT-3334 :!hello",
        "Anass"
    );
    std::cout << "Test 3:\n" << response << std::endl;

    response = bot.respond("PRIVMSG someone :!hello", "anass");
    std::cout << "Test 4:\n" << response << std::endl;

    response = bot.respond("PRIVMSG BOT-3334 :!unknown", "anass");
    std::cout << "Test 5:\n" << response << std::endl;

    std::cout << "Test 6:\n";
    std::cout << bot.respond("PRIVMSG BOT-3334 :!help", "anass");

    std::cout << "Test 7:\n";
    std::cout << bot.respond("PRIVMSG BOT-3334 :!time", "anass");

    std::cout << "Test 8:\n";
    std::cout << bot.respond("PRIVMSG BOT-3334 :!joke", "anass");

    return 0;
}
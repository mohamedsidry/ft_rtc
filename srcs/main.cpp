#include <cstdlib>
#include "Server.hpp"
#include "Exception.hpp"
#include "SignalHandler.hpp"
#include "Logger.hpp"
#include "Config.hpp"

// #include <termios.h>
// #include <unistd.h>

// void disableCtrlCDisplay(void)
// {
//     struct termios tty;

//     if (tcgetattr(STDIN_FILENO, &tty) == -1)
//         return;

//     tty.c_lflag &= ~ECHOCTL;

//     tcsetattr(STDIN_FILENO, TCSANOW, &tty);
// }

int main(int argc, char **argv)
{
    SignalHandler handler;
    Config::setServerName(argv[0]);
    //disableCtrlCDisplay();
    if (argc != 3)
    {
        Logger::getInstance().error(Config::ENVALID);
        return EXIT_FAILURE;
    }
    try
    {
        const std::string port = argv[1], password = argv[2];
        Server server(password);
        server.listen(port);
        Logger::getInstance().echo(Config::SERVER_DOWN_MESSAGE);
    }
    catch (const Exception& e)
    {
        Logger::getInstance().error(e.what());
    }
    return EXIT_FAILURE;
}

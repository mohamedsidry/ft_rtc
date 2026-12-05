
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cerrno>
#include <cstring>
#include <csignal>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/poll.h>

#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

// ============================================
// Connection structure
// ============================================

struct Connection
{
    int fd;
    bool connecting;
    bool connected;
    std::string output;

    Connection()
        : fd(-1), connecting(false), connected(false)
    {
    }
};

// ============================================
// Utility functions
// ============================================

bool parseNumber(const std::string& str, unsigned long& value)
{
    if (str.empty())
        return false;

    for (std::size_t i = 0; i < str.size(); ++i)
    {
        if (str[i] < '0' || str[i] > '9')
            return false;
    }

    errno = 0;

    char *end;
    value = strtoul(str.c_str(), &end, 10);

    return errno != ERANGE && *end == '\0';
}

void closeConnection(Connection& conn)
{
    if (conn.fd >= 0)
    {
        close(conn.fd);
        conn.fd = -1;
    }

    conn.connecting = false;
    conn.connected = false;
    conn.output.clear();
}

// ============================================
// Initialize non-blocking connections
// ============================================

std::vector<Connection> initConnections( const std::string& host, std::size_t count, unsigned long startPort)
{
    std::vector<Connection> connections;

    struct in_addr ip;

    if (inet_pton(AF_INET, host.c_str(), &ip) != 1)
    {
        std::cerr << "Error: invalid IPv4 address" << std::endl;
        return connections;
    }

    for (std::size_t i = 0; i < count; ++i)
    {
        Connection conn;

        conn.fd = socket(AF_INET, SOCK_STREAM, 0);

        if (conn.fd < 0)
        {
            std::cerr << "Error: socket: "
                      << strerror(errno) << std::endl;
            connections.push_back(conn);
            continue;
        }

        // Set non-blocking mode
        int flags = fcntl(conn.fd, F_GETFL, 0);

        if (flags < 0 ||
            fcntl(conn.fd, F_SETFL, flags | O_NONBLOCK) < 0)
        {
            std::cerr << "Error: fcntl: "
                      << strerror(errno) << std::endl;

            closeConnection(conn);
            connections.push_back(conn);
            continue;
        }

        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));

        addr.sin_family = AF_INET;
        addr.sin_port = htons(
            static_cast<unsigned short>(startPort)
        );

        addr.sin_addr = ip;

        int ret = connect(
            conn.fd,
            (struct sockaddr *)&addr,
            sizeof(addr)
        );

        if (ret == 0)
        {
            conn.connected = true;

            std::cout << "[" << i << "] Connected" << std::endl;
        }
        else if (errno == EINPROGRESS)
        {
            conn.connecting = true;

            std::cout << "[" << i
                      << "] Connecting..." << std::endl;
        }
        else
        {
            std::cerr << "[" << i << "] connect: "
                      << strerror(errno) << std::endl;

            closeConnection(conn);
        }

        connections.push_back(conn);
    }

    return connections;
}

// ============================================
// Parse user command
// Format: INDEX -> MESSAGE
// ============================================

bool parseCommand( const std::string& line, std::size_t& index, std::string& message)
{
    std::string::size_type pos = line.find("->");

    if (pos == std::string::npos)
    {
        std::cerr << "Invalid format. Use: 0 -> message"
                  << std::endl;
        return false;
    }

    std::string indexStr = line.substr(0, pos);

    // Remove surrounding whitespace from index
    std::string::size_type first =
        indexStr.find_first_not_of(" \t");

    if (first == std::string::npos)
        return false;

    std::string::size_type last =
        indexStr.find_last_not_of(" \t");

    indexStr = indexStr.substr(first, last - first + 1);

    unsigned long value;

    if (!parseNumber(indexStr, value))
    {
        std::cerr << "Invalid socket index" << std::endl;
        return false;
    }

    index = static_cast<std::size_t>(value);

    message = line.substr(pos + 2);

    // Remove leading whitespace from message
    first = message.find_first_not_of(" \t");

    if (first == std::string::npos)
        message.clear();
    else
        message = message.substr(first);

    return true;
}

// ============================================
// Queue a message for a socket
// ============================================

void sendMessage(std::vector<Connection>& connections, const std::string& line)
{
    std::size_t index;
    std::string message;

    if (!parseCommand(line, index, message))
        return;

    if (index >= connections.size())
    {
        std::cerr << "Invalid socket index: "
                  << index << std::endl;
        return;
    }

    Connection& conn = connections[index];

    if (conn.fd < 0)
    {
        std::cerr << "[" << index
                  << "] Socket is unavailable" << std::endl;
        return;
    }

    if (!conn.connected)
    {
        std::cerr << "[" << index
                  << "] Connection is not established yet"
                  << std::endl;
        return;
    }

    // Append CRLF
    message += "\r\n";

    // Queue data instead of blocking
    conn.output += message;

    std::cout << "[" << index
              << "] Message queued" << std::endl;
}

// ============================================
// Handle pending writes
// ============================================

void flushOutput(Connection& conn, std::size_t index)
{
    while (!conn.output.empty())
    {
        ssize_t sent = send(
            conn.fd,
            conn.output.data(),
            conn.output.size(),
            0
        );

        if (sent > 0)
        {
            conn.output.erase(0, sent);
            continue;
        }

        if (sent < 0 && errno == EINTR)
            continue;

        if (sent < 0 &&
            (errno == EAGAIN || errno == EWOULDBLOCK))
            return;

        std::cerr << "[" << index << "] send: "
                  << strerror(errno) << std::endl;

        closeConnection(conn);
        return;
    }
}

// ============================================
// Handle server responses
// ============================================

void receiveData(Connection& conn, std::size_t index)
{
    char buffer[4096];

    while (true)
    {
        ssize_t received = recv(
            conn.fd,
            buffer,
            sizeof(buffer),
            0
        );

        if (received > 0)
        {
            std::cout << "[" << index << "] "
                      << std::string(buffer, received);
            std::cout.flush();

            continue;
        }

        if (received == 0)
        {
            std::cout << "[" << index
                      << "] Server disconnected" << std::endl;

            closeConnection(conn);
            return;
        }

        if (errno == EINTR)
            continue;

        if (errno == EAGAIN || errno == EWOULDBLOCK)
            return;

        std::cerr << "[" << index << "] recv: "
                  << strerror(errno) << std::endl;

        closeConnection(conn);
        return;
    }
}

// ============================================
// Main event loop
// ============================================

void runClient(std::vector<Connection>& connections)
{
    std::string input;
    char buffer[4096];

    bool running = true;

    while (running)
    {
        std::vector<struct pollfd> fds(
            connections.size() + 1
        );

        // Monitor standard input
        fds[0].fd = STDIN_FILENO;
        fds[0].events = POLLIN;

        // Monitor connections
        for (std::size_t i = 0; i < connections.size(); ++i)
        {
            Connection& conn = connections[i];

            fds[i + 1].fd = conn.fd;

            fds[i + 1].events = 0;

            if (conn.fd < 0)
                continue;

            if (conn.connecting)
            {
                fds[i + 1].events |= POLLOUT;
            }
            else if (conn.connected)
            {
                fds[i + 1].events |= POLLIN;

                if (!conn.output.empty())
                    fds[i + 1].events |= POLLOUT;
            }
        }

        int ret = poll(&fds[0], fds.size(), -1);

        if (ret < 0)
        {
            if (errno == EINTR)
                continue;

            std::cerr << "Error: poll: "
                      << strerror(errno) << std::endl;
            break;
        }

        // ------------------------------------
        // Standard input
        // ------------------------------------

        if (fds[0].revents & (POLLIN | POLLHUP))
        {
            ssize_t n = read(
                STDIN_FILENO,
                buffer,
                sizeof(buffer)
            );

            if (n > 0)
            {
                input.append(buffer, n);

                std::string::size_type pos;

                while ((pos = input.find('\n')) !=
                       std::string::npos)
                {
                    std::string line = input.substr(0, pos);

                    if (!line.empty() &&
                        line[line.size() - 1] == '\r')
                    {
                        line.erase(line.size() - 1);
                    }

                    sendMessage(connections, line);

                    input.erase(0, pos + 1);
                }
            }
            else if (n == 0)
            {
                running = false;
            }
            else if (errno != EINTR)
            {
                std::cerr << "Error: stdin: "
                          << strerror(errno) << std::endl;

                running = false;
            }
        }

        // ------------------------------------
        // Socket events
        // ------------------------------------

        for (std::size_t i = 0; i < connections.size(); ++i)
        {
            Connection& conn = connections[i];

            if (conn.fd < 0)
                continue;

            short events = fds[i + 1].revents;

            if (events == 0)
                continue;

            // Complete non-blocking connection
            if (conn.connecting &&
                (events & (POLLOUT | POLLERR | POLLHUP)))
            {
                int error = 0;
                socklen_t len = sizeof(error);

                if (getsockopt(
                        conn.fd,
                        SOL_SOCKET,
                        SO_ERROR,
                        &error,
                        &len) < 0)
                {
                    error = errno;
                }

                if (error != 0)
                {
                    std::cerr << "[" << i << "] connect: "
                              << strerror(error) << std::endl;

                    closeConnection(conn);
                    continue;
                }

                conn.connecting = false;
                conn.connected = true;

                std::cout << "[" << i
                          << "] Connected successfully"
                          << std::endl;
            }

            if (conn.fd < 0 || !conn.connected)
                continue;

            // Receive server messages
            if (events & (POLLIN | POLLHUP))
            {
                receiveData(conn, i);
            }

            if (conn.fd < 0)
                continue;

            // Send queued messages
            if (events & POLLOUT)
            {
                flushOutput(conn, i);
            }

            // Handle socket errors
            if (conn.fd >= 0 &&
                (events & (POLLERR | POLLNVAL)))
            {
                std::cerr << "[" << i
                          << "] Socket error" << std::endl;

                closeConnection(conn);
            }
        }
    }
}

// ============================================
// Main
// ============================================

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        std::cerr << "Usage: " << argv[0] << " <host> <server-port> <connections-count>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string serverHost = argv[1];

    unsigned long serverPort;
    unsigned long connectionsCount;

    if (!parseNumber(argv[2], serverPort) ||
        !parseNumber(argv[3], connectionsCount))
    {
        std::cerr << "Error: invalid numeric argument" << std::endl;
        return EXIT_FAILURE;
    }

    if (serverPort < 1 || serverPort > 65535 || connectionsCount < 1)
    {
        std::cerr << "Error: invalid port or connection count" << std::endl;
        return EXIT_FAILURE;
    }

    // Prevent SIGPIPE from terminating the program
    signal(SIGPIPE, SIG_IGN);

    std::vector<Connection> connections = initConnections(serverHost, connectionsCount, serverPort);

    std::cout << "\nEnter messages using:" << std::endl;
    std::cout << "INDEX -> MESSAGE" << std::endl;
    std::cout << "Example: 0 -> hello world !" << std::endl;
    std::cout << "Press Ctrl+D to exit.\n" << std::endl;

    runClient(connections);

    // Cleanup
    for (std::size_t i = 0; i < connections.size(); ++i)
    {
        closeConnection(connections[i]);
    }

    return EXIT_SUCCESS;
}

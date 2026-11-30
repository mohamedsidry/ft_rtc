#ifndef CLIENTSERVICE_HPP
#define CLIENTSERVICE_HPP


#include <map>
#include <string>
#include <cstddef>

class Client;

class ClientService
{
    private:
        std::map<std::size_t , Client * > clients;
        ClientService(const ClientService&);
        ClientService& operator=(const ClientService&);
    public:
        ClientService();
        ~ClientService();
        bool    addClient(std::size_t fdid, const std::string& addr);
        bool    removeClient(std::size_t fdid);
        bool    hasClient(std::size_t fdid) const;
        std::map<std::size_t, Client *>::iterator findClient(std::size_t fdid);
};


#endif // CLIENTSERVICE_HPP


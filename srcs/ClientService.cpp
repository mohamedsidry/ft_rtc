#include <algorithm>
#include "ClientService.hpp"
#include "Client.hpp"
#include "Exception.hpp"

ClientService::ClientService()
{}

ClientService::~ClientService()
{
    std::map<std::size_t, Client *>::iterator it;

    for (it = clients.begin(); it != clients.end(); ++it)
        delete it->second;
    clients.clear();
}


bool ClientService::addClient(std::size_t fdid, const std::string& addr)
{
    if (hasClient(fdid))
        return false;

    clients[fdid] = new Client(addr);
    return true;
}

bool    ClientService::removeClient(std::size_t fdid)
{
    std::map<std::size_t, Client * >::iterator target = clients.find(fdid);
    if (target != clients.end())
    {
        delete target->second;
        clients.erase(target);
        return true;
    }
    return false;
}


bool    ClientService::hasClient(std::size_t fdid) const
{
    return clients.find(fdid) != clients.end();
}



const Client& ClientService::getClientByID(std::size_t id) const
{
    std::map<std::size_t, Client *>::const_iterator clid = clients.find(id);
    if (clid == clients.end())
        throw Exception("{clientservice} : tring to get client by id which is not exist: (Hint) : use hasClient for safe use");
    Client * client = clid->second;
    if (client == NULL)
        throw Exception("{clientservice} : dangling client ID");
    return *client;
}


Client& ClientService::getClientByID(std::size_t id)
{
    std::map<std::size_t, Client *>::const_iterator  clid = clients.find(id);
    if (clid == clients.end())
        throw Exception("{clientservice} : tring to get client by id which is not exist: (Hint) : use hasClient for safe use");
    Client * client = clid->second;
    if (client == NULL)
        throw Exception("{clientservice} : dangling client ID");
    return *client;
}


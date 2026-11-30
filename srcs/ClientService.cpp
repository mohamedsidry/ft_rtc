#include <algorithm>
#include "ClientService.hpp"
#include "Client.hpp"

ClientService::ClientService()
{}

ClientService::~ClientService()
{
    std::map<std::size_t, Client *>::iterator it;

    for (it = clients.begin(); it != clients.end(); ++it)
        delete it->second;
    clients.clear();
}


bool    ClientService::addClient(std::size_t fdid, const std::string& addr)
{
    clients[fdid] = new Client(addr);
    return hasClient(fdid);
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

std::map<std::size_t, Client *>::iterator ClientService::findClient(std::size_t fdid)
{
    return clients.find(fdid);
}



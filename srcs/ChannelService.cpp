
#include <algorithm>
#include "ChannelService.hpp"
#include "Channel.hpp"
#include "Logger.hpp"


// Constructor
ChannelService::ChannelService() : nextID(1)
{
}

// Destructor
ChannelService::~ChannelService()
{
    std::map<std::size_t, Channel *>::iterator it;
    for (it = channels.begin(); it != channels.end(); ++it)
        delete it->second;
    channels.clear();
    subscribes.clear();
    moderators.clear();
    invitee.clear();
}

// Add a new channel
bool ChannelService::addChannel(const std::string& name, std::size_t ownerId)
{
    if (hasChannel(name))
        return false;
    channels[nextID] = new Channel(name);
    subscribes[nextID] = std::vector<std::size_t>(1, ownerId);
    moderators[nextID] = std::vector<std::size_t>(1, ownerId);
    Logger::getInstance().debug("{channel} : created successfuly");
    ++nextID;
    return true;
}

// Remove a channel
bool ChannelService::removeChannel(std::size_t cid)
{
    std::map<std::size_t, Channel *>::iterator cha = channels.find(cid);
    if (cha == channels.end())
        return false;
    Logger::getInstance().debug("{channel} : removed successfuly");
    delete cha->second;
    channels.erase(cha);
    subscribes.erase(cid);
    moderators.erase(cid);
    invitee.erase(cid);
    return true;
}

// Get channel ID by name
std::size_t ChannelService::getChannelID(const std::string& name) const
{
    std::map<std::size_t, Channel *>::const_iterator it;

    for (it = channels.begin(); it != channels.end(); ++it)
    {
        if (name == it->second->getChannelName())
            return it->first;
    }
    return 0;
}

// Check if channel exists
bool ChannelService::hasChannel(const std::string& name) const
{
    std::map<std::size_t, Channel *>::const_iterator it;
    for (it = channels.begin(); it != channels.end(); ++it)
    {
        if (name == it->second->getChannelName())
            return true;
    }
    return false;
}

// Subscribe a client
bool ChannelService::subscribe(std::size_t channelID, std::size_t clientID)
{
    if (channels.find(channelID) == channels.end())
        return false;
    std::vector<std::size_t>& subs = subscribes[channelID];
    if (std::find(subs.begin(), subs.end(), clientID) != subs.end())
        return false;
    Logger::getInstance().debug("{channel} : subscribed successfuly");
    subs.push_back(clientID);
    return true;
}


bool ChannelService::unSubscribeAll(std::size_t clientID)
{
    std::map<std::size_t, Channel *>::const_iterator it;
    for (it = channels.begin(); it != channels.end(); it++)
    {
        if (isSubscribed(it->first, clientID) == true)
            unSubscribe(it->first, clientID);
    }
    return true;
}

// Unsubscribe a client
bool ChannelService::unSubscribe(std::size_t channelID, std::size_t clientID)
{
    std::map<std::size_t, std::vector<std::size_t> >::iterator it = subscribes.find(channelID);
    if (it == subscribes.end())
        return false;
    std::vector<std::size_t>& subs = it->second;
    std::vector<std::size_t>::iterator target = std::find(subs.begin(), subs.end(), clientID);
    if (target == subs.end())
        return false;
    Logger::getInstance().debug("{channel} : unsubscribed successfuly");
    subs.erase(target);
    if (subs.empty())
        removeChannel(channelID);
    return true;
}

// Check if a client is subscribed
bool ChannelService::isSubscribed(std::size_t channelID, std::size_t clientID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it = subscribes.find(channelID);
    if (it == subscribes.end())
        return false;
    const std::vector<std::size_t>& subs = it->second;
    return std::find(subs.begin(), subs.end(), clientID) != subs.end();
}

// Add a moderator
bool ChannelService::addModerator(std::size_t channelID, std::size_t clientID)
{
    if (channels.find(channelID) == channels.end())
        return false;
    std::vector<std::size_t>& mods = moderators[channelID];
    if (std::find(mods.begin(), mods.end(), clientID) != mods.end())
        return false;
    Logger::getInstance().debug("{channel} : moderate successfuly");
    mods.push_back(clientID);
    return true;
}

// Remove a moderator
bool ChannelService::removeModerator(std::size_t channelID, std::size_t clientID)
{
    std::map<std::size_t, std::vector<std::size_t> >::iterator it = moderators.find(channelID);
    if (it == moderators.end())
        return false;
    std::vector<std::size_t>& mods = it->second;
    std::vector<std::size_t>::iterator target =
        std::find(mods.begin(), mods.end(), clientID);
    if (target == mods.end())
        return false;
    Logger::getInstance().debug("{channel} : dismoderate successfuly");
    mods.erase(target);
    return true;
}

// Invite a client
bool ChannelService::invite(std::size_t channelID, std::size_t clientID)
{
    if (channels.find(channelID) == channels.end())
        return false;
    std::vector<std::size_t>& invites = invitee[channelID];
    if (std::find(invites.begin(), invites.end(), clientID) != invites.end())
        return false;
    Logger::getInstance().debug("{channel} : invite successfuly");
    invites.push_back(clientID);
    return true;
}

// Remove an invitation
bool ChannelService::unInvite(std::size_t channelID, std::size_t clientID)
{
    std::map<std::size_t, std::vector<std::size_t> >::iterator it = invitee.find(channelID);
    if (it == invitee.end())
        return false;
    std::vector<std::size_t>& invites = it->second;
    std::vector<std::size_t>::iterator target =
        std::find(invites.begin(), invites.end(), clientID);
    if (target == invites.end())
        return false;
    Logger::getInstance().debug("{channel} : unInvite successfuly");
    invites.erase(target);
    return true;
}

// Check if a client is invited
bool ChannelService::isInvited(std::size_t channelID, std::size_t clientID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it = invitee.find(channelID);
    if (it == invitee.end())
        return false;
    const std::vector<std::size_t>& invites = it->second;
    return std::find(invites.begin(), invites.end(), clientID) != invites.end();
}

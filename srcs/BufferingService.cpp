#include <algorithm>
#include "BufferingService.hpp"


const std::string BufferingService::FRAME_DELIMITER = "\r\n";

BufferingService::BufferingService()
{}


BufferingService::~BufferingService()
{}



void BufferingService::pull(std::size_t id, const std::string& data)
{
    std::map<std::size_t, std::string>::iterator it = inbuffs.find(id);

    if (it == inbuffs.end())
        inbuffs[id] = data;
    else
        inbuffs[id] += data;
}

void BufferingService::push(std::size_t id, const std::string& data)
{
    std::map<std::size_t, std::string>::iterator it = outbuffs.find(id);

    if (it == outbuffs.end())
        outbuffs[id] = data;
    else
        outbuffs[id] += data;
}

void BufferingService::moveOffset(std::size_t id, std::size_t steps)
{
    std::map<std::size_t, std::size_t>::iterator it = offsets.find(id);
    //TODO: this need better improve for now data is remain in buffer even when sent , could be shifted ...
    if (it == offsets.end())
        offsets[id] = 0;
    it->second +=  steps;
}



bool BufferingService::hasFrame(std::size_t id) const
{
    std::map<std::size_t, std::string>::const_iterator it = inbuffs.find(id);
    if (it == inbuffs.end())
        return false;
    return (it->second.find(FRAME_DELIMITER) != std::string::npos);
}


std::string BufferingService::getNextRFrame(std::size_t id)
{
    std::map<std::size_t, std::string>::iterator it = inbuffs.find(id);
    if (it == inbuffs.end())
        return "";
    std::size_t offset = it->second.find(FRAME_DELIMITER);
    std::string frame = it->second.substr(0, offset);
    it->second = it->second.substr(offset + 1);
    return frame;
}


bool BufferingService::destroyBuffering(std::size_t id)
{
    std::map<std::size_t, std::string>::iterator init = inbuffs.find(id);
    if (init != inbuffs.end())
        inbuffs.erase(init);
    std::map<std::size_t, std::string>::iterator ouit = outbuffs.find(id);
    if (ouit != outbuffs.end())
        outbuffs.erase(ouit);
    std::map<std::size_t, std::size_t>::iterator ofit = offsets.find(id);
    if (ofit != offsets.end())
        offsets.erase(ofit);
    return true;
}

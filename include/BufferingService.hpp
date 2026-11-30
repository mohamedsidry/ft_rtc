#ifndef BUFFERINGSERVICE_HPP
#define BUFFERINGSERVICE_HPP

#include <string>
#include <cstddef>
#include <map>

class BufferingService
{
    private:
        std::map<std::size_t, std::string> inbuffs;
        std::map<std::size_t, std::string> outbuffs;
        std::map<std::size_t, std::size_t> offsets;
        BufferingService(const BufferingService&);
        BufferingService& operator=(const BufferingService&);
    public:
        static const std::string FRAME_DELIMITER ; 
        BufferingService();
        ~BufferingService();
        void    pull(std::size_t, const std::string& data);
        void    push(std::size_t, const std::string& data);
        std::string getNextRFrame(std::size_t id);
        bool    hasFrame(std::size_t id) const;
        void    moveOffset(std::size_t id, std::size_t steps);
        bool    destroyBuffering(std::size_t id);

};

#endif // BUFFERINGSERVICE_HPP


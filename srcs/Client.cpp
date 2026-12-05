#include "Client.hpp"
#include "Validator.hpp"

Client::Client(const std::string& hostname):
nickname(""),
username(""),
hostname(hostname),
hostuser(""),
registered(false),
signup(false)
{}

Client::~Client()
{
}

const std::string&  Client::getNickName(void) const {return this->nickname;}
const std::string&  Client::getUserName(void) const {return this->username;}
const std::string&  Client::getHostName(void) const {return this->hostname;}
const std::string&  Client::getHostUser(void) const {return this->hostuser;}

void Client::setNickName(const std::string& nickname){
    Validator::validateClientNickName(nickname);
    this->nickname = nickname;
}
void Client::setUserName(const std::string& username){this->username = username;}
void Client::setHostUser(const std::string& hostuser){this->hostuser = hostuser;}

void                Client::doRegister(void) {this->registered = true;}
void                Client::doSignup(void) {this->signup = true;}
bool                Client::isRegistered(void) const {return this->registered;}
bool                Client::isSigned(void) const {return this->signup;}


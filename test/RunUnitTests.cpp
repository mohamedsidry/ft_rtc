#include <string>
#include <climits>
#include <iostream>
#include <poll.h>
#include "Utils.hpp"
#include "Exception.hpp"
#include "TestUnits.hpp"
#include "Logger.hpp"
#include "Config.hpp"
#include "Validator.hpp"
#include "Channel.hpp"
#include "ChannelService.hpp"
#include "Client.hpp"
#include "ClientService.hpp"
#include "BufferingService.hpp"
#include "PollfdManager.hpp"

void utilsTest(void);
void passwordValidatorTest(void);
void portValidatorTest(void);
void channelTest(void);
void channelServiceTest(void);
void clientTest(void);
void clientServiceTest(void);
void bufferingServiceTest(void);
void pollfdManagerTest(void);
void RunUnitTests(void)
{
    passwordValidatorTest();
    portValidatorTest();
    utilsTest();
    channelTest();
    channelServiceTest();
    clientTest();
    clientServiceTest();
    bufferingServiceTest();
    pollfdManagerTest();
}





void utilsTest(void)
{
    TestUnits::begin("Test Utils");
    TEST_CHECK(Utils::isAllWhitespace(" \t") == true, "{isAllWhitespace} : Only whitespace");
    TEST_CHECK(Utils::isAllWhitespace(" \tc") == false, "{isAllWhitespace} : With non whitespace");
    TEST_CHECK(Utils::isAllDigits("34447") == true, "{isAllDigits} : Only digits");
    TEST_CHECK(Utils::isAllWhitespace("652g2") == false, "{isAllDigits} : With non digit");
    TEST_CHECK(Utils::atoi("3334") == 3334, "{atoi} :  3334");
    TEST_CHECK(Utils::atoi("-1") == -1, "{atoi} : -1");
    TEST_CHECK(Utils::atoi("-2147483648") == INT_MIN, "{atoi} : MIN_INT");
    TEST_CHECK(Utils::atoi("2147483647") == INT_MAX, "{atoi} :  MAX_INT");
    TEST_CHECK(Utils::atoi("2147483648") == INT_MAX, "{atoi} : Overflow");
    TestUnits::end();

}

void passwordValidatorTest(void)
{
    TestUnits::begin("Test Password validation");
    TEST_NO_THROWS(Validator::validatePassword("*******"), Exception, "{validatePassword} : valid password, it should not throw");
    TEST_NO_THROWS(Validator::validatePassword("  "), Exception, "{validatePassword} : only space password, it should not throw");
    TEST_THROWS(Validator::validatePassword(""), Exception, "{validatePassword} : empty password, it should throw");
    TestUnits::end();
}


void portValidatorTest(void)
{
    TestUnits::begin("Test Port validation");
    TEST_NO_THROWS(Validator::validatePort("3334"), Exception, "{validatePort} : valid string port, it should not throw");
    TEST_NO_THROWS(Validator::validatePort(3334), Exception, "{validatePort} : valid int port, it should not throw");
    TEST_THROWS(Validator::validatePort(""), Exception, "{validatePort} : empty port, it should throw");
    TEST_THROWS(Validator::validatePort("54d4"), Exception, "{validatePort} : non digit port, it should throw");
    TEST_THROWS(Validator::validatePort(-1), Exception, "{validatePort} : negative port, it should throw");
    TEST_THROWS(Validator::validatePort(Config::MAX_PORT_RANGE + 1), Exception, "{validatePort} : above range port, it should throw");
    TestUnits::end();
}




void channelTest(void)
{
    TestUnits::begin("Test Channel");

    // =================================
    // Constructor with default values
    // =================================

    TEST_NO_THROWS(
        Channel("#general", "General discussion"),
        Exception,
        "{channel} : valid constructor with default values"
    );

    Channel defaultChannel("#general", "General discussion");

    TEST_CHECK(
        defaultChannel.getChannelName() == "#general",
        "{channel} : default constructor name"
    );

    TEST_CHECK(
        defaultChannel.getChannelTopic() == "General discussion",
        "{channel} : default constructor topic"
    );

    TEST_CHECK(
        defaultChannel.getChannelKey() == Config::CHANNEL_DEFAULT_KEY,
        "{channel} : default constructor key"
    );

    TEST_CHECK(
        defaultChannel.getChannelLimit() == Config::CHANNEL_DEFAULT_SUBSCRIBERS_LIMIT,
        "{channel} : default constructor limit"
    );

    TEST_CHECK(
        defaultChannel.getChannelModes() == Config::CHANNEL_DEFAULT_MODES,
        "{channel} : default constructor modes"
    );

    // =================================
    // Full constructor
    // =================================

    TEST_NO_THROWS(
        Channel("#private", "Private discussion", "secret", 100, "+it"),
        Exception,
        "{channel} : valid full constructor"
    );

    Channel fullChannel("#private", "Private discussion", "secret", 100, "+it");

    TEST_CHECK(
        fullChannel.getChannelName() == "#private",
        "{channel} : full constructor name"
    );

    TEST_CHECK(
        fullChannel.getChannelTopic() == "Private discussion",
        "{channel} : full constructor topic"
    );

    TEST_CHECK(
        fullChannel.getChannelKey() == "secret",
        "{channel} : full constructor key"
    );

    TEST_CHECK(
        fullChannel.getChannelLimit() == 100,
        "{channel} : full constructor limit"
    );

    TEST_CHECK(
        fullChannel.getChannelModes() == "+it",
        "{channel} : full constructor modes"
    );

    // =================================
    // Channel name validation
    // =================================

    TEST_THROWS(
        Channel("general", "Topic"),
        Exception,
        "{channel} : name without # or &"
    );

    TEST_THROWS(
        Channel("", "Topic"),
        Exception,
        "{channel} : empty name"
    );

    TEST_THROWS(
        Channel("   ", "Topic"),
        Exception,
        "{channel} : whitespace name"
    );

    TEST_THROWS(
        Channel("#general,test", "Topic"),
        Exception,
        "{channel} : name containing comma"
    );

    TEST_THROWS(
        Channel("#general test", "Topic"),
        Exception,
        "{channel} : name containing space"
    );

    TEST_THROWS(
        Channel("#general\atest", "Topic"),
        Exception,
        "{channel} : name containing Ctrl+G"
    );

    TEST_THROWS(
        Channel(
            std::string("#") +
            std::string(Config::CHANNEL_NAME_LIMIT, 'a'),
            "Topic"
        ),
        Exception,
        "{channel} : name exceeding maximum length"
    );

    // =================================
    // Channel topic validation
    // =================================

    TEST_THROWS(
        Channel("#general", ""),
        Exception,
        "{channel} : empty topic"
    );

    TEST_THROWS(
        Channel("#general", "   "),
        Exception,
        "{channel} : whitespace topic"
    );

    TEST_THROWS(
        Channel("#general", "\t"),
        Exception,
        "{channel} : tab topic"
    );

    TEST_THROWS(
        Channel(
            "#general",
            std::string(Config::CHANNEL_TOPIC_LIMIT + 1, 'a')
        ),
        Exception,
        "{channel} : topic exceeding maximum length"
    );

    // =================================
    // Setters
    // =================================

    fullChannel.setChannelName("&newchannel");

    TEST_CHECK(
        fullChannel.getChannelName() == "&newchannel",
        "{channel} : set name"
    );

    fullChannel.setChannelTopic("Updated topic");

    TEST_CHECK(
        fullChannel.getChannelTopic() == "Updated topic",
        "{channel} : set topic"
    );

    fullChannel.setChannelKey("newsecret");

    TEST_CHECK(
        fullChannel.getChannelKey() == "newsecret",
        "{channel} : set key"
    );

    fullChannel.setChannelLimit(250);

    TEST_CHECK(
        fullChannel.getChannelLimit() == 250,
        "{channel} : set limit"
    );

    fullChannel.setChannelModes("+nt");

    TEST_CHECK(
        fullChannel.getChannelModes() == "+nt",
        "{channel} : set modes"
    );

    // =================================
    // Invalid setters
    // =================================

    TEST_THROWS(
        fullChannel.setChannelName("invalid"),
        Exception,
        "{channel} : set invalid name"
    );

    TEST_CHECK(
        fullChannel.getChannelName() == "&newchannel",
        "{channel} : name unchanged after invalid setter"
    );

    TEST_THROWS(
        fullChannel.setChannelName(""),
        Exception,
        "{channel} : set empty name"
    );

    TEST_THROWS(
        fullChannel.setChannelTopic(""),
        Exception,
        "{channel} : set empty topic"
    );

    TEST_THROWS(
        fullChannel.setChannelTopic(
            std::string(Config::CHANNEL_TOPIC_LIMIT + 1, 'a')
        ),
        Exception,
        "{channel} : set oversized topic"
    );

    TEST_CHECK(
        fullChannel.getChannelTopic() == "Updated topic",
        "{channel} : topic unchanged after invalid setter"
    );

    // =================================
    // Key, limit and modes setters
    // =================================

    fullChannel.setChannelKey("");

    TEST_CHECK(
        fullChannel.getChannelKey().empty(),
        "{channel} : empty key"
    );

    fullChannel.setChannelLimit(0);

    TEST_CHECK(
        fullChannel.getChannelLimit() == 0,
        "{channel} : zero limit"
    );

    fullChannel.setChannelModes("");

    TEST_CHECK(
        fullChannel.getChannelModes().empty(),
        "{channel} : empty modes"
    );

    TestUnits::end();
}





void channelServiceTest(void)
{
    TestUnits::begin("Test ChannelService");

    ChannelService service;

    // =========================
    // Channel creation
    // =========================

    TEST_NO_THROWS( service.addChannel("#general", "General discussion", 10), Exception, "{ChannelService} : create channel");

    TEST_THROWS(service.addChannel("#general", "Another topic", 20), Exception, "{ChannelService} : duplicate channel");

    TEST_CHECK(service.hasChannel("#general") == true, "{ChannelService} : channel exists by name");

    TEST_CHECK(service.hasChannel(1) == true, "{ChannelService} : channel exists by ID");

    TEST_CHECK(service.hasChannel("#unknown") == false, "{ChannelService} : unknown channel name");

    TEST_CHECK(service.hasChannel(999) == false, "{ChannelService} : unknown channel ID");

    TEST_CHECK(service.getChannelID("#general") == 1, "{ChannelService} : get channel ID");

    TEST_CHECK(service.getChannelID("#unknown") == 0,"{ChannelService} : unknown channel ID returns zero");

    // =========================
    // Channel retrieval
    // =========================

    TEST_CHECK(service.getChannelByID(1).getChannelName() == "#general", "{ChannelService} : get channel by ID");

    TEST_THROWS(service.getChannelByID(999), Exception, "{ChannelService} : get nonexistent channel");

    TEST_CHECK(service.getAllChannels().size() == 1, "{ChannelService} : get all channels");

    // =========================
    // Subscription
    // =========================

    TEST_CHECK(service.isSubscribed(1, 10) == true, "{ChannelService} : owner automatically subscribed");

    TEST_CHECK(service.subscribe(1, 20) == true, "{ChannelService} : subscribe client");

    TEST_CHECK(service.subscribe(1, 20) == false, "{ChannelService} : duplicate subscription");

    TEST_CHECK(service.subscribe(999, 30) == false, "{ChannelService} : subscribe nonexistent channel");

    TEST_CHECK(service.isSubscribed(1, 20) == true, "{ChannelService} : check subscription");

    TEST_CHECK(service.hasSubscribers(1) == true, "{ChannelService} : channel has subscribers");

    TEST_CHECK(service.getAllSubscribers(1).size() == 2, "{ChannelService} : get all subscribers");

    // =========================
    // Moderators
    // =========================

    TEST_CHECK(service.isModerator(1, 10) == true, "{ChannelService} : owner is moderator");

    TEST_CHECK(service.addModerator(1, 20) == true, "{ChannelService} : add moderator");

    TEST_CHECK(service.addModerator(1, 20) == false, "{ChannelService} : duplicate moderator");

    TEST_CHECK(service.isModerator(1, 20) == true, "{ChannelService} : check moderator");

    TEST_CHECK(service.hasModerator(1) == true, "{ChannelService} : channel has moderators");

    TEST_CHECK(service.removeModerator(1, 20) == true, "{ChannelService} : remove moderator");

    TEST_CHECK(service.isModerator(1, 20) == false, "{ChannelService} : moderator removed");

    // =========================
    // Invitations
    // =========================

    TEST_CHECK(service.invite(1, 30) == true, "{ChannelService} : invite client");

    TEST_CHECK(service.invite(1, 30) == false, "{ChannelService} : duplicate invitation");

    TEST_CHECK(service.isInvited(1, 30) == true, "{ChannelService} : check invitation");

    TEST_CHECK(service.unInvite(1, 30) == true, "{ChannelService} : remove invitation");

    TEST_CHECK(service.isInvited(1, 30) == false, "{ChannelService} : invitation removed");

    // =========================
    // Unsubscription
    // =========================

    TEST_CHECK(service.unSubscribe(1, 20) == true, "{ChannelService} : unsubscribe client");

    TEST_CHECK(service.isSubscribed(1, 20) == false, "{ChannelService} : client unsubscribed");

    TEST_CHECK(service.unSubscribe(1, 20) == false, "{ChannelService} : unsubscribe twice");

    // =========================
    // Channel removal
    // =========================

    TEST_CHECK(service.removeChannel(999) == false, "{ChannelService} : remove nonexistent channel");

    TEST_CHECK(service.removeChannel(1) == true, "{ChannelService} : remove existing channel");

    TEST_CHECK(service.hasChannel(1) == false, "{ChannelService} : channel removed");

    TEST_CHECK(service.removeChannel(1) == false, "{ChannelService} : remove channel twice");

    TestUnits::end();
}





void clientTest(void)
{
    TestUnits::begin("Test Client");

    // =========================
    // Constructor
    // =========================

    TEST_NO_THROWS(Client("localhost"), Exception, "{client} : valid constructor");

    Client client("localhost");

    // =========================
    // Default values
    // =========================

    TEST_CHECK(client.getNickName().empty(), "{client} : default nickname");
    TEST_CHECK(client.getUserName().empty(), "{client} : default username");
    TEST_CHECK(client.getHostName() == "localhost", "{client} : hostname initialization");
    TEST_CHECK(client.getHostUser().empty(), "{client} : default hostuser");
    TEST_CHECK(client.isRegistered() == false, "{client} : initially not registered");
    TEST_CHECK(client.isSigned() == false, "{client} : initially not signed");

    // =========================
    // Valid nicknames
    // =========================

    TEST_NO_THROWS(client.setNickName("Leet"), Exception, "{client} : normal nickname");
    TEST_CHECK(client.getNickName() == "Leet", "{client} : nickname assigned");

    TEST_NO_THROWS(client.setNickName("Leet123"), Exception, "{client} : nickname with digits");
    TEST_CHECK(client.getNickName() == "Leet123", "{client} : nickname with digits assigned");

    TEST_NO_THROWS(client.setNickName("Leet-Doe"), Exception, "{client} : nickname with hyphen");
    TEST_CHECK(client.getNickName() == "Leet-Doe", "{client} : nickname with hyphen assigned");

    TEST_NO_THROWS(client.setNickName("_Leet"), Exception, "{client} : nickname starting with underscore");
    TEST_CHECK(client.getNickName() == "_Leet", "{client} : nickname starting with underscore assigned");

    TEST_NO_THROWS(client.setNickName("[Leet]"), Exception, "{client} : nickname with brackets");
    TEST_CHECK(client.getNickName() == "[Leet]", "{client} : nickname with brackets assigned");

    TEST_THROWS(client.setNickName("1337-leet"), Exception, "{client} : nickname starting with digit");

    TEST_NO_THROWS(client.setNickName("J"), Exception, "{client} : single character nickname");
    TEST_CHECK(client.getNickName() == "J", "{client} : single character nickname assigned");

    TEST_NO_THROWS(client.setNickName("`Leet^"), Exception, "{client} : nickname with IRC special characters");

    // =========================
    // Invalid nicknames
    // =========================

    TEST_THROWS(client.setNickName(""), Exception, "{client} : empty nickname");
    TEST_THROWS(client.setNickName("1234567890"), Exception, "{client} : nickname exceeding 9 characters");
    TEST_THROWS(client.setNickName("123Leet"), Exception, "{client} : nickname starting with digit");
    TEST_THROWS(client.setNickName("-Leet"), Exception, "{client} : nickname starting with hyphen");
    TEST_THROWS(client.setNickName("Leet Doe"), Exception, "{client} : nickname containing space");
    TEST_THROWS(client.setNickName("Leet,Doe"), Exception, "{client} : nickname containing comma");
    TEST_THROWS(client.setNickName("Leet!"), Exception, "{client} : nickname containing !");
    TEST_THROWS(client.setNickName("Leet@"), Exception, "{client} : nickname containing @");
    TEST_THROWS(client.setNickName("Leet*"), Exception, "{client} : nickname containing *");
    TEST_THROWS(client.setNickName("Leet?"), Exception, "{client} : nickname containing ?");
    TEST_THROWS(client.setNickName("Leet#"), Exception, "{client} : nickname containing #");
    TEST_THROWS(client.setNickName("Leet&"), Exception, "{client} : nickname containing &");
    TEST_THROWS(client.setNickName("Leet:"), Exception, "{client} : nickname containing colon");
    TEST_THROWS(client.setNickName("Leet\n"), Exception, "{client} : nickname containing newline");

    // =========================
    // Nickname unchanged after invalid assignment
    // =========================

    client.setNickName("Alice");

    TEST_THROWS(client.setNickName("Invalid Nick"), Exception, "{client} : invalid nickname assignment");

    TEST_CHECK(client.getNickName() == "Alice", "{client} : nickname unchanged after invalid assignment");

    TEST_THROWS(client.setNickName("1234567890"), Exception, "{client} : invalid long nickname assignment");

    TEST_CHECK(client.getNickName() == "Alice", "{client} : nickname unchanged after long nickname");

    // =========================
    // Username
    // =========================

    client.setUserName("Leet123");

    TEST_CHECK(client.getUserName() == "Leet123", "{client} : set username");

    client.setUserName("newuser");

    TEST_CHECK(client.getUserName() == "newuser", "{client} : update username");

    client.setUserName("");

    TEST_CHECK(client.getUserName().empty(), "{client} : empty username");

    // =========================
    // Hostuser
    // =========================

    client.setHostUser("Leet");

    TEST_CHECK(client.getHostUser() == "Leet", "{client} : set hostuser");

    client.setHostUser("admin");

    TEST_CHECK(client.getHostUser() == "admin", "{client} : update hostuser");

    client.setHostUser("");

    TEST_CHECK(client.getHostUser().empty(), "{client} : empty hostuser");

    // =========================
    // Hostname
    // =========================

    TEST_CHECK(client.getHostName() == "localhost", "{client} : hostname remains unchanged");

    // =========================
    // Registration
    // =========================

    TEST_CHECK(client.isRegistered() == false, "{client} : not registered initially");

    client.doRegister();

    TEST_CHECK(client.isRegistered() == true, "{client} : registered after doRegister");

    client.doRegister();

    TEST_CHECK(client.isRegistered() == true, "{client} : repeated registration");

    // =========================
    // Signup
    // =========================

    TEST_CHECK(client.isSigned() == false, "{client} : not signed initially");

    client.doSignup();

    TEST_CHECK(client.isSigned() == true, "{client} : signed after doSignup");

    client.doSignup();

    TEST_CHECK(client.isSigned() == true, "{client} : repeated signup");

    // =========================
    // Independent clients
    // =========================

    Client client2("remotehost");

    TEST_CHECK(client2.getHostName() == "remotehost", "{client} : second client hostname");
    TEST_CHECK(client2.getNickName().empty(), "{client} : second client default nickname");
    TEST_CHECK(client2.getUserName().empty(), "{client} : second client default username");
    TEST_CHECK(client2.getHostUser().empty(), "{client} : second client default hostuser");
    TEST_CHECK(client2.isRegistered() == false, "{client} : second client not registered");
    TEST_CHECK(client2.isSigned() == false, "{client} : second client not signed");

    client2.setNickName("Bob");

    TEST_CHECK(client2.getNickName() == "Bob", "{client} : second client nickname");
    TEST_CHECK(client.getNickName() == "Alice", "{client} : independent nicknames");

    TestUnits::end();
}




void clientServiceTest(void)
{
    TestUnits::begin("Test ClientService");

    ClientService service;

    // =========================
    // Initial state
    // =========================

    TEST_CHECK(service.hasClient(1) == false, "{clientservice} : initially empty");
    TEST_CHECK(service.hasClient(999) == false, "{clientservice} : unknown client");

    // =========================
    // Add clients
    // =========================

    TEST_CHECK(service.addClient(1, "localhost") == true, "{clientservice} : add first client");
    TEST_CHECK(service.hasClient(1) == true, "{clientservice} : first client exists");

    TEST_CHECK(service.addClient(2, "192.168.1.10") == true, "{clientservice} : add second client");
    TEST_CHECK(service.hasClient(2) == true, "{clientservice} : second client exists");

    TEST_CHECK(service.addClient(3, "127.0.0.1") == true, "{clientservice} : add third client");
    TEST_CHECK(service.hasClient(3) == true, "{clientservice} : third client exists");

    // =========================
    // Get client by ID
    // =========================

    TEST_CHECK(service.getClientByID(1).getHostName() == "localhost", "{clientservice} : get first client");
    TEST_CHECK(service.getClientByID(2).getHostName() == "192.168.1.10", "{clientservice} : get second client");
    TEST_CHECK(service.getClientByID(3).getHostName() == "127.0.0.1", "{clientservice} : get third client");

    // =========================
    // Modify client
    // =========================

    service.getClientByID(1).setNickName("Alice");

    TEST_CHECK(service.getClientByID(1).getNickName() == "Alice", "{clientservice} : modify client nickname");

    service.getClientByID(1).setUserName("alice123");

    TEST_CHECK(service.getClientByID(1).getUserName() == "alice123", "{clientservice} : modify client username");

    service.getClientByID(1).setHostUser("alice");

    TEST_CHECK(service.getClientByID(1).getHostUser() == "alice", "{clientservice} : modify client hostuser");

    // =========================
    // Client independence
    // =========================

    service.getClientByID(2).setNickName("Bob");

    TEST_CHECK(service.getClientByID(2).getNickName() == "Bob", "{clientservice} : second client nickname");
    TEST_CHECK(service.getClientByID(1).getNickName() == "Alice", "{clientservice} : clients are independent");

    // =========================
    // Registration and signup
    // =========================

    TEST_CHECK(service.getClientByID(1).isRegistered() == false, "{clientservice} : client initially not registered");

    service.getClientByID(1).doRegister();

    TEST_CHECK(service.getClientByID(1).isRegistered() == true, "{clientservice} : client registered");

    TEST_CHECK(service.getClientByID(1).isSigned() == false, "{clientservice} : client initially not signed");

    service.getClientByID(1).doSignup();

    TEST_CHECK(service.getClientByID(1).isSigned() == true, "{clientservice} : client signed");

    // =========================
    // Duplicate file descriptor
    // =========================

    TEST_CHECK(service.addClient(1, "anotherhost") == false, "{clientservice} : reject duplicate ID");
    TEST_CHECK(service.getClientByID(1).getHostName() == "localhost", "{clientservice} : original client preserved");
    // =========================
    // Get nonexistent client
    // =========================

    TEST_THROWS(service.getClientByID(999), Exception, "{clientservice} : get nonexistent client");

    // =========================
    // Remove clients
    // =========================

    TEST_CHECK(service.removeClient(2) == true, "{clientservice} : remove second client");

    TEST_CHECK(service.hasClient(2) == false, "{clientservice} : second client removed");

    TEST_CHECK(service.removeClient(2) == false, "{clientservice} : remove already removed client");

    TEST_CHECK(service.removeClient(999) == false, "{clientservice} : remove nonexistent client");

    TEST_CHECK(service.hasClient(1) == true, "{clientservice} : first client still exists");
    TEST_CHECK(service.hasClient(3) == true, "{clientservice} : third client still exists");

    // =========================
    // Remove remaining clients
    // =========================

    TEST_CHECK(service.removeClient(1) == true, "{clientservice} : remove first client");
    TEST_CHECK(service.removeClient(3) == true, "{clientservice} : remove third client");

    TEST_CHECK(service.hasClient(1) == false, "{clientservice} : first client no longer exists");
    TEST_CHECK(service.hasClient(3) == false, "{clientservice} : third client no longer exists");

    // =========================
    // Empty service
    // =========================

    TEST_CHECK(service.removeClient(1) == false, "{clientservice} : remove from empty service");

    TestUnits::end();
}




void bufferingServiceTest(void)
{
    TestUnits::begin("Test BufferingService");

    BufferingService service;

    // =========================
    // Initial state
    // =========================

    TEST_CHECK(service.hasFrame(1) == false, "{buffering} : initially no frame");
    TEST_CHECK(service.hasCachToSend(1) == false, "{buffering} : initially no data to send");
    TEST_CHECK(service.isBufferExhausted(1) == false, "{buffering} : initially buffer not exhausted");

    // =========================
    // Receive cache
    // =========================

    service.cachRecv(1, "PING");

    TEST_CHECK(service.hasFrame(1) == false, "{buffering} : incomplete frame");
    TEST_CHECK(service.isBufferExhausted(1) == false, "{buffering} : small receive buffer");

    service.cachRecv(1, " :server\r\n");

    TEST_CHECK(service.hasFrame(1) == true, "{buffering} : complete frame received");

    // =========================
    // Extract received frames
    // =========================

    TEST_CHECK(service.getNextRFrame(1) == "PING :server", "{buffering} : extract first frame");
    TEST_CHECK(service.hasFrame(1) == false, "{buffering} : frame removed after extraction");

    // =========================
    // Multiple received frames
    // =========================

    service.cachRecv(2, "PING\r\nPONG\r\nHELLO\r\n");

    TEST_CHECK(service.hasFrame(2) == true, "{buffering} : multiple frames available");

    TEST_CHECK(service.getNextRFrame(2) == "PING", "{buffering} : extract first of multiple frames");
    TEST_CHECK(service.hasFrame(2) == true, "{buffering} : second frame still available");

    TEST_CHECK(service.getNextRFrame(2) == "PONG", "{buffering} : extract second frame");
    TEST_CHECK(service.hasFrame(2) == true, "{buffering} : third frame still available");

    TEST_CHECK(service.getNextRFrame(2) == "HELLO", "{buffering} : extract third frame");
    TEST_CHECK(service.hasFrame(2) == false, "{buffering} : all frames extracted");

    // =========================
    // Incomplete frame across multiple receives
    // =========================

    service.cachRecv(3, "HEL");

    TEST_CHECK(service.hasFrame(3) == false, "{buffering} : incomplete first receive");

    service.cachRecv(3, "LO\r");

    TEST_CHECK(service.hasFrame(3) == false, "{buffering} : incomplete second receive");

    service.cachRecv(3, "\n");

    TEST_CHECK(service.hasFrame(3) == true, "{buffering} : frame completed after multiple receives");
    TEST_CHECK(service.getNextRFrame(3) == "HELLO", "{buffering} : extract completed frame");

    // =========================
    // Empty and unknown receive buffers
    // =========================

    TEST_CHECK(service.getNextRFrame(999) == "", "{buffering} : get frame from unknown ID");
    TEST_CHECK(service.hasFrame(999) == false, "{buffering} : unknown ID has no frame");

    // =========================
    // Send cache
    // =========================

    service.cachSend(10, "PING");

    TEST_CHECK(service.hasCachToSend(10) == true, "{buffering} : send buffer contains data");
    TEST_CHECK(service.pullCach(10) == "PING", "{buffering} : pull first send cache");

    service.cachSend(10, " PONG");

    TEST_CHECK(service.pullCach(10) == "PING PONG", "{buffering} : append send cache");

    // =========================
    // Synchronize send offset
    // =========================

    service.syncSendOffset(10, 5);

    TEST_CHECK(service.pullCach(10) == "PONG", "{buffering} : synchronize partial send");

    service.syncSendOffset(10, 2);

    TEST_CHECK(service.pullCach(10) == "NG", "{buffering} : synchronize second partial send");

    service.syncSendOffset(10, 2);

    TEST_CHECK(service.pullCach(10).empty(), "{buffering} : send buffer exhausted after synchronization");
    TEST_CHECK(service.hasCachToSend(10) == false, "{buffering} : no data remaining to send");

    // =========================
    // Synchronize with zero bytes
    // =========================

    service.cachSend(11, "HELLO");

    service.syncSendOffset(11, 0);

    TEST_CHECK(service.pullCach(11) == "HELLO", "{buffering} : zero offset changes nothing");

    // =========================
    // Synchronize unknown ID
    // =========================

    service.syncSendOffset(999, 10);

    TEST_CHECK(service.hasCachToSend(999) == false, "{buffering} : synchronize unknown send buffer");

    // =========================
    // Independent buffers
    // =========================

    service.cachSend(20, "CLIENT_A");
    service.cachSend(21, "CLIENT_B");

    TEST_CHECK(service.pullCach(20) == "CLIENT_A", "{buffering} : first client send buffer");
    TEST_CHECK(service.pullCach(21) == "CLIENT_B", "{buffering} : second client send buffer");

    service.cachRecv(20, "PING\r\n");
    service.cachRecv(21, "PONG\r\n");

    TEST_CHECK(service.getNextRFrame(20) == "PING", "{buffering} : first client receive buffer");
    TEST_CHECK(service.getNextRFrame(21) == "PONG", "{buffering} : second client receive buffer");

    // =========================
    // Destroy buffering
    // =========================

    service.cachRecv(30, "PING\r\n");
    service.cachSend(30, "PONG");

    TEST_CHECK(service.destroyBuffering(30) == true, "{buffering} : destroy existing buffers");

    TEST_CHECK(service.hasFrame(30) == false, "{buffering} : receive buffer destroyed");
    TEST_CHECK(service.hasCachToSend(30) == false, "{buffering} : send buffer destroyed");

    TEST_CHECK(service.destroyBuffering(30) == true, "{buffering} : destroy nonexistent buffers");

    // =========================
    // Buffer exhaustion
    // =========================

    std::string largeBuffer(Config::BUFFER_CACH_LIMIT, 'A');

    service.cachRecv(40, largeBuffer);

    TEST_CHECK(service.isBufferExhausted(40) == true, "{buffering} : buffer reaches configured limit");

    service.destroyBuffering(40);

    std::string validBuffer(Config::BUFFER_CACH_LIMIT - 1, 'A');

    service.cachRecv(41, validBuffer);

    TEST_CHECK(service.isBufferExhausted(41) == false, "{buffering} : buffer below configured limit");

    service.destroyBuffering(41);

    // =========================
    // Buffer exhaustion with delimiter
    // =========================

    std::string longFrame(Config::BUFFER_CACH_LIMIT, 'A');

    service.cachRecv(42, longFrame);

    TEST_CHECK(service.isBufferExhausted(42) == true, "{buffering} : oversized frame without delimiter");

    service.destroyBuffering(42);

    TestUnits::end();
}



void pollfdManagerTest(void)
{
    TestUnits::begin("Test PollfdManager");

    PollfdManager manager;

    // =========================
    // Initial state
    // =========================

    TEST_CHECK(manager.pollSize() == 0, "{pollmanager} : initially empty");
    TEST_CHECK(manager.pollToWatch() == NULL, "{pollmanager} : poll pointer initially valid");

    // =========================
    // Add to watch list
    // =========================

    manager.addToWatchList(10);

    TEST_CHECK(manager.pollSize() == 1, "{pollmanager} : add first descriptor");
    TEST_CHECK(manager.pollToWatch()[0].fd == 10, "{pollmanager} : first descriptor value");

    manager.addToWatchList(20);

    TEST_CHECK(manager.pollSize() == 2, "{pollmanager} : add second descriptor");
    TEST_CHECK(manager.pollToWatch()[1].fd == 20, "{pollmanager} : second descriptor value");

    manager.addToWatchList(30);

    TEST_CHECK(manager.pollSize() == 3, "{pollmanager} : add third descriptor");

    // =========================
    // Add to waiting list
    // =========================

    manager.addToWaitingList(40);

    TEST_CHECK(manager.pollSize() == 3, "{pollmanager} : waiting descriptor not immediately watched");

    // =========================
    // Synchronize poll
    // =========================

    manager.syncPoll();

    TEST_CHECK(manager.pollSize() == 4, "{pollmanager} : synchronize waiting list");
    TEST_CHECK(manager.pollToWatch()[0].fd == 40, "{pollmanager} : waiting descriptor inserted first");
    TEST_CHECK(manager.pollToWatch()[1].fd == 10, "{pollmanager} : original first descriptor preserved");
    TEST_CHECK(manager.pollToWatch()[2].fd == 20, "{pollmanager} : original second descriptor preserved");
    TEST_CHECK(manager.pollToWatch()[3].fd == 30, "{pollmanager} : original third descriptor preserved");

    // =========================
    // Ignore descriptor
    // =========================

    TEST_CHECK(manager.ignore(20) == true, "{pollmanager} : ignore existing descriptor");
    TEST_CHECK(manager.pollToWatch()[2].fd == -1, "{pollmanager} : ignored descriptor marked as -1");

    TEST_CHECK(manager.ignore(999) == false, "{pollmanager} : ignore nonexistent descriptor");

    TEST_CHECK(manager.pollSize() == 4, "{pollmanager} : ignore does not immediately remove descriptor");

    // =========================
    // Synchronize after ignore
    // =========================

    manager.syncPoll();

    TEST_CHECK(manager.pollSize() == 3, "{pollmanager} : synchronize removes ignored descriptor");
    TEST_CHECK(manager.pollToWatch()[0].fd == 40, "{pollmanager} : waiting descriptor remains");
    TEST_CHECK(manager.pollToWatch()[1].fd == 10, "{pollmanager} : first descriptor remains");
    TEST_CHECK(manager.pollToWatch()[2].fd == 30, "{pollmanager} : third descriptor remains");

    // =========================
    // Remove events
    // =========================

    TEST_CHECK(manager.removeEvent(10, POLLIN) == true, "{pollmanager} : remove POLLIN event");
    TEST_CHECK((manager.pollToWatch()[1].events & POLLIN) == 0, "{pollmanager} : POLLIN removed");

    TEST_CHECK(manager.removeEvent(10, POLLOUT) == true, "{pollmanager} : remove POLLOUT event");
    TEST_CHECK((manager.pollToWatch()[1].events & POLLOUT) == 0, "{pollmanager} : POLLOUT removed");

    TEST_CHECK(manager.removeEvent(999, POLLIN) == false, "{pollmanager} : remove event from nonexistent descriptor");

    // =========================
    // Add events
    // =========================

    TEST_CHECK(manager.addEvent(10, POLLIN) == true, "{pollmanager} : add POLLIN event");
    TEST_CHECK((manager.pollToWatch()[1].events & POLLIN) != 0, "{pollmanager} : POLLIN added");

    TEST_CHECK(manager.addEvent(10, POLLOUT) == true, "{pollmanager} : add POLLOUT event");
    TEST_CHECK((manager.pollToWatch()[1].events & POLLOUT) != 0, "{pollmanager} : POLLOUT added");

    TEST_CHECK(manager.addEvent(999, POLLIN) == false, "{pollmanager} : add event to nonexistent descriptor");

    // =========================
    // Event independence
    // =========================

    TEST_CHECK(manager.addEvent(30, POLLIN) == true, "{pollmanager} : add event to another descriptor");

    TEST_CHECK((manager.pollToWatch()[1].events & POLLIN) != 0, "{pollmanager} : first descriptor keeps POLLIN");
    TEST_CHECK((manager.pollToWatch()[2].events & POLLIN) != 0, "{pollmanager} : third descriptor has independent POLLIN");

    // =========================
    // Ignore all remaining descriptors
    // =========================

    TEST_CHECK(manager.ignore(40) == true, "{pollmanager} : ignore waiting descriptor after synchronization");
    TEST_CHECK(manager.ignore(10) == true, "{pollmanager} : ignore first descriptor");
    TEST_CHECK(manager.ignore(30) == true, "{pollmanager} : ignore third descriptor");

    manager.syncPoll();

    TEST_CHECK(manager.pollSize() == 0, "{pollmanager} : all descriptors removed");

    // =========================
    // Empty synchronization
    // =========================

    manager.syncPoll();

    TEST_CHECK(manager.pollSize() == 0, "{pollmanager} : synchronize empty lists");

    // =========================
    // Add after empty state
    // =========================

    manager.addToWaitingList(50);

    TEST_CHECK(manager.pollSize() == 0, "{pollmanager} : waiting list remains separate");

    manager.syncPoll();

    TEST_CHECK(manager.pollSize() == 1, "{pollmanager} : add after empty state");
    TEST_CHECK(manager.pollToWatch()[0].fd == 50, "{pollmanager} : correct descriptor after empty state");

    TestUnits::end();
}

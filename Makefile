
NAME = ircserv
TEST_NAME = unit_tests

CXX = c++
CXXVERSION = -std=c++98
CXXFLAGS = -Wall -Werror -Wextra -pedantic


# STYLE AND COLORS
RED = \033[1;31m
GREEN = \033[1;32m
YELLOW = \033[1;33m
PURPLE = \033[1;34m
RESET = \033[0m


# BUILD DIRECTORIES
BUILD_DIR = build
TEST_BUILD_DIR = build.test


# HEADERS
HPP = include/Config.hpp \
      include/Utils.hpp \
      include/SignalHandler.hpp \
      include/Exception.hpp \
      include/Server.hpp \
      include/Validator.hpp \
      include/Socket.hpp \
      include/Pollfd.hpp \
      include/PollfdManager.hpp \
      include/Logger.hpp \
      include/Connection.hpp \
      include/ConnectionService.hpp \
      include/Client.hpp \
      include/ClientService.hpp \
      include/BufferingService.hpp \
      include/EventHandler.hpp \
      include/Channel.hpp \
      include/ChannelService.hpp \
      include/MessagingService.hpp \
      include/Bot.hpp \
      include/Message.hpp \
      include/MessageParser.hpp


# PRODUCTION SOURCES
MAIN = srcs/main.cpp \
       srcs/Config.cpp \
       srcs/Utils.cpp \
       srcs/SignalHandler.cpp \
       srcs/Exception.cpp \
       srcs/Server.cpp \
       srcs/Validator.cpp \
       srcs/Socket.cpp \
       srcs/Pollfd.cpp \
       srcs/PollfdManager.cpp \
       srcs/Logger.cpp \
       srcs/Connection.cpp \
       srcs/ConnectionService.cpp \
       srcs/Client.cpp \
       srcs/ClientService.cpp \
       srcs/BufferingService.cpp \
       srcs/EventHandler.cpp \
       srcs/Channel.cpp \
       srcs/ChannelService.cpp \
       srcs/MessagingService.cpp \
       srcs/ConnectionController.cpp \
       srcs/Bot.cpp \
       srcs/Messenger.cpp \
       srcs/ChatController.cpp \
       srcs/Message.cpp \
       srcs/MessageParser.cpp


# PRODUCTION OBJECTS
SRCS = $(MAIN)

OBJS = $(SRCS:%.cpp=$(BUILD_DIR)/%.o)


# UNIT TEST SOURCES
TEST_SRCS = $(filter-out srcs/main.cpp,$(MAIN)) \
            test/main.cpp \
            test/RunUnitTests.cpp \
            $(wildcard test/TestUnits.cpp)

TEST_OBJS = $(TEST_SRCS:%.cpp=$(TEST_BUILD_DIR)/%.o)


# =========================
# PRODUCTION BUILD
# =========================

all: $(NAME)

$(NAME): $(OBJS)
	@printf "$(YELLOW) Building : $(PURPLE)%s$(RESET)\n" $@
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) $(OBJS) -o $@


# PRODUCTION COMPILATION
$(BUILD_DIR)/%.o: %.cpp $(HPP)
	@mkdir -p $(dir $@)
	@printf "$(YELLOW) Compile : $(PURPLE)%s$(RESET)\n" $<
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) -Iinclude -c $< -o $@


# =========================
# UNIT TEST BUILD
# =========================

$(TEST_BUILD_DIR)/%.o: %.cpp $(HPP)
	@mkdir -p $(dir $@)
	@printf "$(YELLOW) Test Compile : $(PURPLE)%s$(RESET)\n" $<
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) -Iinclude -Itest -c $< -o $@


# TEST EXECUTABLE
$(TEST_NAME): $(TEST_OBJS)
	@printf "$(YELLOW) Building Tests : $(PURPLE)%s$(RESET)\n" $@
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) $(TEST_OBJS) -o $@


# RUN TESTS AND CLEAN AUTOMATICALLY
runTest: $(TEST_NAME)
	@printf "$(GREEN) RUNNING UNIT TESTS $(RESET)\n"
	@./$(TEST_NAME); STATUS=$$?; \
	rm -rf $(TEST_BUILD_DIR) $(TEST_NAME); \
	exit $$STATUS


# =========================
# RUN SERVER
# =========================

PARAMS = 7331 leet-1337

run: $(NAME)
	@printf "$(YELLOW) RUNNING : $(PURPLE)./%s$(RESET)\n" $<
	@./$< $(PARAMS)


# =========================
# CLEAN
# =========================

clean:
	@printf "$(YELLOW) Removing object files $(RESET)\n"
	@rm -rf $(BUILD_DIR) $(TEST_BUILD_DIR)

fclean: clean
	@printf "$(YELLOW) Removing executables $(RESET)\n"
	@rm -f $(NAME) $(TEST_NAME)


# REBUILD
re: fclean all


.PHONY: all clean fclean re run runTest

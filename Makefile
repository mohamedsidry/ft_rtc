NAME = ircserv



CXX = c++
CXXVERSION = -std=c++98
CXXFLAGS = -Wall -Werror -Wextra -pedantic


# STYLE AND COLORS
RED = \033[1;31m
GREEN = \033[1;32m
YELLOW = \033[1;33m
PURPLE = \033[1;34m
RESET = \033[0m

# SOURCES
BUILD_DIR = build
HPP =	include/Config.hpp \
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
		include/ConnectionService.hpp \
		include/Bot.hpp



MAIN =	srcs/main.cpp \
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
		srcs/ChatController.cpp



SRCS = $(MAIN)

OBJS = $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

all : $(NAME)

$(NAME) : $(OBJS)
	@printf "$(YELLOW) Building : $(PURPLE)%s$(RESET)\n" $@
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) $(OBJS) -o $@



$(BUILD_DIR)/%.o: %.cpp $(HPP)
	@mkdir -p $(dir $@)
	@printf "$(YELLOW) Compile :  $(PURPLE)%s$(RESET)\n" $<
	@$(CXX) $(CXXVERSION) $(CXXFLAGS) -Iinclude -c $< -o $@


clean:
	@printf "$(YELLOW) remove :  $(PURPLE)%s$(RESET)\n" $(OBJS)
	@rm -fr $(OBJS) $(BUILD_DIR)


fclean: clean
	@printf "$(YELLOW) remove :  $(PURPLE)%s$(RESET)\n" $(OBJS)
	@rm -fr $(NAME)


PARAMS = 3334 wu-tang-1337
run : $(NAME)
	@printf "$(YELLOW) RUNNING :  $(PURPLE)./%s$(RESET)\n" $<
	@./$< $(PARAMS)

re : fclean all

.PHONY: all clean fclean re runtest%  
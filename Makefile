##
## EPITECH PROJECT, 2026
## G-CCP-400-PAR-4-1-theplazza-17
## File description:
## Makefile
##

NAME    = plazza
CXX     = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -iquote include
LDFLAGS  = -lpthread

SRCS =	src/main.cpp \
		src/core/Process.cpp \
		src/core/ThreadPool.cpp \
		src/ipc/Message.cpp \
		src/ipc/Channel.cpp \
		src/pizza/Pizza.cpp \
		src/kitchen/Ingredients.cpp \
		src/kitchen/Kitchen.cpp \
		src/reception/Parser.cpp \
		src/reception/Reception.cpp

all: $(NAME)

$(NAME): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(NAME) $(LDFLAGS)

clean:
	rm -f $(NAME)

fclean: clean

re: fclean all

.PHONY: all clean fclean re

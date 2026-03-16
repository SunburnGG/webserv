# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/16 14:21:41 by dkittaya          #+#    #+#              #
#    Updated: 2026/03/16 01:07:25 by dkittaya         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	webserv

CXX			=	c++

CXXFLAGS	=	-std=c++98 -Wall -Wextra -Werror -g3

CLEAN		=	rm -f

SRCS_PATH	=	srcs/

SRCS		=	$(SRCS_PATH)main.cpp					\
				$(SRCS_PATH)CGI/CGI.cpp					\
				$(SRCS_PATH)CGI/CGIdata.cpp				\
				$(SRCS_PATH)client/Client.cpp			\
				$(SRCS_PATH)Parsing/ConfigParser.cpp	\
				$(SRCS_PATH)Parsing/ConfigResolver.cpp	\
				$(SRCS_PATH)Parsing/LocationConfig.cpp	\
				$(SRCS_PATH)Parsing/ServerConfig.cpp	\
				$(SRCS_PATH)request/Request.cpp			\
				$(SRCS_PATH)response/Response.cpp		\
				$(SRCS_PATH)server/Server.cpp			\
				$(SRCS_PATH)errors/Errors.cpp			\

OBJS		=	$(SRCS:.cpp=.o)

all: $(NAME)

.cpp.o:
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "webserv compiled."

clean:
	@$(CLEAN) $(OBJS)
	@echo "cleaned obj."

fclean: clean
	@$(CLEAN) $(NAME)
	@echo "cleaned binary."

re: fclean all

.PHONY : all clean re
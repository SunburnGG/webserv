# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/16 14:21:41 by dkittaya          #+#    #+#              #
#    Updated: 2026/03/18 12:25:59 by mlaurent         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# NAME		=	webserv

# CXX			=	c++

# CXXFLAGS	=	-std=c++98 -Wall -Wextra -Werror -g3

# CLEAN		=	rm -f

# SRCS_PATH	=	srcs/

# SRCS		=	$(SRCS_PATH)main.cpp					\
# 				$(SRCS_PATH)CGI/CGI.cpp					\
# 				$(SRCS_PATH)CGI/CGIdata.cpp				\
# 				$(SRCS_PATH)client/Client.cpp			\
# 				$(SRCS_PATH)Parsing/ConfigParser.cpp	\
# 				$(SRCS_PATH)Parsing/ConfigResolver.cpp	\
# 				$(SRCS_PATH)Parsing/LocationConfig.cpp	\
# 				$(SRCS_PATH)Parsing/ServerConfig.cpp	\
# 				$(SRCS_PATH)request/Request.cpp			\
# 				$(SRCS_PATH)response/Response.cpp		\
# 				$(SRCS_PATH)server/Server.cpp			\
# 				$(SRCS_PATH)errors/Errors.cpp			\

# OBJS		=	$(SRCS:.cpp=.o)

# all: $(NAME)

# .cpp.o:
# 	@$(CXX) $(CXXFLAGS) -c $< -o $@

# $(NAME): $(OBJS)
# 	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
# 	@echo "webserv compiled."

# clean:
# 	@$(CLEAN) $(OBJS)
# 	@echo "cleaned obj."

# fclean: clean
# 	@$(CLEAN) $(NAME)
# 	@echo "cleaned binary."

# re: fclean all

# .PHONY : all clean re


NAME        = webserv

CXX         = c++
CXXFLAGS    = -std=c++98 -Wall -Wextra -Werror -g3

CLEAN       = rm -f

SRCS_PATH   = srcs/
OBJS_PATH   = objs/

SRCS        = $(SRCS_PATH)main.cpp                    \
              $(SRCS_PATH)CGI/CGI.cpp                \
              $(SRCS_PATH)CGI/CGIdata.cpp            \
              $(SRCS_PATH)client/Client.cpp          \
              $(SRCS_PATH)Parsing/ConfigParser.cpp   \
              $(SRCS_PATH)Parsing/ConfigResolver.cpp \
              $(SRCS_PATH)Parsing/LocationConfig.cpp \
              $(SRCS_PATH)Parsing/ServerConfig.cpp   \
              $(SRCS_PATH)request/Request.cpp        \
              $(SRCS_PATH)response/Response.cpp      \
              $(SRCS_PATH)server/Server.cpp          \
              $(SRCS_PATH)errors/Errors.cpp

OBJS        = $(SRCS:$(SRCS_PATH)%.cpp=$(OBJS_PATH)%.o)

DEPS        = $(OBJS:.o=.d)

all: $(NAME)

$(OBJS_PATH):
	@mkdir -p $(OBJS_PATH)


$(OBJS_PATH)%.o: $(SRCS_PATH)%.cpp | $(OBJS_PATH)
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@


$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "webserv compiled."

clean:
	@$(CLEAN) -r $(OBJS_PATH)
	@echo "cleaned obj."

fclean: clean
	@$(CLEAN) $(NAME)
	@echo "cleaned binary."

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
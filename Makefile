# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/09 21:10:27 by ctosun            #+#    #+#              #
#    Updated: 2026/12/09 23:23:38 by hayilmaz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = bsq
CC = cc 
CFLAGS = -Wall -Wextra -Werror
SRCS = main.c functions.c map.c parse_map.c print.c read.c solve_map.c validate_map.c 
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c bsq.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all	

.PHONY: all clean fclean re

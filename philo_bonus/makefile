# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/07/29 21:19:52 by minkyole          #+#    #+#              #
#    Updated: 2023/08/11 20:23:39 by minkyole         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = philo_bonus
SRCS = main_bonus.c philosophers_util_bonus.c philosophers_bonus.c philosophers_setting_bonus.c philo_process_util_bonus.c philo_process_util2_bonus.c monitor_bonus.c ft_lib.c ft_lib2.c fork.c
OBJS = $(SRCS:.c=.o)

.PHONY : clean fclean re all bonus

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -g $^ -o $@

clean:
	rm -f $(OBJS)

fclean:
	$(MAKE) clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

all: $(NAME)

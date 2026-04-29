NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
RM			= rm -f

SRCS		= main.c \
			  parse.c \
			  init.c \
			  time.c \
			  log.c \
			  routine.c \
			  monitor.c \
			  simulation.c \
			  utils.c \
			  cleanup.c

OBJS		= $(SRCS:.c=.o)

HEADER		= philo.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

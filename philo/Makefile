NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g
RM = rm -f

SRCDIR = .
OBJDIR = obj

SRCS = actions.c \
		check_args.c \
		cleanup.c \
		errors.c \
		init.c \
		main.c \
		monitoring.c \
		routine.c \
		utils.c 

OBJS = $(addprefix $(OBJDIR)/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) -r $(OBJDIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iminilibx-linux -O3 -g
LDFLAGS = -Lminilibx-linux -lmlx -lXext -lX11 -lm

SRCS = main.c parsing.c  raycasting.c free_all.c keypress.c init.c raycasting_draw.c

OBJS = $(SRCS:.c=.o)

NAME = cub3d

all: $(NAME)

$(NAME): $(OBJS)
	@make -C minilibx-linux
	@$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)
	@echo "cub3d compiled!"

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS)
	@make -C minilibx-linux clean
	@echo "Cleaned object files."

fclean: clean
	@rm -f $(NAME)
	@echo "Cleaned executable."

re: fclean all

# Phony targets
.PHONY: all clean fclean re
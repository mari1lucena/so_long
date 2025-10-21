NAME = so_long

SRC = main.c \
      get_next_line/get_next_line.c \
      get_next_line/get_next_line_utils.c

LIBFT_DIR = libft
MLX_DIR = minilibx-linux
GNL_DIR = get_next_line

LIBFT = $(LIBFT_DIR)/libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(GNL_DIR)

all: $(LIBFT) $(NAME)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm -o $(NAME)

clean:
	rm -f $(NAME)
	make -C $(LIBFT_DIR) clean

fclean: clean
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re


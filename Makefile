NAME = so_long

all: $(NAME)

$(NAME): main.c
	cc main.c -I minilibx-linux -L minilibx-linux -lX11 -lXext -l mlx_Linux -o $(NAME)

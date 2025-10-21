/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marilins <marilins@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 13:14:08 by mlucena-          #+#    #+#             */
/*   Updated: 2025/10/20 23:54:29 by marilins         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <mlx.h>

#include <stdlib.h>
#include <mlx.h>
#include <stdio.h>
#include "so_long.h"
#include "libft/libft.h"
#include "get_next_line/get_next_line.h"

# define WINDOW_WIDTH 900
# define WINDOW_HEIGHT 900
# define UP 119
# define DOWN 115
# define LEFT 97
# define RIGHT 100

# define TILE 64

//guarda mapa e logica do jogo
typedef struct s_game
{
    char    **map;
    int     width;
    int     height;
    int     player_x;
    int     player_y;
    int     collectibles;
    int     collected;
    int     moves;
}              t_game;

//guarda mlx e sprites
typedef struct	s_vars
{
	void	*mlx;
	void	*win;
    int     player_x;
    int     player_y;
    void    *player_image;
    void    *rock;
    void    *heart;
    void    *waves;
    void    *exit;
    t_game  game;
}				t_vars;

int	check_rectangular(t_game *game)
{
	int	y;
	size_t	first_line_len;

	if (game->height == 0 || game->width == 0)
		return (0);
	
	first_line_len = ft_strlen(game->map[0]);
	y = 1;
	while (y < game->height)
	{
		if (ft_strlen(game->map[y]) != first_line_len)
			return (0);
		y++;
	}
	return (1);
}

void	free_map(char **map)
{
	int i = 0;
	if (!map)
		return;
	while (map[i])
	{
		free(map[i]); // libera cada linha
		i++;
	}
	free(map); // libera o array principal
}

void	cleanup(t_vars *vars)
{
    if (!vars) return;
  
	if (vars->game.map)
		free_map(vars->game.map);
    if (vars->mlx)
    {
    	if (vars->player_image)
    		mlx_destroy_image(vars->mlx, vars->player_image);
    	if (vars->rock)
    		mlx_destroy_image(vars->mlx, vars->rock);
    	if (vars->heart)
    		mlx_destroy_image(vars->mlx, vars->heart);
    	if (vars->waves)
    		mlx_destroy_image(vars->mlx, vars->waves);
    	if (vars->exit)
    		mlx_destroy_image(vars->mlx, vars->exit);
    	if (vars->win)
    		mlx_destroy_window(vars->mlx, vars->win);
    	mlx_destroy_display(vars->mlx);
    	free(vars->mlx);
    }
}

int exit_game(t_vars *vars)
{
    if (vars)
    {
        cleanup(vars);
    }
    exit(0);
    return (0);
}

// Função para criar uma cópia do mapa (para não modificar o original)
char	**copy_map(t_game *game)
{
	char	**copy;
	int		y;

	copy = malloc(sizeof(char *) * (game->height + 1));
	if (!copy)
		return (NULL);
	y = 0;
	while (y < game->height)
	{
		copy[y] = ft_strdup(game->map[y]);
		if (!copy[y])
		{
			while (--y >= 0)
				free(copy[y]);
			free(copy);
			return (NULL);
		}
		y++;
	}
	copy[y] = NULL;
	return (copy);
}

// Flood fill recursivo
void	flood_fill(char **map, int x, int y, int width, int height)
{
	if (x < 0 || x >= width || y < 0 || y >= height)
		return;
	if (map[y][x] == '1' || map[y][x] == 'X')
		return;
	
	map[y][x] = 'X';
	flood_fill(map, x + 1, y, width, height);
	flood_fill(map, x - 1, y, width, height);
	flood_fill(map, x, y + 1, width, height);
	flood_fill(map, x, y - 1, width, height);
}

// Verifica se todos os coletáveis e saída são alcançáveis
int	check_flood_result(char **map, int width, int height)
{
	int	x;
	int	y;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (map[y][x] == 'C' || map[y][x] == 'E')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

int	find_player_position(t_game *game, int *x, int *y)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->height)
	{
		j = 0;
		while (j < game->width)
		{
			if (game->map[i][j] == 'P')
			{
				*x = j;
				*y = i;
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	check_valid_path(t_game *game)
{
	char	**map_copy;
	int		start_x;
	int		start_y;
	int		result;

	if (!find_player_position(game, &start_x, &start_y))
		return (0);
	map_copy = copy_map(game);
	if (!map_copy)
		return (0);
	flood_fill(map_copy, start_x, start_y, game->width, game->height);
	result = check_flood_result(map_copy, game->width, game->height);
	free_map(map_copy);
	return (result);
}

void    paint_map(char **arr, t_vars *vars)
{
    int x;
    int y;
    
    x = 0;
    y = 0;
    while(y < vars->game.height)
    {
        x = 0;
        while(x < vars->game.width)
        {
            if(arr[y][x] == '1')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->rock, x*TILE, y*TILE);
            else if(arr[y][x] == 'P')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->player_image, x*TILE, y*TILE);
            else if(arr[y][x] == '0')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->waves, x*TILE, y*TILE);
            else if(arr[y][x] == 'C')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->heart, x*TILE, y*TILE);
            else if(arr[y][x] == 'E')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->exit, x*TILE, y*TILE);
            x++;
        }
        y++;
    }
}

void    find_the_player(t_vars *vars)
{
    int y;
    int x;

    y = 0;
    while(y < vars->game.height)
    {
        x = 0;
        while(x < vars->game.width)
        {
            if(vars->game.map[y][x] == 'P')
            {
                vars->player_x = x;
                vars->player_y = y;
                return;
            }
            x++;
        }
        y++;
     }
}

int count_collectibles(t_game *game)
{
    int count;
    int y;
    int x;

    count = 0;
    y = 0;
    while(y < game->height)
    {
        x = 0;
        while(x < game->width)
        {
            if(game->map[y][x] == 'C')
                count++;
            x++;
        }
        y++;
    }
    return (count);
}

int check_valid_chars(t_game *game)
{
    int y;
    int x;
    char c;

    y = 0;
    while (y < game->height)
    {
        x = 0;
        while(x < game->width)
        {
            c = game->map[y][x];
            if (c != '0' && c != '1' && c != 'C' && c != 'E' && c != 'P')
                return (0);
            x++;
        }
        y++;
    }
    return (1);
}

int check_walls(t_game *game)
{
    int y;

    // Primeira e última linha (topo e fundo)
    y = 0;
    while (y < game->width)
    {
        if (game->map[0][y] != '1' || game->map[game->height - 1][y] != '1')
            return (0);
        y++;
    }

    // Primeira e última coluna (laterais)
    y = 0;
    while (y < game->height)
    {
        if (game->map[y][0] != '1' || game->map[y][game->width - 1] != '1')
            return (0);
        y++;
    }

    return (1);
}

int check_contents(t_game *game)
{
    int y;
    int x;
    int count_p;
    int count_e;
    int count_c;

    y = -1;
    count_p = 0;
    count_e = 0;
    count_c = 0;
    while(++y < game->height)
    {
        x = -1;
        while(++x < game->width)
        {
            if(game->map[y][x] == 'P')
                count_p++;
            else if(game->map[y][x] == 'E')
                count_e++;
            else if(game->map[y][x] == 'C')
                count_c++;
        }
    }
   return (count_p == 1 && count_e == 1 && count_c >= 1);
}

int validate_map(t_game *game)
{
    if(!check_valid_chars(game))
        return (printf("Erro: caracter inválido no mapa.\n"), 0);
    if (!check_rectangular(game))
        return (printf("Erro: mapa não é retangular.\n"), 0);
    if (!check_walls(game))
        return (printf("Erro: mapa não está cercado por paredes.\n"), 0);
    if (!check_contents(game))
        return (printf("Erro: mapa deve ter 1 P, 1 E e pelo menos 1 C.\n"), 0);
      if (!check_valid_path(game))
        return (printf("Erro: não há caminho válido no mapa.\n"), 0);
    return (1);
}

int	handle_exit(t_vars *vars, char tile)
{
	if (tile == 'E')
	{
		if (vars->game.collected == vars->game.collectibles)
		{
			printf("🎉 Você venceu com %d movimentos!\n", vars->game.moves);
			exit_game(vars);
		}
		else
		{
			printf("🚫 Ainda faltam %d coletáveis!\n", 
				vars->game.collectibles - vars->game.collected);
			return (1);
		}
	}
	return (0);
}

void	handle_move(t_vars *vars, int new_x, int new_y)
{
	char	tile;

	if (new_x < 0 || new_x >= vars->game.width || new_y < 0 || new_y >= vars->game.height
		|| vars->game.map[new_y][new_x] == '1')
		return;
	tile = vars->game.map[new_y][new_x];
	if (tile == 'C')
	{
		vars->game.collected++;
		vars->game.map[new_y][new_x] = '0';
	}
	if (handle_exit(vars, tile))
		return;
	vars->game.moves++;
	printf("Movimentos: %d\n", vars->game.moves);
	if (vars->game.map[vars->player_y][vars->player_x] != 'E')
		vars->game.map[vars->player_y][vars->player_x] = '0';
	vars->player_x = new_x;
	vars->player_y = new_y;
	vars->game.map[new_y][new_x] = 'P';
}

int key_hook(int keycode, t_vars *vars)
{
    int new_x = vars->player_x;
    int new_y = vars->player_y;

    if (keycode == UP)
        new_y--;
    else if (keycode == DOWN)
        new_y++;
    else if (keycode == LEFT)
        new_x--;
    else if (keycode == RIGHT)
        new_x++;
    else if (keycode == 65307) // ESC no Linux
		exit_game(vars);
    else
        return (0);

    handle_move(vars, new_x, new_y);

    mlx_clear_window(vars->mlx, vars->win);
    paint_map(vars->game.map, vars);
    return (0);
}




char    **map_add_line(char **map, char *line, int *count)
{
    char **tmp;
    int     i;

    tmp = malloc(sizeof(char *) * (*count + 2));
    if (!tmp)
        return (NULL);
    
    i = 0;
    while( i < *count)
    {
        tmp[i] = map[i];
        i++;
    }
    tmp[*count] = ft_strtrim(line, "\n");
    tmp[*count + 1] = NULL;
    (*count)++;
    free(line);
    free(map);
    return (tmp);
}

char	**read_map(const char *filename, int *height, int *width)
{
	int		fd;
	char	*line;
	char	**map;
	int		count;

	fd = open(filename, O_RDONLY);
	if (fd < 0 || !(line = get_next_line(fd)))
		return (NULL);
	*width = ft_strlen(line) - 1;
	map = malloc(sizeof(char *) * 2);
	if (!map)
		return (free(line), NULL);
	count = 0;
	map[count++] = ft_strtrim(line, "\n");
	map[count] = NULL;
	free(line);
	while ((line = get_next_line(fd)))
		map = map_add_line(map, line, &count);
	close(fd);
	*height = count;
	return (map);
}

int	init_game(t_vars *vars, char *filename)
{
	vars->game.map = read_map(filename, &vars->game.height, &vars->game.width);
	if (!vars->game.map || !validate_map(&vars->game))
		return (free_map(vars->game.map), 0);
	find_the_player(vars);
	vars->game.collectibles = count_collectibles(&vars->game);
	return (1);
}

int	init_mlx(t_vars *vars)
{
	vars->mlx = mlx_init();
	if (!vars->mlx)
		return (free_map(vars->game.map), 0);
	vars->win = mlx_new_window(vars->mlx, vars->game.width * TILE, 
		vars->game.height * TILE, "JESUS LOVE YOU!");
	if (!vars->win)
		return (cleanup(vars), 0);
	return (1);
}

int	load_textures(t_vars *vars)
{
	int	width;
	int	height;

	vars->player_image = mlx_xpm_file_to_image(vars->mlx, "sprites/jesus.xpm", &width, &height);
	vars->rock = mlx_xpm_file_to_image(vars->mlx, "sprites/rock.xpm", &width, &height);
	vars->heart = mlx_xpm_file_to_image(vars->mlx, "sprites/coracao.xpm", &width, &height);
	vars->waves = mlx_xpm_file_to_image(vars->mlx, "sprites/waves.xpm", &width, &height);
	vars->exit = mlx_xpm_file_to_image(vars->mlx, "sprites/exit.xpm", &width, &height);
	if (!vars->player_image || !vars->rock || !vars->heart || !vars->waves || !vars->exit)
		return (0);
	return (1);
}

void	start_game(t_vars *vars)
{
	mlx_key_hook(vars->win, key_hook, vars);
	mlx_hook(vars->win, 17, 0L, exit_game, vars);
	paint_map(vars->game.map, vars);
}

int	main(int argc, char **argv)
{
	t_vars	vars;

	ft_memset(&vars, 0, sizeof(t_vars));
	if (argc != 2)
		return (printf("Uso: %s <mapa.ber>\n", argv[0]), 1);
	if (!init_game(&vars, argv[1]))
		return (1);
    vars.game.moves = 0; 
	if (!init_mlx(&vars))
		return (cleanup(&vars), 1);
	if (!load_textures(&vars))
		return (printf("Erro: Texturas\n"), cleanup(&vars), 1);
	start_game(&vars);
	mlx_loop(vars.mlx);
	cleanup(&vars);
	return (0);
}


//int main(int argc, char **argv)
//{
   // t_vars  vars;
   // t_game  game;
    //char *relative_path = "sprites/jesus.xpm";
   // int img_width;
  //  int img_height;
//
    //ft_memset(&vars, 0, sizeof(t_vars));
    //ft_memset(&game, 0, sizeof(t_game));
    ///if (argc != 2)
      //  return(printf("Uso: %s <mapa.ber>\n", argv[0]), 1);
    //game.map = read_map(argv[1], &game.height, &game.width);
    //if (!game.map || !validate_map(&game))
    //{
       // free_map(game.map);
     //   return(printf("Erro: mapa inválido\n"), 1);
   // }
   // vars.game = game;
   /// find_the_player(&vars);
   // vars.game.collectibles = count_collectibles(&vars.game);
    //vars.mlx = mlx_init();
    //if (!vars.mlx)
    //{
       // free_map(game.map);
      //  return(printf("Erro: mlx_init falhou\n"), 1);
    //}
   // vars.win = mlx_new_window(vars.mlx, game.width * TILE, game.height * TILE, "JESUS LOVE YOU!");
    //if (!vars.win)
    //{
      //  cleanup(&vars);
     //   return(printf("Erro: não foi possível criar a janela\n"), 1);
   // }
   // vars.player_image = mlx_xpm_file_to_image(vars.mlx, relative_path, &img_width, &img_height);
  //  vars.rock = mlx_xpm_file_to_image(vars.mlx, "sprites/rock.xpm", &img_width, &img_height);
  //  vars.heart = mlx_xpm_file_to_image(vars.mlx, "sprites/coracao.xpm", &img_width, &img_height);
//    vars.waves = mlx_xpm_file_to_image(vars.mlx, "sprites/waves.xpm", &img_width, &img_height);
  //  vars.exit = mlx_xpm_file_to_image(vars.mlx, "sprites/exit.xpm", &img_width, &img_height);
//    if (!vars.player_image || !vars.rock || !vars.heart || !vars.waves || !vars.exit)
    //{
        //printf("Erro: Não foi possível carregar todas as imagens\n");
      //  cleanup(&vars);
    //    return (1);
  //  }
//    mlx_key_hook(vars.win, key_hook, &vars);
//    mlx_hook(vars.win, 17, 0L, exit_game, &vars); // fecha com X
//    paint_map(vars.game.map, &vars);
//    mlx_loop(vars.mlx);
//    cleanup(&vars);
//    return (0);
//}

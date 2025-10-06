/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlucena- <mlucena-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 13:14:08 by mlucena-          #+#    #+#             */
/*   Updated: 2025/10/06 15:53:32 by mlucena-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <mlx.h>

#include <stdlib.h>
#include <mlx.h>
#include <stdio.h>

# define WINDOW_WIDTH 600
# define WINDOW_HEIGHT 300
# define UP 65362
# define DOWN 65364
# define LEFT 65361
# define RIGHT 65363

# define TILE 16

typedef struct	s_vars {
	void	*mlx;
	void	*win;
    int     player_x;
    int     player_y;
    void    *player_image;
    void    *rock;
    void    *heart;
    void    *waves;
    char    **map;
}				t_vars;

typedef struct s_img
{
    /* data */
};

void    paint_map(char **arr, t_vars *vars)
{
    int x = 0;
    int y =0;
    
    while(arr[y])
    {
        x = 0;
        while(arr[y][x])
        {
            printf("(%d %d)", x, y);
            if(arr[y][x] == '1')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->rock, x*TILE, y*TILE);
            if(arr[y][x] == 'P')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->player_image, x*TILE, y*TILE);
            if(arr[y][x] == '0')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->waves, x*TILE, y*TILE);
            if(arr[y][x] == 'C')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->heart, x*TILE, y*TILE);
            if(arr[y][x] == 'E')
                mlx_put_image_to_window(vars->mlx, vars->win, vars->player_image, x*TILE, y*TILE);
            x++;
        }
        printf("\n");
        y++;
    }
}


void    find_the_player(t_vars vars)
{
    while(map[y])
    {
        x = 0;
        while(arr[y][x])
        {
            printf("(%d %d)", x, y);
            if(arr[y][x] == 'P')
            {
                
            }
            x++;
        }
        printf("\n");
        y++;
    }
}

int	key_hook(int keycode, t_vars *vars)
{    
    char *arr[] = 
    {
    "111111111", 
    "1P0000001", 
    "100000C01",
    "111111111",
    NULL
    };
    
    if(keycode == UP)
        vars->player_y -= 16;
    if(keycode == DOWN)
        vars->player_y += 16;
    if(keycode == LEFT)
        vars->player_x -= 16;
    if(keycode == RIGHT)
        vars->player_x += 16;
    mlx_clear_window(vars->mlx, vars->win);
    paint_map(arr, vars);
    
	return (0);
}




int main(void)
{
    t_vars  vars;
    char *relative_path = "sprites/jesus.xpm";
    int img_width;
    int img_height;
    




    vars.player_x = 250;
    vars.player_y = 199;
    vars.mlx = mlx_init();
    mlx_do_key_autorepeaton(vars.mlx);
    vars.win = mlx_new_window(vars.mlx, WINDOW_WIDTH, WINDOW_HEIGHT, "JESUS LOVE YOU!");
    vars.player_image = mlx_xpm_file_to_image(vars.mlx, relative_path, &img_width, &img_height);
    vars.rock = mlx_xpm_file_to_image(vars.mlx, "sprites/rock.xpm", &img_width, &img_height);
    vars.heart = mlx_xpm_file_to_image(vars.mlx, "sprites/coracao.xpm", &img_width, &img_height);
    vars.waves = mlx_xpm_file_to_image(vars.mlx, "sprites/waves.xpm", &img_width, &img_height);
    
    
    
    mlx_key_hook(vars.win, key_hook, &vars);
    mlx_loop(vars.mlx);
    mlx_destroy_window(vars.mlx, vars.win);
    mlx_destroy_display(vars.mlx);
    free(vars.mlx);
}




//le mapa de arquivo
//parsing
//jogar mapa em uma variavel
//realizar movimetos
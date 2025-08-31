/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/08/31 11:48:55 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	*load_xpm_image(t_game *game, char *path)
{
	t_teximg	teximg;
	int			*buffer;
	int			*src;
	int			i;
	int			j;

	init_texture(game, &teximg, path);
	buffer = ft_calloc(1, sizeof(*buffer) * teximg.width * teximg.height);
	if (!buffer)
		clean_exit(game);
	src = (int *)teximg.addr;
	i = 0;
	while (i < teximg.height)
	{
		j = 0;
		while (j < teximg.width)
		{
			buffer[i * teximg.width + j] = src[i * (teximg.line_len / 4) + j];
			j++;
		}
		i++;
	}
	game->teximg = teximg;
	mlx_destroy_image(game->mlx, teximg.img);
	return (buffer);
}

void init_player(t_game *game)
{
	game->teximg.img = mlx_new_image(game->mlx, WIN_X, WIN_Y);
	game->teximg.addr = mlx_get_data_addr(game->teximg.img, &game->teximg.bpp, &game->teximg.line_len, &game->teximg.endian);
	game->teximg.width = WIN_X;
	game->teximg.height = WIN_Y;
	game->player.x = (game->formap.x + 0.5) * TILE_SIZE;
	game->player.y = (game->formap.y + 0.5) * TILE_SIZE;
	game->player.move_dir = 0;
	game->player.turn = 0;
	if (game->formap.dir == 'N')
		game->player.rotate = 270 * (M_PI / 180);
	else if (game->formap.dir == 'S')
		game->player.rotate = 90 * (M_PI / 180);
	else if (game->formap.dir == 'W')
		game->player.rotate = 180 * (M_PI / 180);
	else if (game->formap.dir == 'E')
		game->player.rotate = 0 * (M_PI / 180);
}

int		init_game(t_game *game)
{
	int		i;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (PARSE_FAILURE);
	game->win = mlx_new_window(game->mlx, WIN_X, WIN_Y, "cub3d");
	if (!game->win)
		return (PARSE_FAILURE);
	game->fortex.texture = malloc(TEX_COUNT * sizeof(int *));
	game->fortex.height = malloc(TEX_COUNT * sizeof(int));
	game->fortex.width = malloc(TEX_COUNT * sizeof(int));
	if (!game->fortex.texture || !game->fortex.height || !game->fortex.width)
		clean_exit(game);
	i = 0;
	while (i < TEX_COUNT)
		game->fortex.texture[i++] = NULL;
	game->fortex.texture[0] = load_xpm_image(game, game->fortex.NO);
	game->fortex.height[0] = game->teximg.height;
	game->fortex.width[0] = game->teximg.width;
	game->fortex.texture[1] = load_xpm_image(game, game->fortex.SO);
	game->fortex.height[1] = game->teximg.height;
	game->fortex.width[1] = game->teximg.width;
	game->fortex.texture[2] = load_xpm_image(game, game->fortex.WE);
	game->fortex.height[2] = game->teximg.height;
	game->fortex.width[2] = game->teximg.width;
	game->fortex.texture[3] = load_xpm_image(game, game->fortex.EA);
	game->fortex.height[3] = game->teximg.height;
	game->fortex.width[3] = game->teximg.width;
	init_player(game);
	return (PARSE_SUCCESS);
}


void	my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
	char *dst;

	if (x < 0 || y < 0 || x >= WIN_X|| y >= WIN_Y)
		return ;
	dst = game->teximg.addr + (y * game->teximg.line_len + x * (game->teximg.bpp / 8));
	*(unsigned int *)dst = color;
}


int	keypress(int keycode, t_game *game)
{
	if (keycode == 53)
	{
		clean_exit(game);
		exit (0);
	}
	else if (keycode == 126 || keycode == 13)
		game->player.move_dir = 1;
	else if (keycode == 125 || keycode == 1)
		game->player.move_dir = -1;
	else if (keycode == 123)
		game->player.turn = -1;
	else if (keycode == 124)
		game->player.turn = 1;
	else if (keycode == 2)
		game->player.move_side = 1;
	else if (keycode == 0)
		game->player.move_side = -1;
	return (0);
}

int key_release(int keycode, t_game *game)
{
	if (keycode == 126 || keycode == 125 || keycode == 13 || keycode == 1)
		game->player.move_dir = 0;
	else if (keycode == 123 || keycode == 124)
		game->player.turn = 0;
	else if (keycode == 2 || keycode == 0)
		game->player.move_side = 0;
	return (0);
}


void draw_rect(t_game *game, int x, int y, int size, int color)
{
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            my_mlx_pixel_put(game, x + j, y + i, color);
}

int mouse_move(int x, int y, t_game *game)
{
    static int last_x = WIN_X / 2;
    int dx;

    // if (last_x == -1)
    //     last_x = x;

    dx = x - last_x;
    last_x = x;

    game->player.rotate += sensitivity * dx;

    if (game->player.rotate > 2 * M_PI)
        game->player.rotate = fmod(game->player.rotate, 2 * M_PI);
    else if (game->player.rotate < 0)
        game->player.rotate += 2 * M_PI;
	
    return (0);
}

void f(){system("leaks -q cub3D");}

void init_frame(t_teximg *img, t_game *game)
{
	img->frames[0] = mlx_xpm_file_to_image(game->mlx, "textures/1.xpm", &img->w[0], &img->h[0]);
	img->frames[1] = mlx_xpm_file_to_image(game->mlx, "textures/2.xpm", &img->w[1], &img->h[1]);
	img->current_frame = 0;
    img->frame_counter = 0;
}

int main(int ac, char **av)
{
	t_game  game;
	int		w;
	int		h;

	atexit(f);
	if (ac != 2)
		return (ft_putstr_fd(ussage_error, 2), 1);
	init_info(&game);
	if (parss(&game, av))
		return (1);
	if (init_game(&game) == PARSE_FAILURE)
		return (destroy_data(&game), 1);

	init_frame(&game.teximg, &game);	
	mlx_hook(game.win, 2, 1L<<0, keypress, &game);
	mlx_hook(game.win, 3, 1L<<1, key_release, &game);
	mlx_hook(game.win, 6, 1L<<6, mouse_move, &game);
	// mlx_mouse_hook(game.win, , &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_put_image_to_window(game.mlx, game.win, game.teximg.img, 0, 0);
	mlx_loop(game.mlx);
	destroy_data(&game);
	return (0);
}

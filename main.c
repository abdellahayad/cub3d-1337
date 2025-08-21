/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/08/21 10:03:38 by mohidbel         ###   ########.fr       */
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
		return (NULL);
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
	// mlx_put_image_to_window(game->mlx, game->win, teximg.img, 0, 0);
	mlx_destroy_image(game->mlx, teximg.img);
	return (buffer);
}

void init_player(t_game *game)
{
	game->player.x = (game->formap.x + 0.5) * TILE_SIZE;
	game->player.y = (game->formap.y + 0.5) * TILE_SIZE;
	game->player.move_dir = 0;
	game->player.turn = 0;
	if (game->formap.dir == 'N')
		game->player.rotate = 0 * (M_PI / 180);
	else if (game->formap.dir == 'S')
		game->player.rotate = 180 * (M_PI / 180);
	else if (game->formap.dir == 'W')
		game->player.rotate = 270 * (M_PI / 180);
	else if (game->formap.dir == 'E')
		game->player.rotate = 90 * (M_PI / 180);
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
	game->fortex.texture = malloc(TEX_COUNT * sizeof(*game->fortex.texture));
	if (!game->fortex.texture)
		return (PARSE_FAILURE);
	i = 0;
	while (i < TEX_COUNT)
		game->fortex.texture[i++] = NULL;

	game->fortex.texture[0] = load_xpm_image(game, game->fortex.NO);
	game->fortex.texture[1] = load_xpm_image(game, game->fortex.SO);
	game->fortex.texture[2] = load_xpm_image(game, game->fortex.WE);
	game->fortex.texture[3] = load_xpm_image(game, game->fortex.EA);
	// init screen texture 
	game->teximg.img = mlx_new_image(game->mlx, WIN_X, WIN_Y);
	game->teximg.addr = mlx_get_data_addr(game->teximg.img, &game->teximg.bpp, &game->teximg.line_len, &game->teximg.endian);
	game->teximg.width = WIN_X;
	game->teximg.height = WIN_Y;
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
		// destroy_data(game);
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


// void draw_rect(t_game *game, int x, int y, int size, int color)
// {
//     for (int i = 0; i < size; i++)
//         for (int j = 0; j < size; j++)
//             my_mlx_pixel_put(game, x + j, y + i, color);
// }

// void draw_minimap(t_game *game)
// {
//     int i, j;
//     int map_width = game->formap.WID;
//     int map_height = game->formap.HEI;

//     // Draw map tiles
//     for (j = 0; j < map_height; j++)
//     {
//         for (i = 0; i < map_width; i++)
//         {
//             int tile_x = MINIMAP_MARGIN + i * MINIMAP_TILE_SIZE;
//             int tile_y = MINIMAP_MARGIN + j * MINIMAP_TILE_SIZE;

//             if (game->formap.map[j][i] == '1') // wall
//                 draw_rect(game, tile_x, tile_y, MINIMAP_TILE_SIZE, 0xFFFFFF);  // white walls
//             else
//                 draw_rect(game, tile_x, tile_y, MINIMAP_TILE_SIZE, 0x222222);  // dark floor
//         }
//     }

//     // Draw player
//     int player_x = MINIMAP_MARGIN + (int)(game->player.x * MINIMAP_SCALE);
//     int player_y = MINIMAP_MARGIN + (int)(game->player.y * MINIMAP_SCALE);

//     draw_rect(game, player_x - MINIMAP_PLAYER_SIZE / 2, player_y - MINIMAP_PLAYER_SIZE / 2, MINIMAP_PLAYER_SIZE, 0xFF0000); // red player dot

//     // // Optional: draw player direction line
//     int line_length = 15;
//     int line_x = player_x + cos(game->player.rotate) * line_length;
//     int line_y = player_y + sin(game->player.rotate) * line_length;

//     int dx = line_x - player_x;
//     int dy = line_y - player_y;
//     int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
//     float x_inc = dx / (float)steps;
//     float y_inc = dy / (float)steps;
//     float x = player_x;
//     float y = player_y;

//     for (int k = 0; k < steps; k++)
//     {
//         my_mlx_pixel_put(game, (int)x, (int)y, 0xFF0000);
//         x += x_inc;
//         y += y_inc;
//     }
// }

int main(int ac, char **av)
{
	t_game  game;

	if (ac != 2)
		return (ft_putstr_fd(ussage_error, 2), 1);
	init_info(&game);
	if (parss(&game, av))
		return (1);
	if (init_game(&game) == PARSE_FAILURE)
		return (destroy_data(&game), 1);
	mlx_hook(game.win, 2, 1L<<0, keypress, &game);
	mlx_hook(game.win, 3, 1L<<1, key_release, &game);
	// add if i press x
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_put_image_to_window(game.mlx, game.win, game.teximg.img, 0, 0);
	mlx_loop(game.mlx);
	destroy_data(&game);
	return (0);
}

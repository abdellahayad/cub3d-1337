#include "../cub3d.h"

double normalize_angle(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle += 2 * M_PI;
	return (angle);
}

//for abdellah
void draw_wall_slice(t_game *game, int x, double ray_angle, t_ray *ray)
{
	int tex_id;

	if (ray->hit_vertical) 
	{
		if (ray->is_right)
			tex_id = 3; // WE texture
		else
			tex_id = 2; // EA texture
	} 
	else 
	{
		if (ray->is_down)
			tex_id = 0; // NO texture
		else
			tex_id = 1; // SO texture
	}


    int *texture = game->fortex.texture[tex_id];
    int tex_width = game->fortex.width[tex_id];
	int tex_height = game->fortex.height[tex_id];

    double tex_x;
	if (ray->hit_vertical)
	{
		double hit_pos = fmod(ray->hit_y * (tex_width / TILE_SIZE), tex_width);
		tex_x = hit_pos;
	}
	else 
	{
		double hit_pos = fmod(ray->hit_x * (tex_width / TILE_SIZE), tex_width);
		tex_x = hit_pos;
	}


    double step = (double)tex_height / ray->wall_height;
    double tex_y = (ray->wall_top_pixel - (WIN_Y / 2.0) + (ray->wall_height / 2)) * step;
	if (tex_y < 0)
		tex_y = 0;
	int y = 0;
    while ( y < WIN_Y)
    {
        if (y < ray->wall_top_pixel)
        {
            my_mlx_pixel_put(game, x, y, 0x91F3ED); // ceiling
        }
        else if (y <= ray->wall_bottom_pixel)
        {
            int tex_index = floor(tex_y) * tex_width + tex_x;
            int color = texture[tex_index];
            my_mlx_pixel_put(game, x, y, color);
            tex_y += step;
        }
        else
        {
            my_mlx_pixel_put(game, x, y, 0x8A9A5B); // floor
        }
		y++;
    }
}


void raycasting(t_game *game)
{
	double	ray_angle;
	t_ray	ray;
	int		x;

	x = 0;
	ray_angle = game->player.rotate - (FOV_ANGLE / 2);
	while (x < WIN_X)
	{
		ray = init_ray(game, ray_angle);
		// hna dir texture
		draw_wall_slice(game, x, ray_angle, &ray);
		// 
		ray_angle += FOV_ANGLE / WIN_X;
		ray_angle = normalize_angle(ray_angle);
		x++;
	}
}

int game_loop(t_game *game)
{
	update_player_pos(game);
	raycasting(game);
	// draw_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->teximg.img, 0, 0);
	mlx_string_put(game->mlx, game->win, WIN_X - 220, WIN_Y - (WIN_Y - 10), 0x000000, "== CUB3D CONTROLS ==");
	mlx_string_put(game->mlx, game->win, WIN_X - 200, WIN_Y - (WIN_Y - 30), 0x000000, "W: MOVE FORWARD");
	mlx_string_put(game->mlx, game->win, WIN_X - 200, WIN_Y - (WIN_Y - 50), 0x000000, "S: MOVE BACKWARD");
	mlx_string_put(game->mlx, game->win, WIN_X - 200, WIN_Y - (WIN_Y - 70), 0x000000, "A: MOVE LEFT");
	mlx_string_put(game->mlx, game->win, WIN_X - 200, WIN_Y - (WIN_Y - 90), 0x000000, "D: MOVE RIGHT");
	mlx_string_put(game->mlx, game->win, WIN_X - 200, WIN_Y - (WIN_Y - 110), 0x000000, ">: ROTATE RIGHT");
	mlx_string_put(game->mlx, game->win, WIN_X - 200, WIN_Y - (WIN_Y - 130), 0x000000, "<: ROTATE RIGHT");
	return (0);
}


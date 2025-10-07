/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_draw.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 20:09:43 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/06 23:20:46 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	select_s_e(t_map *map)
{
	map->d3D->h_line = 0;
	if (map->ray->distance > 0)
		map->d3D->h_line = (map->d3D->const_op / map->ray->distance);
	map->d3D->start_w = (map->d3D->sc_h / 2) - (map->d3D->h_line / 2);
	map->d3D->end_w = (map->d3D->sc_h / 2) + (map->d3D->h_line / 2);
	if (map->d3D->start_w < 0)
		map->d3D->start_w = 0;
	if (map->d3D->end_w > map->d3D->sc_h)
		map->d3D->end_w = map->d3D->sc_h - 1;
}

int	rgb_to_int(int r, int g, int b)
{
	return ((r << 16) | (g << 8) | b);
}

void	apply_colors_textures(t_map *map, int x, double tmp_angle)
{
	int	y;

	y = 0;
	select_s_e(map);
	draw_sky(map, &y, x);
	draw_wall(map, &y, x, tmp_angle);
	draw_floor(map, &y, x);
}

int	strat_3d(t_map *map)
{
	double	angle_inc;
	double	tmp_angle;
	int		x;

	angle_inc = map->d3D->fov / map->d3D->sc_w;
	tmp_angle = map->player->angle - (map->d3D->fov / 2);
	x = 0;
	handle_moves(map);
	handle_rotate(map);
	while (x < map->d3D->sc_w)
	{
		normalize_angle(&tmp_angle);
		map->ray = find_distance(map, tmp_angle);
		map->ray->distance *= cos(tmp_angle - map->player->angle);
		apply_colors_textures(map, x, tmp_angle);
		tmp_angle += angle_inc;
		free(map->ray);
		x++;
	}
	draw_minimap(map);//minimap
	mlx_put_image_to_window(map->mlx, map->window, map->img, 0, 0);
	return (0);
}

void	start_game(t_map *map, t_cub *cub)
{
	initialize_data_structs(map, cub);
	map->mlx = mlx_init();
	map->window = mlx_new_window(map->mlx, 1920, 1080, "Cub 3d");
	map->img = mlx_new_image(map->mlx, 1920, 1080);
	map->addr = mlx_get_data_addr(map->img, &(map->bpp), &(map->len_line),
			&(map->endian));
	load_images(map);
	mlx_hook(map->window, 2, KeyPressMask, handler_keys_1, map);
	mlx_hook(map->window, 3, KeyReleaseMask, handler_keys_2, map);
	mlx_hook(map->window, 17, 0, finish, map);
	mlx_loop_hook(map->mlx, strat_3d, map);
	mlx_loop(map->mlx);
}

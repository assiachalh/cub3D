/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: memahamo <memahamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:56:21 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/05 15:00:08 by memahamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_down(double angle)
{
	if (angle >= 0 && angle <= M_PI)
		return (1);
	else
		return (0);
}

int	is_left(double angle)
{
	if (angle >= (M_PI / 2) && angle <= ((3 * M_PI) / 2))
		return (1);
	else
		return (0);
}

void	normalize_angle(double *angle)
{
	*angle = fmod(*angle, 2 * M_PI);
	if (*angle < 0)
		*angle += (2 * M_PI);
}

int	inside_map(t_map *map, double x, double y)
{
	int	check_x;
	int	check_y;

	check_x = (int)x / TILE;
	check_y = (int)y / TILE;
	if (check_x < 0 || check_y < 0 || check_x >= map->player->w
		|| check_y >= map->player->h)
		return (0);
	return (1);
}

int	finish(t_map *map)
{
    int i;

    i = 0;
    while(map->map2d[i])
	{
		free(map->map2d[i++]);
	}
	free(map->n->path);
	free(map->s->path);
	free(map->e->path);
	free(map->w->path);
	free(map->player);
	free(map->d3D);
	free(map->key);
	mlx_destroy_window(map->mlx, map->window);
	mlx_destroy_display(map->mlx);
	exit(0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_algo.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:55:30 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/07 00:13:53 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	added_steps(t_map *map, t_rays *rays)
{
	double	x;
	double	y;
	int		t_x;
	int		t_y;

	x = rays->x;
	y = rays->y;
	if (rays->step_y < 0)
		y -= EPS;
	if (rays->step_x < 0)
		x -= EPS;
	rays->is_door = 0;
	while (inside_map(map, x, y))
	{
		t_x = (int)(x / TILE);
		t_y = (int)(y / TILE);
		if (t_y < 0 || t_x < 0 || t_y >= map->player->h
			|| t_x >= (int)ft_strlen(map->map2d[t_y]))
			break ;
		if (map->map2d[t_y][t_x] == 'D')
		{
			rays->is_door = 1; //part bonus
			break ;
		}
		if (map->map2d[t_y][t_x] == '1')
			break ;
		x += rays->step_x;
		y += rays->step_y;
	}
	rays->x = x;
	rays->y = y;
}

void	horizontal_rays(t_map *map, t_rays *ray, double angle)
{
	ray->c = 'h';
	if (fabs(sin(angle)) <= 0.0001)
	{
		ray->distance = INFINITY;
		return ;
	}
	ray->y = floor(map->player->y_r / TILE) * TILE;
	if (is_down(angle))
		ray->y += TILE;
	else
		ray->y -= EPS;
	ray->x = map->player->x_r + ((ray->y - map->player->y_r) / tan(angle));
	ray->step_y = TILE;
	if (!is_down(angle))
		ray->step_y *= -1;
	ray->step_x = TILE / tan(angle);
	if (is_left(angle) && ray->step_x > 0)
		ray->step_x *= -1;
	if (!is_left(angle) && ray->step_x < 0)
		ray->step_x *= -1;
	added_steps(map, ray);
}

void	vertical_rays(t_map *map, t_rays *ray, double angle)
{
	ray->c = 'v';
	if (fabs(cos(angle)) <= 0.0001)
	{
		ray->distance = INFINITY;
		return ;
	}
	ray->x = floor(map->player->x_r / TILE) * TILE;
	if (!is_left(angle))
		ray->x += TILE;
	else
		ray->x -= EPS;
	ray->y = map->player->y_r + ((ray->x - map->player->x_r) * tan(angle));
	ray->step_x = TILE;
	if (is_left(angle))
		ray->step_x *= -1;
	ray->step_y = TILE * tan(angle);
	if (!is_down(angle) && ray->step_y > 0)
		ray->step_y *= -1;
	if (is_down(angle) && ray->step_y < 0)
		ray->step_y *= -1;
	added_steps(map, ray);
}

t_rays	*compare_distance(t_map *map, t_rays *ray1, t_rays *ray2)
{
	double	d1;
	double	d2;

	if (ray1->distance == INFINITY)
		d1 = INFINITY;
	else
		d1 = (sqrt(pow(ray1->x - map->player->x_r, 2) + pow(ray1->y
						- map->player->y_r, 2)));
	if (ray2->distance == INFINITY)
		d2 = INFINITY;
	else
		d2 = (sqrt(pow(ray2->x - map->player->x_r, 2) + pow(ray2->y
						- map->player->y_r, 2)));
	if (d1 < d2)
	{
		ray1->distance = d1;
		free(ray2);
		return (ray1);
	}
	else
	{
		ray2->distance = d2;
		free(ray1);
		return (ray2);
	}
}

t_rays	*find_distance(t_map *map, double angle)
{
	t_rays	*ray1;
	t_rays	*ray2;

	ray1 = malloc(sizeof(t_rays));
	ray2 = malloc(sizeof(t_rays));
	if (!ray1 || !ray2)
		exit(1);
	ray1->distance = 0;
	ray2->distance = 0;
	vertical_rays(map, ray1, angle);
	horizontal_rays(map, ray2, angle);
	return (compare_distance(map, ray1, ray2));
}

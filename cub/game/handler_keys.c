/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_keys.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:42:24 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/07 03:13:32 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

#define COLL_MARGIN 30.0
// add update in walls for bonus
int	walls_check(t_map *map)
{
	double	nx;
	double	ny;

	nx = map->key->n_x;
	ny = map->key->n_y;
	if (!inside_map(map, nx, ny))
		return (1);
	if (map->map2d[(int)(map->player->y_r / TILE)][(int)((nx + COLL_MARGIN)
			/ TILE)] != '1'
		&& map->map2d[(int)(map->player->y_r / TILE)][(int)((nx - COLL_MARGIN)
			/ TILE)] != '1')
		map->player->x_r = nx;
	if (map->map2d[(int)((ny + COLL_MARGIN) / TILE)][(int)(map->player->x_r
			/ TILE)] != '1'
		&& map->map2d[(int)((ny - COLL_MARGIN) / TILE)][(int)(map->player->x_r
			/ TILE)] != '1')
		map->player->y_r = ny;
	return (0);
}


int	handler_keys_1(int keycode, t_map *map)
{
	if (keycode == XK_Escape)
		finish(map);
	else if (keycode == left_key)
		map->key->left = 1;
	else if (keycode == right_key)
		map->key->right = 1;
	else if (keycode == W_KEY)
		map->key->w = 1;
	else if (keycode == S_KEY)
		map->key->s = 1;
	else if (keycode == A_KEY)
		map->key->a = 1;
	else if (keycode == D_KEY)
		map->key->d = 1;
	else if (keycode == XK_E) // part bonus
		toggle_door(map);
	return (0);
}

int	handler_keys_2(int keycode, t_map *map)
{
	if (keycode == left_key)
		map->key->left = 0;
	else if (keycode == right_key)
		map->key->right = 0;
	else if (keycode == W_KEY)
		map->key->w = 0;
	else if (keycode == S_KEY)
		map->key->s = 0;
	else if (keycode == A_KEY)
		map->key->a = 0;
	else if (keycode == D_KEY)
		map->key->d = 0;
	return (0);
}

void	handle_rotate(t_map *map)
{
	if (map->key->left == 1)
		map->player->angle -= speed_rot;
	else if (map->key->right == 1)
		map->player->angle += speed_rot;
	else
		return ;
	// normalize_angle(&map->player->angle);
}

void	handle_moves(t_map *map)
{
	map->key->n_x = map->player->x_r;
	map->key->n_y = map->player->y_r;
	if (map->key->w == 1)
	{
		map->key->n_x += (cos(map->player->angle) * speed);
		map->key->n_y += (sin(map->player->angle) * speed);
	}
	else if (map->key->s == 1)
	{
		map->key->n_x -= (cos(map->player->angle) * speed);
		map->key->n_y -= (sin(map->player->angle) * speed);
	}
	else if (map->key->a == 1)
	{
		map->key->n_x += (cos(map->player->angle - (M_PI / 2)) * speed);
		map->key->n_y += (sin(map->player->angle - (M_PI / 2)) * speed);
	}
	else if (map->key->d == 1)
	{
		map->key->n_x += (cos(map->player->angle + (M_PI / 2)) * speed);
		map->key->n_y += (sin(map->player->angle + (M_PI / 2)) * speed);
	}
	else
		return ;
	walls_check(map);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:21:04 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/07 00:53:44 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (1);
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

void	initialize_cub(t_cub *cub)
{
	ft_memset(cub, 0, sizeof(t_cub));
	cub->floor_r = -1;
	cub->floor_g = -1;
	cub->floor_b = -1;
	cub->ceiling_r = -1;
	cub->ceiling_g = -1;
	cub->ceiling_b = -1;
	cub->player_x = -1;
	cub->player_y = -1;
}

void	check_colors_textures(t_cub *cub)
{
	if (!cub->found_north)
		error_exit("missing North texture");
	if (!cub->found_south)
		error_exit("missing South texture");
	if (!cub->found_east)
		error_exit("missing East texture");
	if (!cub->found_west)
		error_exit("missing West texture");
	if (!cub->found_floor)
		error_exit("missing floor color");
	if (!cub->found_ceiling)
		error_exit("missing ceiling color");
	if (!cub->found_door)
		error_exit("missing door texture");
}

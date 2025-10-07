/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:20:23 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/06 21:18:30 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_valid_map_char(char c)
{
	if (c == '0' || c == '1' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == ' ' || c == 'D')
		return (1);
	return (0);
}

static void	get_adjacent_chars(t_cub *cub, int i, int j, char *adjacent)
{
	if (j < (int)ft_strlen(cub->map[i - 1]))
		adjacent[0] = cub->map[i - 1][j];
	else
		adjacent[0] = ' ';
	if (j < (int)ft_strlen(cub->map[i + 1]))
		adjacent[1] = cub->map[i + 1][j];
	else
		adjacent[1] = ' ';
	if (j - 1 >= 0 && j - 1 < (int)ft_strlen(cub->map[i]))
		adjacent[2] = cub->map[i][j - 1];
	else
		adjacent[2] = ' ';
	if (j + 1 < (int)ft_strlen(cub->map[i]))
		adjacent[3] = cub->map[i][j + 1];
	else
		adjacent[3] = ' ';
}

void	check_position(t_cub *cub, int i, int j)
{
	char	c;
	char	adjacent[4];

	if (j < (int)ft_strlen(cub->map[i]))
		c = cub->map[i][j];
	else
		c = ' ';
	if (!is_valid_map_char(c))
		error_exit("Error: invalid char in map");
	if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		if (i == 0 || i == cub->map_height - 1
			|| j == 0 || j == cub->map_width - 1)
			error_exit("Error: map not closed by walls");
		get_adjacent_chars(cub, i, j, adjacent);
		if (adjacent[0] == ' ' || adjacent[1] == ' ' || \
			adjacent[2] == ' ' || adjacent[3] == ' ')
			error_exit("Error: space near 0 or player");
	}
}

void	check_map_closed(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < cub->map_height)
	{
		j = 0;
		while (j < cub->map_width)
		{
			check_position(cub, i, j);
			j++;
		}
		i++;
	}
}

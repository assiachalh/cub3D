/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_validate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:30:46 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/02 15:30:48 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_valid_map_char(char c)
{
	if (c == '0' || c == '1' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == ' ')
		return (1);
	return (0);
}

static int	count_and_set_player(t_cub *cub)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == 'N' || cub->map[i][j] == 'S'
				|| cub->map[i][j] == 'E' || cub->map[i][j] == 'W')
			{
				count++;
				cub->player_x = j;
				cub->player_y = i;
				cub->player_dir = cub->map[i][j];
			}
			j++;
		}
		i++;
	}
	return (count);
}

void	find_player_position(t_cub *cub)
{
	int	count;

	count = count_and_set_player(cub);
	if (count == 0)
		error_exit("Error: no player in map");
	if (count > 1)
		error_exit("Error: multiple players in map");
}

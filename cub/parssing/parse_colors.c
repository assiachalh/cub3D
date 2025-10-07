/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:20:10 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/02 15:57:00 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	validate_rgb(int r, int g, int b)
{
	return (r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255);
}

void	validate_rgb_parts(char **rgb_parts)
{
	int	i;

	i = -1;
	while (++i < 3)
	{
		if (!*rgb_parts[i] || has_spaces(rgb_parts[i])
			|| !ft_isdigit(rgb_parts[i]))
		{
			free_split(rgb_parts);
			error_exit("Invalid RGB values");
		}
	}
}

static char	**process_color_string(char *color_str)
{
	char	**rgb_parts;

	if (has_extra_content(color_str) || count_commas(color_str) != 2)
	{
		free(color_str);
		error_exit("Invalid color format RGB");
	}
	rgb_parts = ft_split(color_str, ',');
	free(color_str);
	if (!rgb_parts || !rgb_parts[0] || !rgb_parts[1] || !rgb_parts[2]
		|| rgb_parts[3])
		error_exit("Invalid color format RGB");
	validate_rgb_parts(rgb_parts);
	return (rgb_parts);
}

static void	assign_colors(t_cub *cub, char **rgb_parts, char id)
{
	int	r;
	int	g;
	int	b;

	r = ft_atoi(rgb_parts[0]);
	g = ft_atoi(rgb_parts[1]);
	b = ft_atoi(rgb_parts[2]);
	free_split(rgb_parts);
	if (!validate_rgb(r, g, b))
		error_exit("Invalid RGB values");
	if (id == 'F')
	{
		cub->floor_r = r;
		cub->floor_g = g;
		cub->floor_b = b;
		cub->found_floor = 1;
	}
	else
	{
		cub->ceiling_r = r;
		cub->ceiling_g = g;
		cub->ceiling_b = b;
		cub->found_ceiling = 1;
	}
}

int	parse_colors(t_cub *cub, char *line)
{
	char	id;
	char	*trim_line;
	char	*color_str;
	char	**rgb_parts;

	if (!line || !*line)
		error_exit("Invalid color line (empty)");
	trim_line = ft_strtrim(line, " \n\t");
	if (!trim_line || !*trim_line)
		error_exit("Invalid color line (empty)");
	id = trim_line[0];
	if ((id != 'F' && id != 'C') || (trim_line[1] != ' '
			&& trim_line[1] != '\t'))
		error_exit("Invalid or duplicate color");
	if ((id == 'F' && cub->found_floor) || (id == 'C' && cub->found_ceiling))
		error_exit("Invalid or duplicate color");
	color_str = ft_strtrim(trim_line + 1, " \t");
	free(trim_line);
	if (!color_str || !*color_str)
		error_exit("Invalid color line (empty)");
	rgb_parts = process_color_string(color_str);
	assign_colors(cub, rgb_parts, id);
	return (1);
}

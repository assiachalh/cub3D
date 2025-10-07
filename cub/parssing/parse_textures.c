/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:20:34 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/07 00:40:20 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	check_path(char *path)
{
	int	fd;

	if (!path || ft_strlen(path) == 0)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	close(fd);
	return (1);
}

static int	content(char *path)
{
	char	*check;

	check = path;
	while (*check && *check != ' ' && *check != '\t')
		check++;
	if (*check)
	{
		while (*check && (*check == ' ' || *check == '\t'))
			check++;
		if (*check)
			return (1);
	}
	return (0);
}

static int	assign_texture(char **target, int *found, char *trim_line,
		int offset)
{
	char	*path;

	if (*found)
	{
		free(trim_line);
		error_exit("Duplicate texture");
	}
	path = ft_strtrim(trim_line + offset, " \n\t");
	if (!path || ft_strlen(path) == 0)
	{
		free(trim_line);
		if (path)
			free(path);
		error_exit("Invalid texture format - missing path");
	}
	if (content(path) || ft_strncmp(path, "./", 2) != 0 || !check_path(path))
	{
		free(trim_line);
		free(path);
		error_exit("Invalid texture path");
	}
	free(trim_line);
	*target = path;
	*found = 1;
	return (1);
}

int	parse_texture(t_cub *cub, char *line)
{
	char	*trim_line;

	if (!line)
		return (0);
	trim_line = ft_strtrim(line, " \n\t");
	if (!trim_line || ft_strlen(trim_line) < 3)
	{
		if (trim_line)
			free(trim_line);
		return (0);
	}
	if (ft_strncmp(trim_line, "NO ", 3) == 0)
		return (assign_texture(&cub->tex_north, &cub->found_north, trim_line,
				3));
	else if (ft_strncmp(trim_line, "SO ", 3) == 0)
		return (assign_texture(&cub->tex_south, &cub->found_south, trim_line,
				3));
	else if (ft_strncmp(trim_line, "WE ", 3) == 0)
		return (assign_texture(&cub->tex_west, &cub->found_west, trim_line, 3));
	else if (ft_strncmp(trim_line, "EA ", 3) == 0)
		return (assign_texture(&cub->tex_east, &cub->found_east, trim_line, 3));
	else if (!ft_strncmp(trim_line, "DO ", 3))
		return (assign_texture(&cub->tex_door, &cub->found_door, trim_line, 3)); //bonus
	free(trim_line);
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:20:42 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/07 01:22:11 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	error_exit(char *msg)
{
	printf("Error\n");
	if (msg)
		printf("%s\n", msg);
	exit(1);
}

int	check_extension_cub(char *filename)
{
	int	len;

	if (!filename)
		return (0);
	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	return (ft_strncmp(filename + len - 4, ".cub", 4) == 0);
}

int	check_and_open_file(int argc, char **argv)
{
	int	fd;

	if (argc != 2)
		error_exit("usage: ./cub3D map.cub");
	if (!check_extension_cub(argv[1]))
		error_exit("file must have .cub extension");
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		error_exit("not open file");
	return (fd);
}

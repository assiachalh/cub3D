/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: memahamo <memahamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 18:55:50 by memahamo          #+#    #+#             */
/*   Updated: 2025/03/14 16:31:34 by memahamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*to_read(int fd, char *buffer)
{
	char	*firstread;
	char	*tmp;
	ssize_t	nbread;

	nbread = 0;
	firstread = malloc(BUFFER_SIZE + 1);
	if (firstread == NULL)
	{
		return (NULL);
	}
	while (!ft_strchr(buffer, '\n'))
	{
		nbread = read(fd, firstread, BUFFER_SIZE);
		if (nbread <= 0)
			break ;
		firstread[nbread] = '\0';
		tmp = buffer;
		buffer = ft_strjoin(buffer, firstread);
		free(tmp);
	}
	free(firstread);
	return (buffer);
}

char	*making_line(char *buffer)
{
	char	*line;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (buffer[i] != '\n' && buffer[i])
		i++;
	if (buffer[i] == '\n')
	{
		i++;
	}
	line = malloc(i + 1);
	if (line == NULL)
		return (NULL);
	while (j < i && buffer[j] != '\n')
	{
		line[j] = buffer[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

char	*remove_precedent(char *buffer)
{
	char	*new_buffer;
	int		i;

	i = 0;
	new_buffer = NULL;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\0' || (buffer[i] == '\n' && buffer[i + 1] == '\0'))
	{
		free(buffer);
		buffer = NULL;
		return (NULL);
	}
	new_buffer = ft_strdup(buffer + i + 1);
	free(buffer);
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*str;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	buffer = to_read(fd, buffer);
	if (buffer == NULL)
		return (buffer);
	str = making_line(buffer);
	if (str == NULL)
		return (str);
	buffer = remove_precedent(buffer);
	return (str);
}

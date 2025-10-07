/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: memahamo <memahamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/02 02:34:32 by memahamo          #+#    #+#             */
/*   Updated: 2024/12/07 20:50:51 by memahamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*to_read(int fd, char *buffer)
{
	char	*firstread;
	char	*tmp;
	ssize_t	nbread;

	nbread = 0;
	firstread = malloc(BUFFER_SIZE + 1);
	if (firstread == NULL)
		return (NULL);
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
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
	{
		i++;
	}
	line = malloc(i + 1);
	if (line == NULL)
		return (NULL);
	while (j < i)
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
	size_t	i;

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
	static char	*buffer[1024];
	char		*str;

	if (BUFFER_SIZE <= 0 || fd < 0 || fd > 1024)
		return (NULL);
	buffer[fd] = to_read(fd, buffer[fd]);
	if (buffer[fd] == NULL)
		return (buffer[fd]);
	str = making_line(buffer[fd]);
	if (str == NULL)
		return (str);
	buffer[fd] = remove_precedent(buffer[fd]);
	return (str);
}

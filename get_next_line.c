/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selborji <selborji@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 01:05:16 by selborji          #+#    #+#             */
/*   Updated: 2025/12/18 00:59:24 by selborji         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char	*s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

static char	*ft_get_line(int fd, char *buffer)
{
	ssize_t	readed_bytes;
	char	*buff;
	char	*tmp;

	readed_bytes = 1;
	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!buff)
		return (free(buffer), NULL);
	while ((!ft_strchr(buffer, '\n') || !buffer) && readed_bytes > 0)
	{
		readed_bytes = read(fd, buff, BUFFER_SIZE);
		if (readed_bytes == -1)
			return (free(buff), free(buffer), NULL);
		if (readed_bytes == 0)
			return (free(buff), buffer);
		buff[readed_bytes] = '\0';
		tmp = ft_strjoin(buffer, buff);
		if (!tmp)
			return (free(buff), free (buffer), NULL);
		free(buffer);
		buffer = tmp;
	}
	free(buff);
	return (buffer);
}

static char	*ft_get_next_line(char *buffer)
{
	size_t		i;

	i = 0;
	if (!buffer || !buffer[0])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
		return (ft_substr(buffer, 0, i + 1));
	return (ft_substr(buffer, 0, i));
}

static char	*ft_get_new_line(char *buffer)
{
	size_t	i;
	char	*str;

	i = 0;
	if (!buffer)
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free(buffer);
		return (NULL);
	}
	str = ft_substr(buffer, i + 1, ft_strlen(buffer) - (i + 1));
	free(buffer);
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!buffer)
		buffer = ft_strdup("");
	buffer = ft_get_line(fd, buffer);
	if (!buffer)
		return (NULL);
	line = ft_get_next_line(buffer);
	buffer = ft_get_new_line(buffer);
	return (line);
}

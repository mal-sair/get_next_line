/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 20:03:35 by mal-sair          #+#    #+#             */
/*   Updated: 2025/09/12 12:58:14 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_extract_line(char *buffer, int *pos)
{
	char	*line;
	int		i;
	int		line_len;

	if (!buffer[*pos])
		return (NULL);
	line_len = 0;
	while (buffer[*pos + line_len] && buffer[*pos + line_len] != '\n')
		line_len++;
	if (buffer[*pos + line_len] == '\n')
		line_len++;
	line = malloc(sizeof(char) * (line_len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < line_len)
	{
		line[i] = buffer[*pos + i];
		i++;
	}
	line[i] = '\0';
	*pos += line_len;
	return (line);
}

static void	ft_shift_buffer(char *buffer, int *pos, int *size)
{
	int	i;

	i = 0;
	while (*pos + i < *size)
	{
		buffer[i] = buffer[*pos + i];
		i++;
	}
	*size = i;
	*pos = 0;
	buffer[*size] = '\0';
}

static int	ft_find_newline(char *buffer, int pos, int size)
{
	while (pos < size)
	{
		if (buffer[pos] == '\n')
			return (1);
		pos++;
	}
	return (0);
}

static int	ft_read_to_buffer(int fd, char *buffer, int *size)
{
	int	bytes_read;
	int	read_size;

	if (*size >= STATIC_BUFFER_SIZE - 1)
		return (0);
	read_size = BUFFER_SIZE;
	if (*size + read_size >= STATIC_BUFFER_SIZE)
		read_size = STATIC_BUFFER_SIZE - *size - 1;
	bytes_read = read(fd, buffer + *size, read_size);
	if (bytes_read <= 0)
		return (bytes_read);
	*size += bytes_read;
	buffer[*size] = '\0';
	return (bytes_read);
}

char	*get_next_line(int fd)
{
	static char	g_buffer[STATIC_BUFFER_SIZE];
	static int	g_buffer_pos;
	static int	g_buffer_size;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (!ft_find_newline(g_buffer, g_buffer_pos, g_buffer_size))
	{
		if (g_buffer_pos > 0)
			ft_shift_buffer(g_buffer, &g_buffer_pos, &g_buffer_size);
		if (ft_read_to_buffer(fd, g_buffer, &g_buffer_size) <= 0)
			break ;
	}
	if (g_buffer_pos >= g_buffer_size && g_buffer_size == 0)
		return (NULL);
	line = ft_extract_line(g_buffer, &g_buffer_pos);
	return (line);
}

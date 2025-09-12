/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 12:00:00 by mal-sair          #+#    #+#             */
/*   Updated: 2025/09/12 12:58:11 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_extract_line(t_fd_buffer *fd_buf)
{
	char	*line;
	int		i;
	int		line_len;

	if (!fd_buf->buffer[fd_buf->position])
		return (NULL);
	line_len = 0;
	while (fd_buf->buffer[fd_buf->position + line_len]
		&& fd_buf->buffer[fd_buf->position + line_len] != '\n')
		line_len++;
	if (fd_buf->buffer[fd_buf->position + line_len] == '\n')
		line_len++;
	line = malloc(sizeof(char) * (line_len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < line_len)
	{
		line[i] = fd_buf->buffer[fd_buf->position + i];
		i++;
	}
	line[i] = '\0';
	fd_buf->position += line_len;
	return (line);
}

static void	ft_shift_buffer(t_fd_buffer *fd_buf)
{
	int	i;

	i = 0;
	while (fd_buf->position + i < fd_buf->size)
	{
		fd_buf->buffer[i] = fd_buf->buffer[fd_buf->position + i];
		i++;
	}
	fd_buf->size = i;
	fd_buf->position = 0;
	fd_buf->buffer[fd_buf->size] = '\0';
}

static int	ft_find_newline(t_fd_buffer *fd_buf)
{
	int	pos;

	pos = fd_buf->position;
	while (pos < fd_buf->size)
	{
		if (fd_buf->buffer[pos] == '\n')
			return (1);
		pos++;
	}
	return (0);
}

static int	ft_read_to_buffer(int fd, t_fd_buffer *fd_buf)
{
	int	bytes_read;
	int	read_size;

	if (fd_buf->size >= STATIC_BUFFER_SIZE - 1)
		return (0);
	read_size = BUFFER_SIZE;
	if (fd_buf->size + read_size >= STATIC_BUFFER_SIZE)
		read_size = STATIC_BUFFER_SIZE - fd_buf->size - 1;
	bytes_read = read(fd, fd_buf->buffer + fd_buf->size, read_size);
	if (bytes_read <= 0)
		return (bytes_read);
	fd_buf->size += bytes_read;
	fd_buf->buffer[fd_buf->size] = '\0';
	return (bytes_read);
}

char	*get_next_line(int fd)
{
	static t_fd_buffer	g_fd_buffers[FD_MAX];
	char				*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	while (!ft_find_newline(&g_fd_buffers[fd]))
	{
		if (g_fd_buffers[fd].position > 0)
			ft_shift_buffer(&g_fd_buffers[fd]);
		if (ft_read_to_buffer(fd, &g_fd_buffers[fd]) <= 0)
			break ;
	}
	if (g_fd_buffers[fd].position >= g_fd_buffers[fd].size
		&& g_fd_buffers[fd].size == 0)
		return (NULL);
	line = ft_extract_line(&g_fd_buffers[fd]);
	return (line);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 20:03:35 by mal-sair          #+#    #+#             */
/*   Updated: 2025/08/18 21:28:10 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *stash)
{
	char	*line;
	char	*newline_pos;
	int		line_len;

	if (!stash)
		return (NULL);
	newline_pos = ft_strchr(stash, '\n');
	if (newline_pos)
		line_len = newline_pos - stash + 1;
	else
		line_len = ft_strlen(stash);
	line = ft_substr(stash, 0, line_len);
	return (line);
}

char	*update_stash(char *stash)
{
	char	*new_stash;
	char	*newline_pos;
	int		start_pos;

	if (!stash)
		return (NULL);
	newline_pos = ft_strchr(stash, '\n');
	if (!newline_pos)
	{
		free(stash);
		return (NULL);
	}
	start_pos = newline_pos - stash + 1;
	if (stash[start_pos] == '\0')
	{
		free(stash);
		return (NULL);
	}
	new_stash = ft_substr(stash, start_pos, ft_strlen(stash) - start_pos);
	free(stash);
	return (new_stash);
}

char	*read_and_join(int fd, char *stash)
{
	char	*buf;
	char	*temp;
	int		bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	bytes = read(fd, buf, BUFFER_SIZE);
	if (bytes == -1)
	{
		free(buf);
		return (NULL);
	}
	if (bytes == 0)
	{
		free(buf);
		return (stash);
	}
	buf[bytes] = '\0';
	if (stash)
		temp = ft_strjoin(stash, buf);
	else
		temp = ft_strdup(buf);
	free(buf);
	return (temp);
}

char	*read_until_newline(int fd, char *stash)
{
	char	*temp_stash;

	while (!stash || !ft_strchr(stash, '\n'))
	{
		temp_stash = read_and_join(fd, stash);
		if (!temp_stash)
		{
			if (stash)
			{
				free(stash);
				stash = NULL;
			}
			return (NULL);
		}
		if (temp_stash == stash)
			break ;
		free(stash);
		stash = temp_stash;
	}
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_until_newline(fd, stash);
	if (!stash || ft_strlen(stash) == 0)
	{
		if (stash)
		{
			free(stash);
			stash = NULL;
		}
		return (NULL);
	}
	line = extract_line(stash);
	if (!line)
	{
		if (stash)
		{
			free(stash);
			stash = NULL;
		}
		return (NULL);
	}
	stash = update_stash(stash);
	return (line);
}

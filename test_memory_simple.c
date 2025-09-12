/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_memory_simple.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 12:25:35 by mal-sair          #+#    #+#             */
/*   Updated: 2025/09/12 12:25:36 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	printf("=== Memory leak test: partial read ===\n");
	fd = open("test_file.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Error opening file\n");
		return (1);
	}
	line = get_next_line(fd);
	if (line)
	{
		printf("Read: %s", line);
		free(line);
	}
	close(fd);
	printf("Test completed.\n");
	return (0);
}

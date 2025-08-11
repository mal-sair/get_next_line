/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 20:03:35 by mal-sair          #+#    #+#             */
/*   Updated: 2025/08/11 20:22:37 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*get_next_line(int fd)
{
	static int lastread = 0;
	static char *leftover;
	char *buf;

	buf = malloc(BUFFER_SIZE);
	int v = read(fd, buf, LINE_MAX);

	printf("%s %d", buf, v);

	return (buf);
}
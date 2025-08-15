/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 20:03:35 by mal-sair          #+#    #+#             */
/*   Updated: 2025/08/15 22:01:40 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char * removelineandstash(char *str, char **leftover)
{
	int found=0;
	char *newlinepos;
	

	newlinepos = ft_strchr(str,'\n');
	if (newlinepos == NULL)
	{
		return NULL;
	}
	*leftover = ft_substr(str,0,found);//fix 

	return str;
	
	
}

char	*get_next_line(int fd)
{
	static int lastread = 0;
	static char *leftover;
	int	chartillnow;
	int bytes;
	char *buf;
	// int found=0;

	chartillnow = 0;
	buf = malloc(BUFFER_SIZE);

	while(1){
	bytes = read(fd, buf, 22);
	if(bytes == -1)
		return NULL;
	chartillnow += bytes;
	
	}

	printf("%s %d %d %s", buf, fd,lastread,leftover);
	return (buf);
}
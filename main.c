/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 19:46:12 by mal-sair          #+#    #+#             */
/*   Updated: 2025/08/15 22:01:27 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	main(void)
{
	int fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		return (1);
	}
	// get_next_line(fd); 
	// while (1)
	// {
	char buf[11];
	// int v = read(fd,buf,10);
	// printf()
	// }
	int v = read(fd,buf,10);
	printf("%s %d",buf,v);
	v = read(fd,buf,10);
	
	printf("%s %d",buf,v);
	
    return (0);
}
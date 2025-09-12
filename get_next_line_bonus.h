/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 12:00:00 by mal-sair          #+#    #+#             */
/*   Updated: 2025/09/12 13:03:07 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

/*
** BUFFER_SIZE vs STATIC_BUFFER_SIZE - Important Distinction:
**
** BUFFER_SIZE:
** - Set at compilation time with -D BUFFER_SIZE=n flag
** - Controls how many bytes we read() from file descriptor per call
** - Can be 1, 42, 9999, 10000000, etc. (subject requirement)
** - Small values = many read() calls, large values = fewer read() calls
** - Example: BUFFER_SIZE=1 means read 1 byte at a time
**
** STATIC_BUFFER_SIZE:
** - Fixed internal buffer size for our static array per file descriptor
** - Must be large enough to handle any BUFFER_SIZE value
** - Prevents buffer overflow when BUFFER_SIZE > our internal buffer
** - Set to 100000 to safely handle extreme BUFFER_SIZE values
** - Each FD gets its own STATIC_BUFFER_SIZE buffer in the array
**
** FD_MAX:
** - Maximum number of file descriptors we can handle simultaneously
** - Creates array of 1024 buffers (one per possible file descriptor)
** - Each buffer is STATIC_BUFFER_SIZE bytes large
**
** Memory usage: FD_MAX * STATIC_BUFFER_SIZE = 1024 * 100KB = ~100MB
** This ensures no memory leaks and handles all edge cases safely.
*/

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# ifndef FD_MAX
#  define FD_MAX 1024
# endif

# ifndef STATIC_BUFFER_SIZE
#  define STATIC_BUFFER_SIZE 100000
# endif

typedef struct s_fd_buffer
{
	char	buffer[STATIC_BUFFER_SIZE];
	int		position;
	int		size;
}	t_fd_buffer;

char	*get_next_line(int fd);

//Util from Libft
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *src);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strchr(const char *s, int c);

#endif
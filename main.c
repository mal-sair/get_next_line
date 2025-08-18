/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 19:46:12 by mal-sair          #+#    #+#             */
/*   Updated: 2025/08/18 22:28:21 by mal-sair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

// Color codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BG_BLACK  "\033[40m"
#define BG_RED    "\033[41m"
#define BG_GREEN  "\033[42m"
#define BG_YELLOW "\033[43m"
#define BG_BLUE   "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN   "\033[46m"
#define UNDERLINE "\033[4m"
#define BLINK     "\033[5m"

int	main(void)
{
	int		fd;
	char	*line;
	int		line_count;

	// Test with test.txt (BUFFER_SIZE = 10)
	printf(BOLD BRIGHT_CYAN "🔍 Opening test file..." RESET "\n");
	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf(BOLD BG_RED WHITE " ❌ ERROR " RESET " " BRIGHT_RED "Could not open test.txt" RESET "\n");
		return (1);
	}
	printf(BOLD BG_GREEN WHITE " ✅ SUCCESS " RESET " " BRIGHT_GREEN "File opened successfully!" RESET "\n\n");

	printf(BOLD UNDERLINE BG_BLUE WHITE "=== 📖 Testing get_next_line with test.txt (BUFFER_SIZE = 10) ===" RESET "\n\n");
	line_count = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		printf(BOLD BRIGHT_YELLOW "📄 Line %d:" RESET " Length = " BOLD BRIGHT_GREEN "%zu" RESET, line_count, ft_strlen(line));
		if (line[ft_strlen(line) - 1] != '\n')
			printf(BOLD BG_RED WHITE " ⚠️  NO NEWLINE " RESET);
		else
			printf(BOLD BG_GREEN WHITE " ✓ HAS NEWLINE " RESET);
		printf("\n");
		printf(BOLD BRIGHT_BLUE "📝 Content: " RESET "[" BOLD BRIGHT_MAGENTA "%s" RESET "]\n", line);
		printf(CYAN "────────────────────────────────────────" RESET "\n");
		free(line);
		line_count++;
	}
	printf(BOLD BG_MAGENTA WHITE " 📊 SUMMARY " RESET " " BOLD BRIGHT_GREEN "Total lines read: %d" RESET "\n", line_count - 1);
	close(fd);
	printf(BOLD BRIGHT_GREEN "🔒 File closed successfully!" RESET "\n");

	// Test with stdin (commented out for file testing)
	/*
	printf(BOLD UNDERLINE BG_CYAN WHITE "\n=== 🖥️  Testing with stdin (type lines, Ctrl+D to end) ===" RESET "\n");
	line_count = 1;
	while ((line = get_next_line(0)) != NULL)
	{
		printf(BOLD BRIGHT_YELLOW "📄 Line %d: " RESET "[" BOLD BRIGHT_MAGENTA "%s" RESET "]", line_count, line);
		free(line);
		line_count++;
	}
	*/

	// Test with invalid fd
	printf(BOLD UNDERLINE BG_YELLOW " 🧪 Testing with invalid fd " RESET "\n");
	line = get_next_line(-1);
	if (line == NULL)
		printf(BOLD BG_GREEN WHITE " ✅ PASSED " RESET " " BRIGHT_GREEN "Invalid fd test: returned NULL as expected" RESET "\n");
	else
		printf(BOLD BG_RED WHITE " ❌ FAILED " RESET " " BRIGHT_RED "Invalid fd test: should return NULL!" RESET "\n");

	printf("\n" BOLD BRIGHT_CYAN "🎉 All tests completed!" RESET "\n");
	return (0);
}
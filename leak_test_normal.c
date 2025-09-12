#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

int main() {
    printf(BLUE "=== Leak Test for Normal Get Next Line ===\n" RESET);
    printf(YELLOW "Run with: valgrind --leak-check=full ./leak_test_normal\n" RESET);
    
    int fd = open("test_file.txt", O_RDONLY);
    if (fd == -1) {
        printf(RED "Error: Cannot open test_file.txt\n" RESET);
        return 1;
    }
    
    printf(BLUE "Reading one line...\n" RESET);
    char *line = get_next_line(fd);
    if (line) {
        printf(GREEN "Success: %s" RESET, line);
        free(line);
    } else {
        printf(RED "Error: No line read\n" RESET);
    }
    
    close(fd);
    printf(BLUE "Test completed. Check valgrind output for leaks.\n" RESET);
    return 0;
}

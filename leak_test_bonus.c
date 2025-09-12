#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

int main() {
    printf(BLUE "=== Leak Test for Bonus Get Next Line ===\n" RESET);
    printf(YELLOW "Run with: valgrind --leak-check=full ./leak_test_bonus\n" RESET);
    
    // Create temporary test files
    int fd1 = open("temp1.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    int fd2 = open("temp2.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    write(fd1, "Line from file 1\n", 16);
    write(fd2, "Line from file 2\n", 16);
    close(fd1);
    close(fd2);
    
    fd1 = open("temp1.txt", O_RDONLY);
    fd2 = open("temp2.txt", O_RDONLY);
    
    if (fd1 == -1 || fd2 == -1) {
        printf(RED "Error: Cannot open test files\n" RESET);
        return 1;
    }
    
    printf(BLUE "Reading one line from each FD...\n" RESET);
    
    char *line1 = get_next_line(fd1);
    if (line1) {
        printf(GREEN "FD1: %s" RESET, line1);
        free(line1);
    } else {
        printf(RED "FD1: No line read\n" RESET);
    }
    
    char *line2 = get_next_line(fd2);
    if (line2) {
        printf(GREEN "FD2: %s" RESET, line2);
        free(line2);
    } else {
        printf(RED "FD2: No line read\n" RESET);
    }
    
    close(fd1);
    close(fd2);
    
    // Clean up
    unlink("temp1.txt");
    unlink("temp2.txt");
    
    printf(BLUE "Test completed. Check valgrind output for leaks.\n" RESET);
    return 0;
}

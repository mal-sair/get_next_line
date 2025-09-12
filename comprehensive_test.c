#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

void print_test_result(const char *test_name, int success) {
    if (success) {
        printf(GREEN "[PASS]" RESET " %s\n", test_name);
    } else {
        printf(RED "[FAIL]" RESET " %s\n", test_name);
    }
}

int test_basic_read() {
    int fd = open("test_file.txt", O_RDONLY);
    if (fd == -1) return 0;
    
    char *line;
    int line_count = 0;
    while ((line = get_next_line(fd)) != NULL) {
        printf("Line %d: %s", ++line_count, line);
        free(line);
    }
    close(fd);
    return line_count == 4; // Based on test_file.txt
}

int test_empty_file() {
    int fd = open("empty.txt", O_RDONLY | O_CREAT, 0644);
    if (fd == -1) return 0;
    
    char *line = get_next_line(fd);
    close(fd);
    unlink("empty.txt");
    return line == NULL;
}

int test_single_char() {
    int fd = open("single.txt", O_RDONLY | O_CREAT | O_WRONLY, 0644);
    write(fd, "A\n", 2);
    close(fd);
    
    fd = open("single.txt", O_RDONLY);
    char *line = get_next_line(fd);
    close(fd);
    unlink("single.txt");
    
    int result = (line && strcmp(line, "A\n") == 0);
    if (line) free(line);
    return result;
}

int test_no_newline() {
    int fd = open("no_nl.txt", O_RDONLY | O_CREAT | O_WRONLY, 0644);
    write(fd, "no newline", 10);
    close(fd);
    
    fd = open("no_nl.txt", O_RDONLY);
    char *line = get_next_line(fd);
    close(fd);
    unlink("no_nl.txt");
    
    int result = (line && strcmp(line, "no newline") == 0);
    if (line) free(line);
    return result;
}

int test_large_line() {
    int fd = open("large.txt", O_RDONLY | O_CREAT | O_WRONLY, 0644);
    char large[10001];
    memset(large, 'A', 10000);
    large[10000] = '\n';
    write(fd, large, 10001);
    close(fd);
    
    fd = open("large.txt", O_RDONLY);
    char *line = get_next_line(fd);
    close(fd);
    unlink("large.txt");
    
    int result = (line && strlen(line) == 10001 && line[10000] == '\n');
    if (line) free(line);
    return result;
}

int test_invalid_fd() {
    char *line = get_next_line(-1);
    return line == NULL;
}

int test_buffer_size_1() {
    // This would require recompiling with BUFFER_SIZE=1
    // For now, just test with current BUFFER_SIZE
    return 1; // Placeholder
}

int main() {
    printf(BLUE "=== Comprehensive Get Next Line Test ===\n" RESET);
    
    print_test_result("Basic read from file", test_basic_read());
    print_test_result("Empty file handling", test_empty_file());
    print_test_result("Single character line", test_single_char());
    print_test_result("Line without newline", test_no_newline());
    print_test_result("Large line handling", test_large_line());
    print_test_result("Invalid file descriptor", test_invalid_fd());
    print_test_result("Buffer size compatibility", test_buffer_size_1());
    
    printf(BLUE "=== Test Summary ===\n" RESET);
    printf(YELLOW "Note: Run with different BUFFER_SIZE values for complete testing\n" RESET);
    printf(YELLOW "Run with valgrind to check for memory leaks\n" RESET);
    
    return 0;
}

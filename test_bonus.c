#include "get_next_line_bonus.h"
#include <stdio.h>

int main(void)
{
    int fd1, fd2, fd3;
    char *line;

    // Create test files
    system("echo 'File1 Line1' > test1.txt");
    system("echo 'File1 Line2' >> test1.txt");
    system("echo 'File2 Line1' > test2.txt");
    system("echo 'File2 Line2' >> test2.txt");
    system("echo 'File3 Line1' > test3.txt");

    // Open multiple file descriptors
    fd1 = open("test1.txt", O_RDONLY);
    fd2 = open("test2.txt", O_RDONLY);
    fd3 = open("test3.txt", O_RDONLY);

    if (fd1 == -1 || fd2 == -1 || fd3 == -1)
    {
        printf("Error opening files\n");
        return (1);
    }

    printf("=== Testing multiple file descriptors ===\n");
    
    // Read from fd1
    line = get_next_line(fd1);
    printf("FD1: %s", line);
    free(line);

    // Read from fd2
    line = get_next_line(fd2);
    printf("FD2: %s", line);
    free(line);

    // Read from fd3
    line = get_next_line(fd3);
    printf("FD3: %s", line);
    free(line);

    // Read second line from fd1
    line = get_next_line(fd1);
    printf("FD1: %s", line);
    free(line);

    // Read second line from fd2
    line = get_next_line(fd2);
    printf("FD2: %s", line);
    free(line);

    // Try to read EOF from fd3
    line = get_next_line(fd3);
    if (line == NULL)
        printf("FD3: EOF reached\n");
    else
    {
        printf("FD3: %s", line);
        free(line);
    }

    close(fd1);
    close(fd2);
    close(fd3);

    // Clean up
    system("rm -f test1.txt test2.txt test3.txt");

    printf("=== Bonus test completed ===\n");
    return (0);
}
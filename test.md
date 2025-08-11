# Understanding `get_next_line` (42 School Project)

## Overview
The `get_next_line` project requires implementing a function in C that reads one line at a time from a file descriptor until the file ends.

Each call to `get_next_line()` should:
- Return the next line read from the file descriptor.
- Include the newline character (`\n`) if present.
- Return `NULL` when there are no more lines or if an error occurs.

---

## Learning Objectives
- Understanding file descriptors and how they work in Unix-like systems.
- Using the `read()` system call effectively.
- Managing buffers and partial reads.
- Preserving data between function calls using static variables.
- Handling memory management in C (malloc, free).

---

## Function Prototype
```
char *get_next_line(int fd);
```

Parameters:
- fd: File descriptor of the file to read from.

Return value:
- Pointer to the next line read (including `\n` if present).
- `NULL` on EOF or error.

---

## Key Concepts

### File Descriptor
- A number used to access an open file.
- Common FDs:
  - 0 = stdin
  - 1 = stdout
  - 2 = stderr

### Buffer
- Temporary, fixed-size array for storing data read from the file.
- Defined by `BUFFER_SIZE` macro in the header, for example:
  ```
  #define BUFFER_SIZE 42
  ```

### `read()` System Call
```
ssize_t read(int fd, void *buf, size_t count);
```
- Reads up to `count` bytes from file descriptor `fd` into `buf`.
- Returns:
  - Number of bytes read (> 0)
  - 0 if EOF
  - -1 if error

### Static Variables
- Retain their value between function calls.
- Useful for leftover data from previous reads (the “stash”).

---

## Internal Logic (Step-by-Step)
1. Keep a static stash to store leftover data between calls.
2. Read from the file descriptor into a temporary buffer.
3. Append the buffer contents to the stash.
4. Check the stash for a newline:
   - If found:
     - Extract and return the substring up to and including `\n`.
     - Keep the remainder in the stash for the next call.
   - If not found:
     - Continue reading until `\n` appears or EOF.
5. On EOF:
   - Return any remaining stash as the last line (if non-empty).
6. On error:
   - Free allocated memory and return `NULL`.

---

## Visual Overview
```
fd -> read() -> buffer -> append to stash -> check for '\n'
                        |                      |
                        v                      v
                     store leftover       extract + return
                       for next call
```

---

## Pseudocode Example
```
function get_next_line(fd):
    static stash
    if fd is invalid or BUFFER_SIZE <= 0:
        return NULL

    while stash has no '\n':
        bytes = read(fd, buffer, BUFFER_SIZE)
        if bytes <= 0:
            break
        buffer[bytes] = '\0'
        stash = join(stash, buffer)  // allocate new string and free previous as needed
        if stash is NULL:
            return NULL

    if stash is empty:
        free(stash)
        stash = NULL
        return NULL

    line = extract_up_to_newline(stash)     // includes '\n' if present
    stash = keep_remainder_after_line(stash) // may be NULL if nothing left
    return line
```

Helper responsibilities:
- join(a, b): concatenate and manage memory safely.
- extract_up_to_newline(s): slice [0..pos_of_newline] or whole string if no newline.
- keep_remainder_after_line(s): slice after newline, or NULL if nothing remains.

---

## Minimal Usage Example (C)
```c
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

// char *get_next_line(int fd); // Declare your function

int main(void) {
    int fd = open("test.txt", O_RDONLY);
    if (fd < 0) return 1;

    char *line;
    while ((line = get_next_line(fd)) != NULL) {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return 0;
}
```

---

## Common Pitfalls
- Forgetting to free allocated memory (leaks).
- Mishandling leftover data (cut or merged lines).
- Not checking `read()` return values properly (wrong EOF handling).
- Returning lines without the newline when the spec requires it.
- Not handling small or edge `BUFFER_SIZE` values (e.g., 1).

---

## Tips
- Test with small `BUFFER_SIZE` values to expose edge cases.
- Use valgrind to check for leaks and invalid reads/writes.
- Keep helper functions small and focused.

---

## Glossary
- EOF: End Of File – when `read()` returns 0.
- Stash: The buffer that holds data between calls to `get_next_line`.
- Static variable: Retains value between function calls.
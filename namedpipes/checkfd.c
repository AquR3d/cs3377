#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>

/**
 * Checks if a file descriptor refers to a pipe or FIFO.
 * @param fd The file descriptor to check.
 * @return true if it is a pipe/FIFO, false otherwise or if an error occurred.
 */
bool is_pipe_or_fifo(int fd) {
    struct stat s;
    // fstat returns 0 on success, -1 on error.
    if (fstat(fd, &s) < 0) {
        perror("fstat error");
        return false;
    }
    // S_ISFIFO() macro checks if st_mode indicates a FIFO/pipe.
    return S_ISFIFO(s.st_mode);
}

// Example usage for standard input (FD 0)
int main() {
    if (is_pipe_or_fifo(STDIN_FILENO)) {
        printf("Standard input is a pipe or FIFO.\n");
    } else {
        printf("Standard input is not a pipe or FIFO (e.g., a terminal, regular file, or socket).\n");
    }
    return 0;
}

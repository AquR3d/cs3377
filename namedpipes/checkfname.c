#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

int is_named_pipe(const char *filename) {
    struct stat st;

    // Use stat() to get file info (lstat() for symlinks)
    if (stat(filename, &st) == -1) {
        // Handle error (e.g., file not found, permissions issue)
        perror("stat");
        return 0; 
    }

    // Use the POSIX macro S_ISFIFO to check the file type
    if (S_ISFIFO(st.st_mode)) {
        return 1; // It is a named pipe
    } else {
        return 0; // It is not a named pipe
    }
}

int main(int argc, char *argv[]) {
    // Example usage: 
    if (is_named_pipe(argv[1])) {
        printf("%s is a named pipe.\n", argv[1]);
    } else {
        printf("%s is not a named pipe.\n", argv[1]);
    }
    return 0;
}

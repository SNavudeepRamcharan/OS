#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    char buf[256];
    ssize_t n;
    int status = 0;
    for (;;) {
        n = read(fd, buf, sizeof buf);
        if (n == -1 && errno == EINTR) continue;
        if (n == -1) { perror("read"); status = 1; break; }
        if (n == 0) break;              /* end of file */
        if (fwrite(buf, 1, (size_t)n, stdout) != (size_t)n) {
            perror("fwrite"); status = 1; break;
        }
    }
    if (close(fd) == -1) { perror("close"); status = 1; }
    if (fflush(stdout) == EOF) { perror("fflush"); status = 1; }
    return status;
}

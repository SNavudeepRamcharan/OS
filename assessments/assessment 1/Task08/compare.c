#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

static void fail(const char *what) { perror(what); exit(1); }

static unsigned long long syscw(void) {
    FILE *f = fopen("/proc/self/io", "r");
    if (!f) fail("fopen /proc/self/io");
    char line[128];
    unsigned long long n;
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "syscw: %llu", &n) == 1) {
            if (fclose(f) != 0) fail("fclose");
            return n;
        }
    fclose(f);
    fprintf(stderr, "syscw not found\n"); exit(1);
}

int main(int argc, char **argv) {
    if (argc < 3 || argc > 4 ||
        (strcmp(argv[1], "write") && strcmp(argv[1], "fwrite"))) {
        fprintf(stderr, "Usage: %s write|fwrite N [quiet]\n", argv[0]);
        return 1;
    }
    char *end;
    errno = 0;
    long n = strtol(argv[2], &end, 10);
    if (errno || *end || n <= 0) return 1;
    int raw = strcmp(argv[1], "write") == 0;
    int fd = -1;
    FILE *fp = NULL;
    static char buffer[4096];
    if (raw) {
        fd = open("write.bin", O_WRONLY|O_CREAT|O_TRUNC, 0600);
        if (fd < 0) fail("open");
    } else {
        fp = fopen("fwrite.bin", "wb");
        if (!fp) fail("fopen");
        if (setvbuf(fp, buffer, _IOFBF, sizeof buffer)) return 1;
    }
    unsigned long long before = syscw();
    struct timespec a, b;
    if (clock_gettime(CLOCK_MONOTONIC, &a)) fail("clock_gettime");
    for (long i = 0; i < n; ++i) {
        if (raw) {
            ssize_t k;
            do { k = write(fd, "X", 1); } while (k < 0 && errno == EINTR);
            if (k != 1) fail("write");
        } else if (fwrite("X", 1, 1, fp) != 1) fail("fwrite");
    }
    if (!raw && fflush(fp) == EOF) fail("fflush");
    if (clock_gettime(CLOCK_MONOTONIC, &b)) fail("clock_gettime");
    unsigned long long count = syscw() - before;
    if (raw ? close(fd) != 0 : fclose(fp) != 0) fail("close");
    double ms = (b.tv_sec-a.tv_sec)*1000.0+(b.tv_nsec-a.tv_nsec)/1e6;
    if (argc != 4) printf("%s %ld calls: %.3f ms, syscw=%llu\n",
                         argv[1], n, ms, count);
    return 0;
}

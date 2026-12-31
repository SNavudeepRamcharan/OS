#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    long b = strtol(argv[2], NULL, 10);
    if(b <= 0 || b > 1048576) return 2;
    char *buf=malloc((size_t)b);
    if(!buf) return 1;
    int fd=open(argv[1],O_RDONLY);
    if(fd<0){perror("open");free(buf);return 1;}
    long bytes=0, lines=0, calls=0;
    for (;;) {
        ssize_t n=read(fd,buf,(size_t)b);
        ++calls;
        if(n<0){if(errno==EINTR)continue;perror("read");close(fd);free(buf);return 1;}
        if(n==0)break;
        bytes+=n;
        for(ssize_t i=0;i<n;++i)if(buf[i]=='\n')++lines;
    }
    close(fd);free(buf);
    printf("bytes=%ld, buffer=%ld, lines=%ld, read calls=%ld\n",bytes,b,lines,calls);
    return 0;
}

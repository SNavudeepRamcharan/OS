#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <time.h>
static volatile unsigned int input=17;
static volatile uint64_t sink;
__attribute__((noinline)) static unsigned int ordinary(void){return input;}
static double sec(struct timeval t){return t.tv_sec+t.tv_usec/1e6;}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    struct rusage a,b;
    getrusage(RUSAGE_SELF,&a);
    double start=now();
    int n=1000000;
    if(!strcmp(argv[1],"getpid")){
        for(int i=0;i<n;i++)sink+=(unsigned int)getpid();
    }else if(!strcmp(argv[1],"ordinary")){
        for(int i=0;i<n;i++)sink+=ordinary();
    }else if(!strcmp(argv[1],"fork")){
        n=1000;
        for(int i=0;i<n;i++){
            pid_t p=fork();
            if(p<0){perror("fork");return 1;}
            if(p==0)_exit(0);
            int st;
            if(waitpid(p,&st,0)<0||!WIFEXITED(st)||WEXITSTATUS(st))return 1;
        }
    }else return 2;
    double elapsed=now()-start;
    getrusage(RUSAGE_SELF,&b);
    printf("%s: %d iterations, elapsed %.6f s, user %.6f s, system %.6f s, %.1f ns/iteration\n",
      argv[1],n,elapsed,sec(b.ru_utime)-sec(a.ru_utime),sec(b.ru_stime)-sec(a.ru_stime),elapsed*1e9/n);
    return 0;
}

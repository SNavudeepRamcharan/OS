#define main provided_main
#include "access.c"
#undef main
int main(void) {
    printf("Baseline A           %.3f ns\n", avg_access(.90,1,.990,100,100000));
    printf("Cache +1 point       %.3f ns\n", avg_access(.91,1,.990,100,100000));
    printf("Memory +0.1 point    %.3f ns\n", avg_access(.90,1,.991,100,100000));
    return 0;
}

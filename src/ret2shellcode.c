#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

int main(void) {
    char buf[64];
    void *page = (void *)0x13370000;
    setvbuf(stdout, NULL, _IONBF, 0);
    if (mmap(page, 0x1000, PROT_READ|PROT_WRITE|PROT_EXEC,
             MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED, -1, 0) == MAP_FAILED) {
        perror("mmap"); return 1;
    }
    puts("Local training target: ret2shellcode");
    printf("shellcode page: %p\nSHELLCODE (send exactly 256 bytes)> ", page);
    if (read(0, page, 256) != 256) return 2;
    puts("overflow input> ");
    gets(buf); /* intentional stack overflow; return into the mapped page */
    return 0;
}

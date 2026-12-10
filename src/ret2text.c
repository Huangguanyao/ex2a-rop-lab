#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

__attribute__((noinline)) void win(void) {
    puts("[+] RET2TEXT_OK: control flow reached win()");
    fflush(stdout);
    _exit(0);
}

int main(void) {
    char buf[64];
    setvbuf(stdout, NULL, _IONBF, 0);
    puts("Local training target: ret2text; input> ");
    gets(buf); /* intentional stack overflow for this isolated lab */
    puts("normal return");
    return 0;
}

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

__attribute__((noinline)) static void vulnerable(void) {
    char buf[128];
    puts("input> ");
    read(0, buf, 0x200); /* intentional overflow for the local ROP exercise */
}

char scratch[0x100];
int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    if (getenv("LAB_KEEP_WRITE_PLT")) write(1, "", 0);
    puts("Local training target: ret2csu / CTF Wiki medium ROP level5 pattern");
    vulnerable();
    return 0;
}

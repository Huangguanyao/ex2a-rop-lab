#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

extern void pop_rdi_ret(void), pop_rsi_ret(void), pop_rdx_ret(void), ret_gadget(void);
extern char _start;
int main(void) {
    char buf[64];
    setvbuf(stdout, NULL, _IONBF, 0);
    puts("Local training target: two-stage ret2libc (ASLR remains enabled)");
    puts("input> ");
    if (getenv("LAB_KEEP_WRITE_PLT")) { write(1, "", 0); _exit(0); }
    gets(buf); /* intentional stack overflow; first stage leaks puts@GOT */
    return 0;
}

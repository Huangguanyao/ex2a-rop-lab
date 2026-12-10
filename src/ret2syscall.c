#include <stdio.h>
#include <unistd.h>

extern void pop_rax_ret(void), pop_rdi_ret(void), pop_rsi_ret(void);
extern void pop_rdx_ret(void), syscall_ret(void);
const char proof[] = "[+] RET2SYSCALL_OK: write(1, proof, n)\n";

int main(void) {
    char buf[64];
    setvbuf(stdout, NULL, _IONBF, 0);
    puts("Local training target: ret2syscall; input> ");
    gets(buf); /* intentional stack overflow for ROP practice */
    return 0;
}

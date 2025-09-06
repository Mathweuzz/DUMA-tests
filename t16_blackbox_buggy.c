// T16-bug — Overrun 1 byte além do fim (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    size_t n = 16;
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'B', n);
    printf("[T16-bug] Vou escrever 1 byte ALÉM do fim (n=%zu).\n", n);
    volatile char *q = p;
    q[n] = 'Z'; // BUG: overrun (muitas vezes "passa" sem DUMA; com DUMA → SIGSEGV)
    free(p);
    return 0;
}
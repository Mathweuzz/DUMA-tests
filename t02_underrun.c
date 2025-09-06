// T02 — Heap underrun (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    const size_t n = 16;
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'A', n);

    printf("[T02] Vou escrever 1 byte ANTES do início (n=%zu). Deve falhar com DUMA_PROTECT_BELOW=1.\n", n);
    fflush(stdout);

    volatile char *q = p;   // evita otimização
    q[-1] = 'Z';            // BUG intencional: 1 byte antes do início

    printf("[T02] (inesperado) terminou sem falha\n");
    free(p);
    return 0;
}
// T05 — Use-after-free (write) — C99 estrito
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    const size_t n = 32;
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'A', n);

    printf("[T05] Alocado %zu bytes em %p e preenchido com 'A'.\n", n, (void*)p);

    free(p);
    printf("[T05] free(p) feito. Agora vou ESCREVER em memória já liberada.\n");
    fflush(stdout);

    volatile char *q = p;      // impede otimizações
    q[0] = 'Z';                // BUG: write após free → deve dar SIGSEGV com DUMA

    // Se DUMA estiver ativo, não chega aqui.
    printf("[T05] (inesperado) terminou sem falha\n");
    return 0;
}
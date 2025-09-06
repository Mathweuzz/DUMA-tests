// T06 — Use-after-free (read) — C99 estrito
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
    memset(p, 'B', n);

    printf("[T06] Alocado %zu bytes em %p e preenchido com 'B'.\n", n, (void*)p);

    free(p);
    printf("[T06] free(p) feito. Agora vou LER da memória já liberada.\n");
    fflush(stdout);

    volatile char *q = p;      // impede otimizações
    volatile char c = q[0];    // BUG: read após free → deve dar SIGSEGV com DUMA
    (void)c;                   // evita warning de variável não usada

    // Se DUMA estiver ativo, não chega aqui.
    printf("[T06] (inesperado) terminou sem falha\n");
    return 0;
}
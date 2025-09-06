// T01 — Heap overrun (C99 estrito)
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

    printf("[T01] Vou escrever 1 byte ALÉM do fim (n=%zu). Deve falhar com DUMA.\n", n);
    fflush(stdout);

    volatile char *q = p;   // evita otimização agressiva
    q[n] = 'Z';             // BUG intencional: 1 byte além do fim

    // Se DUMA estiver ativo, não chega aqui.
    printf("[T01] (inesperado) terminou sem falha\n");
    free(p);
    return 0;
}
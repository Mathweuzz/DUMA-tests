// T07 — Double free (C99 estrito)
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
    memset(p, 0xAB, n);

    printf("[T07] Alocado %zu bytes em %p.\n", n, (void*)p);

    printf("[T07] Primeiro free(p)...\n");
    free(p);

    printf("[T07] Segundo free(p) — deve falhar (double free).\n");
    fflush(stdout);
    free(p);                  // BUG: double free

    // Se DUMA/libc interromperem, não chega aqui.
    printf("[T07] (inesperado) terminou sem falha\n");
    return 0;
}
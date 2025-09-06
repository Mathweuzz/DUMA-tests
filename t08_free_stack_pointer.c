// T08 — Free de ponteiro de stack (C99 estrito)
#include <stdio.h>
#include <stdlib.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    int local = 42;
    printf("[T08] Variável local em %p (valor=%d). Tentarei free(&local) — inválido.\n",
           (void*)&local, local);
    fflush(stdout);

    // BUG: free de endereço que não foi retornado por malloc/calloc/realloc.
    free(&local);

    // Se DUMA/libc interromperem, não chega aqui.
    printf("[T08] (inesperado) terminou sem falha\n");
    return 0;
}
// T09 — Free de ponteiro interior (C99 estrito)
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
    memset(p, 0xCD, n);

    char *q = p + 1;  // ponteiro interior (NÃO é o início do bloco)
    printf("[T09] p=%p, q=p+1=%p — chamarei free(q) (inválido).\n", (void*)p, (void*)q);
    fflush(stdout);

    free(q);          // BUG: liberar ponteiro que não é o início do bloco

    // Se alocador/DUMA interromper, não chega aqui.
    printf("[T09] (inesperado) terminou sem falha\n");
    free(p);          // nunca deve ser alcançado de forma “correta”
    return 0;
}
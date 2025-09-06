// T12 — Exercitando malloc(0) com as estratégias do DUMA (C99 estrito)
#include <stdio.h>
#include <stdlib.h>

static void try_touch(volatile char *p) { *p = 'Z'; } // tocar 1 byte

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile com -std=c99 (199901L)."
#endif
    printf("[T12] Chamando malloc(0)...\n");
    char *p = (char*)malloc(0);
    printf("[T12] malloc(0) retornou %p\n", (void*)p);

    if (p) {
        printf("[T12] Vou escrever em p[0] para observar o efeito da estratégia...\n");
        fflush(stdout);
        try_touch((volatile char*)p); // para estratégias 2/3 isso deve causar SIGSEGV
    } else {
        printf("[T12] Ponteiro NULL (estratégia 1). Nada a tocar.\n");
    }

    // Em qualquer estratégia, é lícito chamar free(p).
    free(p);
    printf("[T12] (inesperado) terminou sem falha; dependendo da estratégia, deveria ter crashado ao tocar p.\n");
    return 0;
}
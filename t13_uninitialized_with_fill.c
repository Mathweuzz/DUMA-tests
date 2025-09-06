// T13 — Mostrar padrão de preenchimento (DUMA_FILL) em alocação "sem inicializar" (C99)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static void dump_hex(const unsigned char* p, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%02X%s", p[i], (i + 1 == n ? "\n" : " "));
    }
}

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    const size_t n = 32;

    unsigned char *a = malloc(n);   // não inicializada (conteúdo indeterminado)
    unsigned char *b = calloc(n,1); // zera

    if (!a || !b) { perror("alloc"); return 1; }

    printf("[T13] malloc() a=%p (não inicializada). Primeiros 16 bytes:\n", (void*)a);
    dump_hex(a, 16);

    printf("[T13] calloc() b=%p (zerada). Primeiros 16 bytes:\n", (void*)b);
    dump_hex(b, 16);

    // Leitura intencional de dado não inicializado (apenas demonstração).
    volatile unsigned char x = a[0];
    printf("[T13] a[0]=0x%02X (se DUMA_FILL estiver ativo, tende a ser o padrão configurado)\n", x);

    free(a);
    free(b);
    return 0;
}
// T14 — Stress de muitas pequenas alocações sob DUMA (C99)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char **argv) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    size_t count = 50000;     // padrão: 50 mil alocações (ajuste via argv)
    size_t sz    = 1;         // 1 byte por alocação (pior caso para DUMA)

    if (argc > 1) count = (size_t)strtoull(argv[1], NULL, 10);
    if (argc > 2) sz    = (size_t)strtoull(argv[2], NULL, 10);

    printf("[T14] count=%zu, size=%zu — alocando tudo e mantendo em memória...\n", count, sz);
    unsigned char **ptrs = malloc(count * sizeof(*ptrs));
    if (!ptrs) { perror("malloc ptrs"); return 1; }

    size_t ok = 0;
    for (; ok < count; ok++) {
        ptrs[ok] = malloc(sz);
        if (!ptrs[ok]) {
            perror("malloc item");
            break;
        }
        if ((ok % 10000) == 0) printf("  [T14] progresso: %zu\n", ok);
    }
    printf("[T14] alocados com sucesso: %zu\n", ok);

    // Libera tudo para observar custo de free sob DUMA
    for (size_t i = 0; i < ok; i++) free(ptrs[i]);
    free(ptrs);

    printf("[T14] concluído\n");
    return 0;
}